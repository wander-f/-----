/**
 * @file    Com_imu.c
 * @brief   IMU attitude estimation implementation (complementary filter)
 * @details Implements quaternion-based complementary filter for 6-axis sensor fusion.
 *          Algorithm: extract gravity from rotation matrix -> cross-product error
 *          -> PI compensator corrects gyroscope drift -> 1st-order Runge-Kutta
 *          quaternion update -> normalize -> extract Euler angles.
 */

#include "Com_imu.h"

/* ======================== Conversion Constants ======================== */

float RtA   = 57.2957795f;   /**< Radians to degrees: 180/pi */
float Gyro_G  = 4000.0f / 65536.0f;   /**< Gyro sensitivity: dps per LSB (range ±2000dps) */
float Gyro_Gr = 4000.0f / 65536.0f / 180.0f * 3.1415926f;  /**< Gyro sensitivity: rad/s per LSB */

#define squa(Sq) (((float)Sq) * ((float)Sq))

/* ======================== Static Variables ======================== */

/** Z-axis normalized acceleration (tilt-compensated) */
static float normAccz = 0;

/* ======================== Fast Inverse Square Root ======================== */

/**
 * @brief  Fast inverse square root (Quake III algorithm)
 * @details Uses bit-level manipulation for initial approximation, 
 *          then one Newton-Raphson iteration for refinement.
 *          Significantly faster than 1.0f/sqrtf() on Cortex-M3 without FPU.
 * @param number Input value
 * @return 1/sqrt(number)
 */
static float fast_inv_sqrt(float number)
{
    long i;
    float x2, y;
    const float threehalfs = 1.5F;

    x2 = number * 0.5F;
    y  = number;
    i  = *(long *)&y;
    i  = 0x5f3759df - (i >> 1);  /* Magic constant for initial guess */
    y  = *(float *)&i;
    y  = y * (threehalfs - (x2 * y * y));  /* One Newton iteration */

    return y;
}

/* ======================== Attitude Estimation ======================== */

