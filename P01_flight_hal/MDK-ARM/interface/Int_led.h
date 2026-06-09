/**
 * @file    Int_led.h
 * @brief   LED control interface
 * @details Provides LED structure and on/off/toggle control functions.
 *          All LEDs are active-low (GPIO reset = on, set = off).
 */

#ifndef __INT_LED__
#define __INT_LED__

#include "main.h"

/**
 * @brief LED descriptor structure
 */
typedef struct
{
    GPIO_TypeDef *port;  /**< GPIO port */
    uint16_t      pin;   /**< GPIO pin number */
} LED_Struct;

/**
 * @brief  Turn on LED (drive pin low)
 * @param led Pointer to LED descriptor
 */
void Int_led_turn_on(LED_Struct *led);

/**
 * @brief  Turn off LED (drive pin high)
 * @param led Pointer to LED descriptor
 */
void Int_led_turn_off(LED_Struct *led);

/**
 * @brief  Toggle LED state
 * @param led Pointer to LED descriptor
 */
void Int_led_toggle(LED_Struct *led);

#endif /* __INT_LED__ */
