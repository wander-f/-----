/**
 * @file    Int_bat_ADC.c
 * @brief   Battery voltage ADC sampling implementation
 * @details ADC1_IN9 (PB1) with 2:1 resistor divider.
 *          Measurement path enabled via BAT_ADC_EN (PB5, active low).
 *          Formula: V_bat = ADC_value * 3.3 / 4095 * 2
 */

#include "Int_bat_ADC.h"

void Int_bat_ADC_Init(void)
{
    /* Enable voltage divider measurement path (active low) */
    HAL_GPIO_WritePin(BAT_ADC_EN_GPIO_Port, BAT_ADC_EN_Pin, GPIO_PIN_RESET);

    /* Start ADC1 single conversion */
    HAL_ADC_Start(&hadc1);
}

float Int_bat_ADC_Read(void)
{
    uint32_t adc_value = HAL_ADC_GetValue(&hadc1);

    /*
     * ADC is 12-bit (0-4095), Vref = 3.3V, divider ratio = 2:1.
     * V_bat = ADC_value * Vref / 4095 * divider_ratio
     */
    float voltage = (adc_value * 3.3f / 4095.0f) * 2.0f;

    return voltage;
}