void Common_IMU_GetEulerAngle(Gyro_Accel_Struct *gyro_accel,
                              Euler_struct *euler_angle,
                              float dt)
{
    /*
     * Local structure for 3D vector operations with named fields (x, y, z).
     * This improves code readability compared to indexed arrays.
     */
    struct Vector3D
    {
        float x;
        float y;
        float z;
    };

    struct Vector3D gravity;       /**< Gravity vector extracted from rotation matrix */
    struct Vector3D acc_norm;      /**< Normalized accelerometer reading */
    struct Vector3D gyro_comp;     /**< Gyroscope with acceleration compensation */
    struct Vector3D acc_gravity_error;  /**< Cross-product error between accel and gravity */

    static struct Vector3D gyro_integral_error = {0};  /**< Integral of gyro drift error */
    static float kp_def = 0.8f;     /**< Proportional gain for gyro correction */
    static float ki_def = 0.0003f;  /**< Integral gain for gyro bias estimation */
    static Quaternion_Struct quat = {1, 0, 0, 0};  /**< Attitude quaternion (stored) */

    float q0_dot, q1_dot, q2_dot, q3_dot;  /**< Quaternion derivatives */
    float norm;                             /**< Normalization factor */
    float half_dt = dt * 0.5f;

    /*
     * Step 1: Extract gravity vector from the current rotation matrix.
     * The rotation matrix's third column represents the body-frame Z-axis
     * projected onto the world frame - this IS the estimated gravity vector.
     */
    gravity.x = 2.0f * (quat.q1 * quat.q3 - quat.q0 * quat.q2);
    gravity.y = 2.0f * (quat.q0 * quat.q1 + quat.q2 * quat.q3);
    gravity.z = 1.0f - 2.0f * (quat.q1 * quat.q1 + quat.q2 * quat.q2);

    /*
     * Step 2: Normalize accelerometer readings.
     * We use fast inverse sqrt to avoid expensive division.
     * Normalization removes magnitude dependency, keeping only direction.
     */
    norm = fast_inv_sqrt(squa(gyro_accel->accel.accel_x)
                       + squa(gyro_accel->accel.accel_y)
                       + squa(gyro_accel->accel.accel_z));

    acc_norm.x = gyro_accel->accel.accel_x * norm;
    acc_norm.y = gyro_accel->accel.accel_y * norm;
    acc_norm.z = gyro_accel->accel.accel_z * norm;

    /*
     * Step 3: Cross-product error = accel × gravity.
     * 
     * When the estimated attitude is correct, measured acceleration direction 
     * should match the extracted gravity direction. Any discrepancy is an
     * error signal proportional to the angular misalignment (small angle approx).
     */
    acc_gravity_error.x = (acc_norm.y * gravity.z - acc_norm.z * gravity.y);
    acc_gravity_error.y = (acc_norm.z * gravity.x - acc_norm.x * gravity.z);
    acc_gravity_error.z = (acc_norm.x * gravity.y - acc_norm.y * gravity.x);

    /*
     * Step 4: PI compensator - accumulate integral error for gyro bias estimation.
     * The integral term converges to the steady-state gyro drift.
     */
    gyro_integral_error.x += acc_gravity_error.x * ki_def;
    gyro_integral_error.y += acc_gravity_error.y * ki_def;
    gyro_integral_error.z += acc_gravity_error.z * ki_def;

    /*
     * Step 5: Correct gyroscope readings with acceleration-derived error.
     * Result is in radians/second for quaternion integration.
     * P term provides immediate correction; I term eliminates steady-state drift.
     */
    gyro_comp.x = gyro_accel->gyro.gyro_x * Gyro_Gr + kp_def * acc_gravity_error.x + gyro_integral_error.x;
    gyro_comp.y = gyro_accel->gyro.gyro_y * Gyro_Gr + kp_def * acc_gravity_error.y + gyro_integral_error.y;
    gyro_comp.z = gyro_accel->gyro.gyro_z * Gyro_Gr + kp_def * acc_gravity_error.z + gyro_integral_error.z;

    /*
     * Step 6: 1st-order Runge-Kutta quaternion integration.
     * dQ/dt = 0.5 * Q * omega  (quaternion derivative from angular velocity)
     * Then: Q_new = Q + dQ/dt * dt
     */
    q0_dot = (-quat.q1 * gyro_comp.x - quat.q2 * gyro_comp.y - quat.q3 * gyro_comp.z) * half_dt;
    q1_dot = ( quat.q0 * gyro_comp.x - quat.q3 * gyro_comp.y + quat.q2 * gyro_comp.z) * half_dt;
    q2_dot = ( quat.q3 * gyro_comp.x + quat.q0 * gyro_comp.y - quat.q1 * gyro_comp.z) * half_dt;
    q3_dot = (-quat.q2 * gyro_comp.x + quat.q1 * gyro_comp.y + quat.q0 * gyro_comp.z) * half_dt;

    quat.q0 += q0_dot;
    quat.q1 += q1_dot;
    quat.q2 += q2_dot;
    quat.q3 += q3_dot;

    /* Step 7: Normalize quaternion to prevent drift from numerical integration */
    norm = fast_inv_sqrt(squa(quat.q0) + squa(quat.q1) + squa(quat.q2) + squa(quat.q3));
    quat.q0 *= norm;
    quat.q1 *= norm;
    quat.q2 *= norm;
    quat.q3 *= norm;

    /*
     * Step 8: Extract Euler angles from quaternion.
     * 
     * Body-frame Z-axis in world coordinates (3rd column of rotation matrix):
     *   vec_z.x = 2*(q0*q2 - q1*q3)
     *   vec_z.y = 2*(q2*q3 + q0*q1)
     *   vec_z.z = 1 - 2*(q1² + q2²)
     * 
     * Pitch = arcsin(vec_z.x)
     * Roll  = atan2(vec_z.y, vec_z.z)
     */
    float vec_z_x = 2.0f * quat.q0 * quat.q2 - 2.0f * quat.q1 * quat.q3;
    float vec_z_y = 2.0f * quat.q2 * quat.q3 + 2.0f * quat.q0 * quat.q1;
    float vec_z_z = 1.0f - 2.0f * quat.q1 * quat.q1 - 2.0f * quat.q2 * quat.q2;

    /*
     * Yaw: integrate Z gyro rate, but only when movement exceeds threshold.
     * This filters out noise-induced drift when the vehicle is stationary.
     */
    float yaw_rate = gyro_accel->gyro.gyro_z * Gyro_G;
    if ((yaw_rate > 0.5f) || (yaw_rate < -0.5f))
    {
        euler_angle->yaw += yaw_rate * dt;
    }

    euler_angle->pitch = asinf(vec_z_x) * RtA;
    euler_angle->roll  = atan2f(vec_z_y, vec_z_z) * RtA;

    /*
     * Store tilt-compensated vertical acceleration.
     * Projects raw acceleration onto the world-frame Z axis using the rotation matrix.
     * This gives the true vertical acceleration even when the vehicle is tilted.
     */
    normAccz = gyro_accel->accel.accel_x * vec_z_x 
             + gyro_accel->accel.accel_y * vec_z_y 
             + gyro_accel->accel.accel_z * vec_z_z;
}

float Common_IMU_GetNormAccZ(void)
{
    return normAccz;
}
