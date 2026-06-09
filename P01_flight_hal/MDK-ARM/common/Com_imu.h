/**
 * @file    Com_imu.h
 * @brief   IMU attitude estimation interface
 * @details Implements complementary filter (quaternion-based) for 6-axis sensor fusion.
 *          Combines gyroscope integration (fast dynamics) with accelerometer 
 *          reference (drift-free attitude) to compute Euler angles.
 */

#ifndef __COMMON_IMU_H
#define __COMMON_IMU_H

#include "Com_debug.h"
#include "Com_config.h"
#include "math.h"

/**
 * @brief Quaternion structure (q0 + q1*i + q2*j + q3*k)
 */
typedef struct
{
    float q0;
    float q1;
    float q2;
    float q3;
} Quaternion_Struct;

/** @brief Radians-to-degrees conversion factor (180/pi) */
extern float RtA;

/** @brief Gyroscope sensitivity: (degrees/second) per LSB */
extern float Gyro_G;

/** @brief Gyroscope sensitivity: (radians/second) per LSB */
extern float Gyro_Gr;

/**
 * @brief  Complementary filter attitude estimation: 6-axis -> Euler angles
 * @details Fuses accelerometer (low-frequency stable) and gyroscope (high-frequency responsive).
 *          Algorithm: extract gravity from rotation matrix -> cross-product error 
 *          -> PI compensator corrects gyro drift -> 1st-order Runge-Kutta quaternion update 
 *          -> extract Euler angles from quaternion.
 * @param gyro_accel  MPU6050 6-axis raw data (calibrated and filtered)
 * @param euler_angle Output: computed Euler angles (degrees)
 * @param dt          Sampling period in seconds (e.g., 0.006 for 6ms)
 */
void Common_IMU_GetEulerAngle(Gyro_Accel_Struct *gyro_accel,
                              Euler_struct *euler_angle,
                              float dt);

/**
 * @brief  Get tilt-compensated Z-axis acceleration
 * @details Projects accelerometer vector onto the world-frame Z axis,
 *          accounting for gravity components rotated by vehicle tilt.
 * @return Normalized Z-axis acceleration value
 */
float Common_IMU_GetNormAccZ(void);

#endif /* __COMMON_IMU_H */
