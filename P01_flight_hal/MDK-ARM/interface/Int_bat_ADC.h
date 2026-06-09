/**
 * @file    Int_bat_ADC.h
 * @brief   Battery voltage ADC sampling interface
 * @details ADC1_IN9 (PB1) via 2:1 resistor divider.
 *          Formula: actual_voltage = ADC_value * 3.3 / 4095 * 2
 */

#ifndef __INT_BAT_ADC__
#define __INT_BAT_ADC__

#include "adc.h"

/**
 * @brief  Initialize battery voltage ADC sampling
 * @details Enables the measurement path by pulling BAT_ADC_EN low,
 *          then starts ADC1 single conversion.
 */
void Int_bat_ADC_Init(void);

/**
 * @brief  Read current battery voltage
 * @return Battery voltage in volts (e.g., 7.4V for 2S LiPo)
 */
float Int_bat_ADC_Read(void);

#endif /* __INT_BAT_ADC__ */
