/**
 * @file    App_flight.c
 * @brief   Flight control task implementation
 * @details Core flight logic: sensor fusion, cascaded PID for pitch/roll/yaw,
 *          motor mixing with X-configuration, and altitude hold.
 *          
 * PID architecture (cascaded):
 *   Outer loop (angle): pitch/roll PID -> output = target angular rate
 *   Inner loop (rate):  gyro rate PID -> output = motor correction
 *   Yaw: single loop with rate-only inner and weak outer (prevents rotation)
 */

#include "App_flight.h"

/* ======================== Global Sensor & State Data ======================== */

/** Raw + filtered 6-axis sensor data */
Gyro_Accel_Struct gyro_accel_data = {0};

/** Computed Euler angles from attitude estimation */
Euler_struct euler_angle = {0};

/** Previous cycle gyro values (for low-pass filtering) */
Gyro_struct last_gyro = {0};

/** Accumulated yaw angle from gyro Z integration (fallback if quaternion fails) */
float gyro_z_sum = 0;

/* ======================== External State References ======================== */

extern Remote_Data remote_data;
extern Flight_State flight_state;
extern TaskHandle_t com_task_handle;

/* ======================== Motor Descriptors ======================== */

Motor_Struct left_top_motor     = {.timer_handle = &htim3, .channel = TIM_CHANNEL_1, .speed = 0};
Motor_Struct left_bottom_motor  = {.timer_handle = &htim4, .channel = TIM_CHANNEL_4, .speed = 0};
Motor_Struct right_top_motor    = {.timer_handle = &htim2, .channel = TIM_CHANNEL_2, .speed = 0};
Motor_Struct right_bottom_motor = {.timer_handle = &htim1, .channel = TIM_CHANNEL_3, .speed = 0};

/* ======================== PID Controller Instances ======================== */

/*
 * Tuning order: inner loop (rate) first, then outer loop (angle).
 * Pitch axis: negative Kp because motor mixing geometry requires sign inversion.
 */

/** Pitch angle outer loop PID */
PID_Struct pitch_pid  = {.kp = -7.00, .ki = 0.00, .kd = 0.00};
/** Pitch rate inner loop PID (gyro Y corresponds to pitch) */
PID_Struct gyro_y_pid = {.kp =  3.00, .ki = 0.00, .kd = 0.50};

/** Roll angle outer loop PID */
PID_Struct roll_pid   = {.kp = -7.00, .ki = 0.00, .kd = 0.00};
/** Roll rate inner loop PID (gyro X corresponds to roll) */
PID_Struct gyro_x_pid = {.kp =  3.00, .ki = 0.00, .kd = 0.50};

/*
 * Yaw: only needs to prevent unwanted rotation; fast response not required.
 * A simple P-loop on rate (gyro Z) is sufficient.
 */
PID_Struct yaw_pid     = {.kp = -3.00, .ki = 0.00, .kd = 0.00};
PID_Struct gyro_z_pid  = {.kp = -5.00, .ki = 0.00, .kd = 0.00};

/** Altitude hold PID (single loop) */
PID_Struct height_pid  = {.kp = -0.60, .ki = 0.00, .kd = -0.20};

extern uint16_t fix_height;

/* ======================== Implementation ======================== */

/** @brief Maximum motor speed limit to ensure smooth flight */
#define MAX_MOTOR_SPEED 700

/** @brief Minimum throttle threshold for motor safety override */
#define THROTTLE_SAFETY_THRESHOLD 50

void App_flight_init(void)
{
    Int_MPU6050_Init();

    /* Start all motors with zero speed to prevent accidental spin-up */
    Int_motor_start(&left_top_motor);
    Int_motor_start(&left_bottom_motor);
    Int_motor_start(&right_top_motor);
    Int_motor_start(&right_bottom_motor);

    Int_VL53L1X_Init();
}

