/**
 * @file    App_display.h
 * @brief   Remote controller OLED display layout and interface
 * @details Defines screen coordinates and layout constants for 128°¡64 OLED.
 *          Provides bar chart rendering for channel visualization.
 *
 * Screen layout:
 *   Y0(0)   : "…–πËπ»«∂»Î Ω" (6 Chinese characters, centered)
 *   Y1(14)  : Channel number + battery voltage
 *   Y2(26)  : THR bar + ROL bar
 *   Y3(38)  : YAW bar + PIT bar
 *   Y4(50)  : (reserved)
 */

#ifndef __APP_DISPLAY_H__
#define __APP_DISPLAY_H__

#include "Inf_OLED.h"
#include "Int_SI24R1.h"
#include "App_process_data.h"

/* ======================== Row Y Coordinates ======================== */

#define Y0  0   /**< Title row */
#define Y1  14  /**< Channel + voltage row */
#define Y2  26  /**< THR + ROL row */
#define Y3  38  /**< YAW + PIT row */

/* ======================== Title Row ======================== */

#define LINE1_BEGIN  28  /**< "…–πËπ»«∂»Î Ω" starting X coordinate */

/* ======================== Channel & Voltage Row ======================== */

#define LINE2_BEGIN      5   /**< Channel number starting X */
#define VOLTAGE_LABEL_X  69  /**< "V: " label starting X */
#define VOLTAGE_VALUE_X  93  /**< Voltage value starting X */

/* ======================== THR / ROL Row ======================== */

#define LINE3_BEGIN    5   /**< "THR:" label X */
#define THR_BAR1_X    35   /**< THR bar segment 1 X */
#define THR_BAR2_X    47   /**< THR bar segment 2 X */
#define LINE3_BEGIN2  65   /**< "ROL:" label X */
#define ROL_BAR1_X    95   /**< ROL bar segment 1 X */
#define ROL_BAR2_X    107  /**< ROL bar segment 2 X */

/* ======================== YAW / PIT Row ======================== */

#define LINE4_BEGIN   5    /**< "YAW:" label X */
#define YAW_BAR1_X   35    /**< YAW bar segment 1 X */
#define YAW_BAR2_X   47    /**< YAW bar segment 2 X */
#define LINE4_BEGIN2 65    /**< "PIT:" label X */
#define PIT_BAR1_X   95    /**< PIT bar segment 1 X */
#define PIT_BAR2_X   107   /**< PIT bar segment 2 X */

/* ======================== Function Prototypes ======================== */

/**
 * @brief  Initialize OLED display hardware
 */
void App_display_init(void);

/**
 * @brief  Refresh OLED display contents
 * @details Renders all screen elements: title -> channel -> voltage ->
 *          THR bar -> ROL bar -> YAW bar -> PIT bar. Calls OLED_Refresh_Gram().
 */
void App_display_show(void);

#endif /* __APP_DISPLAY_H__ */
