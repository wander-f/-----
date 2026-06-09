/**
 * @file    App_process_data.h
 * @brief   Remote controller data processing interface
 * @details Defines joystick data structure and remote data structure.
 *          Provides key processing, joystick processing, and calibration functions.
 */

#ifndef __APP_PROCESS_DATA_H__
#define __APP_PROCESS_DATA_H__

#include "Int_joystick.h"
#include "Int_key.h"
#include "Com_debug.h"
#include "Com_tool.h"

/**
 * @brief Remote control output data - final processed values to transmit
 */
typedef struct
{
    int16_t thr;        /**< Throttle value 0~1000 (inverted) */
    int16_t yaw;        /**< Yaw value 0~1000 */
    int16_t pit;        /**< Pitch value 0~1000 */
    int16_t rol;        /**< Roll value 0~1000 */
    uint8_t shutdown;   /**< Shutdown command flag: 1=send shutdown */
    uint8_t fix_height; /**< Altitude hold toggle: 1=toggle on/off */
} Remote_Data;

/** @brief Processed joystick data, available for other modules to read */
extern Joystick_Struct joystick;
/** @brief Final remote output data for transmission and display */
extern Remote_Data remote_data;

/**
 * @brief  Process key press data
 * @details Handles KEY_UP/DOWN for pitch trim, KEY_LEFT/RIGHT for roll trim,
 *          KEY_LEFT_X for shutdown, KEY_RIGHT_X for altitude hold toggle,
 *          KEY_RIGHT_X_LONG for joystick calibration.
 */
void App_process_key_data(void);

/**
 * @brief  Process joystick ADC data
 * @details In critical section: read ADC -> scale (0~4095 to 0~1000) ->
 *          invert polarity -> apply calibration offset -> apply key trim ->
 *          clamp -> write to Remote_Data.
 */
void App_process_joystick_data(void);

/**
 * @brief  Calibrate joystick zero offsets
 * @details Clears key trims, then samples 10 readings and averages offsets.
 *          THR calibrates to 0, YAW/PIT/ROL calibrates to 500 (center).
 */
void App_calibrate_joystick(void);

#endif /* __APP_PROCESS_DATA_H__ */