void App_flight_get_euler_angle(void)
{
    /* Step 1: Read raw 6-axis data from MPU6050 */
    Int_MPU6050_Get_Data(&gyro_accel_data);

    /*
     * Step 2: Low-pass filter gyroscope data.
     * Gyro data is time-sensitive (needed immediately for control), 
     * so we prioritize response time over filtering aggressiveness.
     * Low-pass removes high-frequency vibration noise effectively.
     */
    gyro_accel_data.gyro.gyro_x = Common_Filter_LowPass(gyro_accel_data.gyro.gyro_x, last_gyro.gyro_x);
    gyro_accel_data.gyro.gyro_y = Common_Filter_LowPass(gyro_accel_data.gyro.gyro_y, last_gyro.gyro_y);
    gyro_accel_data.gyro.gyro_z = Common_Filter_LowPass(gyro_accel_data.gyro.gyro_z, last_gyro.gyro_z);

    last_gyro.gyro_x = gyro_accel_data.gyro.gyro_x;
    last_gyro.gyro_y = gyro_accel_data.gyro.gyro_y;
    last_gyro.gyro_z = gyro_accel_data.gyro.gyro_z;

    /*
     * Step 3: Kalman filter accelerometer data.
     * Accelerometer has larger random noise but lower drift than gyro.
     * Kalman filter adaptively smooths while preserving dynamic response.
     */
    gyro_accel_data.accel.accel_x = Common_Filter_KalmanFilter(&kfs[0], gyro_accel_data.accel.accel_x);
    gyro_accel_data.accel.accel_y = Common_Filter_KalmanFilter(&kfs[1], gyro_accel_data.accel.accel_y);
    gyro_accel_data.accel.accel_z = Common_Filter_KalmanFilter(&kfs[2], gyro_accel_data.accel.accel_z);

    /*
     * Step 4: Complementary filter attitude estimation.
     * Accelerometer provides absolute attitude reference (drift-free but noisy).
     * Gyroscope provides fast dynamic response (but drifts over time).
     * The complementary filter fuses both optimally.
     */
    Common_IMU_GetEulerAngle(&gyro_accel_data, &euler_angle, 0.006);
}

void App_flight_pid_process(void)
{
    /* ---- Pitch (forward/backward tilt) ---- */
    /* Map remote pitch (0-1000, center 500) to target angle ±25 degrees */
    pitch_pid.desire = (remote_data.pit - 500) / 20.0f;
    pitch_pid.measure = euler_angle.pitch;
    /* Inner loop measures angular rate in dps */
    gyro_y_pid.measure = (gyro_accel_data.gyro.gyro_y * 2000.0f / 32768.0f);

    Com_PID_Calc_Chain(&pitch_pid, &gyro_y_pid);

    /* ---- Roll (left/right tilt) ---- */
    roll_pid.desire = (remote_data.rol - 500) / 20.0f;
    roll_pid.measure = euler_angle.roll;
    gyro_x_pid.measure = (gyro_accel_data.gyro.gyro_x * 2000.0f / 32768.0f);

    Com_PID_Calc_Chain(&roll_pid, &gyro_x_pid);

    /*
     * ---- Yaw (rotation around vertical axis) ----
     * Yaw control is less critical for basic flight; main goal is to 
     * prevent uncontrolled spinning. Yaw range: ±10 degrees.
     */
    yaw_pid.desire = (remote_data.yaw - 500) / 50.0f;
    yaw_pid.measure = euler_angle.yaw;
    gyro_z_pid.measure = (gyro_accel_data.gyro.gyro_z * 2000.0f / 32768.0f);

    Com_PID_Calc_Chain(&yaw_pid, &gyro_z_pid);
}

