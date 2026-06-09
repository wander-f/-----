/**
 * @file    App_flight.h
 * @brief   Flight control task interface
 * @details High-level flight control functions called by the FreeRTOS flight task.
 *          Wraps sensor fusion, PID control, motor mixing, and altitude hold.
 */

#ifndef __APP_FLIGHT__
#define __APP_FLIGHT__

#include "math.h"
#include "Com_debug.h"
#include "Com_filter.h"
#include "Com_imu.h"
#include "Com_pid.h"
#include "Int_motor.h"
#include "Int_mpu6050.h"
#include "Int_VL53L1X.h"

/**
 * @brief  Initialize flight control hardware
 * @details Initializes MPU6050, starts all motor PWM outputs, and initializes VL53L1X.
 */
void App_flight_init(void);

/**
 * @brief  Read sensors and compute Euler angles
 * @details Pipeline: MPU6050 read -> gyro low-pass filter -> accel Kalman filter
 *          -> complementary filter attitude estimation
 */
void App_flight_get_euler_angle(void);

/**
 * @brief  Compute cascaded PID outputs for pitch/roll/yaw
 * @details Sets PID setpoints from remote data, then computes outer angle loop
 *          and inner rate loop cascaded PID for all three axes.
 */
void App_flight_pid_process(void);

/**
 * @brief  Mix PID outputs into motor speeds and apply PWM
 * @details State-dependent mixing logic. Clamps motor speeds to [0, 700].
 *          Safety override: throttle < 50 forces all motors to 0.
 */
void App_flight_control_motor(void);

/**
 * @brief  Altitude hold PID computation
 * @details Runs at 24ms intervals. Uses VL53L1X distance as feedback,
 *          target height was captured when FIX_HEIGHT state was entered.
 */
void App_flight_fix_height_pid_process(void);

#endif /* __APP_FLIGHT__ */
