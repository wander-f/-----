/**
 * @file    Int_led.c
 * @brief   LED control implementation
 * @details All LEDs are active-low: GPIO reset = on, set = off.
 */

#include "Int_led.h"

void Int_led_turn_on(LED_Struct *led)
{
    /* Drive pin low to turn on LED (active-low) */
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_RESET);
}

void Int_led_turn_off(LED_Struct *led)
{
    /* Drive pin high to turn off LED (active-low) */
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_SET);
}

void Int_led_toggle(LED_Struct *led)
{
    HAL_GPIO_TogglePin(led->port, led->pin);
}
