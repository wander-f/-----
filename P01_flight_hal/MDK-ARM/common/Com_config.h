/**
 * @file    Com_config.h
 * @brief   Common type definitions and configuration constants
 * @details Defines data structures shared across all flight control modules:
 *          - Remote control data format
 *          - Flight states and state machine enums
 *          - IMU sensor data structures
 *          - Euler angle structure
 */

#ifndef _COM_CONFIG_H
#define _COM_CONFIG_H

#include "main.h"

/**
 * @brief Remote control connection state
 */
typedef enum
{
    REMOTE_CONNECTED = 0,       /**< Successfully receiving remote data */
    REMOTE_DISCONNECTED,        /**< Lost connection to remote controller */
} Remote_State;

/**
 * @brief Flight state machine states
 */
typedef enum
{
    IDLE = 0,                   /**< Motors locked, awaiting unlock sequence */
    NORMAL,                     /**< Normal flight mode, manual control */
    FIX_HEIGHT,                 /**< Altitude hold mode active */
    FAIL,                       /**< Failure state (e.g., signal lost), emergency landing */
} Flight_State;

/**
 * @brief Throttle unlock sequence states
 * 
 * Safety interlock requiring a specific stick sequence to arm motors:
 * FREE -> MAX (thr>900, hold 1s+) -> LEAVE_MAX -> MIN (thr<100, hold 1s) -> UNLOCK
 */
typedef enum
{
    FREE = 0,                   /**< Initial state, awaiting throttle-max action */
    MAX,                        /**< Throttle held at maximum */
    LEAVE_MAX,                  /**< Throttle leaving maximum position */
    MIN,                        /**< Throttle held at minimum for confirmation */
    UNLOCK,                     /**< Unlock sequence complete, motors armed */
} Thr_state;

/**
 * @brief Parsed remote control data (post-decoding)
 */
typedef struct
{
    int16_t thr;                /**< Throttle value (0~1000) */
    int16_t yaw;                /**< Yaw value (0~1000, center=500) */
    int16_t pit;                /**< Pitch value (0~1000, center=500) */
    int16_t rol;                /**< Roll value (0~1000, center=500) */
    uint8_t shutdown;           /**< Shutdown flag: 1=send shutdown command */
    uint8_t fix_height;         /**< Altitude hold toggle: 1=toggle on/off */
} Remote_Data;

/**
 * @brief 3-axis gyroscope raw data (16-bit ADC value)
 * 
 * Coordinate convention:
 *   - gyro_x positive = roll right
 *   - gyro_y positive = pitch forward
 *   - gyro_z positive = yaw counter-clockwise
 */
typedef struct
{
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} Gyro_struct;

/**
 * @brief 3-axis accelerometer raw data (16-bit ADC value)
 */
typedef struct
{
    int16_t accel_x;            /**< Forward acceleration positive */
    int16_t accel_y;            /**< Leftward acceleration positive */
    int16_t accel_z;            /**< Upward acceleration positive */
} Accel_struct;

/**
 * @brief Combined 6-axis sensor data (gyroscope + accelerometer)
 */
typedef struct
{
    Gyro_struct gyro;
    Accel_struct accel;
} Gyro_Accel_Struct;

/**
 * @brief Euler angles computed from IMU sensor fusion
 */
typedef struct
{
    float yaw;                  /**< Yaw angle (degrees) */
    float pitch;                /**< Pitch angle (degrees) */
    float roll;                 /**< Roll angle (degrees) */
} Euler_struct;

#endif /* !_COM_CONFIG_H */