void App_flight_control_motor(void)
{
    /*
     * Motor mixing for X-configuration quadcopter:
     *   Front-Left:  +pitch -roll +yaw
     *   Front-Right: +pitch +roll -yaw  
     *   Rear-Left:   -pitch -roll -yaw
     *   Rear-Right:  -pitch +roll +yaw
     * 
     * Each motor = throttle_base + pitch_correction ± roll_correction ± yaw_correction
     * Yaw correction is clamped to ±100 to prevent strong yaw from disturbing flight.
     */
    switch (flight_state)
    {
        case IDLE:
            left_top_motor.speed     = 0;
            left_bottom_motor.speed  = 0;
            right_top_motor.speed    = 0;
            right_bottom_motor.speed = 0;
            break;

        case NORMAL:
            left_top_motor.speed     = remote_data.thr + gyro_y_pid.output - gyro_x_pid.output + Com_limit(gyro_z_pid.output, 100, -100);
            left_bottom_motor.speed  = remote_data.thr - gyro_y_pid.output - gyro_x_pid.output - Com_limit(gyro_z_pid.output, 100, -100);
            right_top_motor.speed    = remote_data.thr + gyro_y_pid.output + gyro_x_pid.output - Com_limit(gyro_z_pid.output, 100, -100);
            right_bottom_motor.speed = remote_data.thr - gyro_y_pid.output + gyro_x_pid.output + Com_limit(gyro_z_pid.output, 100, -100);
            break;

        case FIX_HEIGHT:
            /* Same as NORMAL but with altitude hold PID output added */
            left_top_motor.speed     = remote_data.thr + gyro_y_pid.output - gyro_x_pid.output + Com_limit(gyro_z_pid.output, 100, -100) + height_pid.output;
            left_bottom_motor.speed  = remote_data.thr - gyro_y_pid.output - gyro_x_pid.output - Com_limit(gyro_z_pid.output, 100, -100) + height_pid.output;
            right_top_motor.speed    = remote_data.thr + gyro_y_pid.output + gyro_x_pid.output - Com_limit(gyro_z_pid.output, 100, -100) + height_pid.output;
            right_bottom_motor.speed = remote_data.thr - gyro_y_pid.output + gyro_x_pid.output + Com_limit(gyro_z_pid.output, 100, -100) + height_pid.output;
            break;

        case FAIL:
            /*
             * Emergency: gradually reduce motor speed (2 units per 6ms cycle).
             * This provides a controlled descent rather than dropping instantly.
             * Once all motors reach zero, notify com_task to transition to IDLE.
             */
            left_top_motor.speed     -= 2;
            left_bottom_motor.speed  -= 2;
            right_top_motor.speed    -= 2;
            right_bottom_motor.speed -= 2;

            if (left_top_motor.speed <= 0 && left_bottom_motor.speed <= 0 
             && right_top_motor.speed <= 0 && right_bottom_motor.speed <= 0)
            {
                /* Emergency descent complete, signal com_task to reset state machine */
                xTaskNotifyGive(com_task_handle);
            }
            break;

        default:
            break;
    }

    /* Clamp all motor speeds to [0, MAX_MOTOR_SPEED] for safe operation */
    left_top_motor.speed     = Com_limit(left_top_motor.speed,     MAX_MOTOR_SPEED, 0);
    left_bottom_motor.speed  = Com_limit(left_bottom_motor.speed,  MAX_MOTOR_SPEED, 0);
    right_top_motor.speed    = Com_limit(right_top_motor.speed,    MAX_MOTOR_SPEED, 0);
    right_bottom_motor.speed = Com_limit(right_bottom_motor.speed, MAX_MOTOR_SPEED, 0);

    /*
     * Safety interlock: if throttle stick is below threshold, 
     * force all motors to 0 regardless of PID output.
     * Prevents accidental takeoff during pre-flight checks.
     */
    if (remote_data.thr < THROTTLE_SAFETY_THRESHOLD)
    {
        left_top_motor.speed     = 0;
        left_bottom_motor.speed  = 0;
        right_top_motor.speed    = 0;
        right_bottom_motor.speed = 0;
    }

    /* Apply computed speeds to motor PWM */
    Int_motor_set_speed(&left_top_motor);
    Int_motor_set_speed(&left_bottom_motor);
    Int_motor_set_speed(&right_top_motor);
    Int_motor_set_speed(&right_bottom_motor);
}

void App_flight_fix_height_pid_process(void)
{
    /*
     * Altitude hold PID runs at 24ms intervals (decimated from 6ms flight loop).
     * This matches the VL53L1X sensor update rate (~50Hz max).
     * Target height was captured when entering FIX_HEIGHT state.
     */
    height_pid.desire  = fix_height;
    height_pid.measure = Int_VL53L1X_GetDistance();
    Com_PID_Calc(&height_pid);
}
