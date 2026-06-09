/**
 * @file    Int_IP5305T.c
 * @brief   IP5305T power management IC implementation
 * @details Simulates button presses on POWER_KEY pin (PB2).
 *          Single press (>50ms) = wake/lengthen output.
 *          Two presses within 1 second = shutdown output.
 */

#include "Int_IP5305T.h"

void Int_IP5305T_start(void)
{
    /* 
     * Simulate button press: pull low for 100ms.
     * IP5305T detects >50ms low as a valid press.
     * Must be called every ~10s to prevent auto-shutdown.
     */
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_RESET);
    vTaskDelay(100);
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_SET);
}

void Int_IP5305T_shutdown(void)
{
    /*
     * IP5305T shutdown protocol: two button presses within 1 second.
     * 
     * First press:  100ms low -> release
     * Wait 200ms (gap between presses)
     * Second press: 100ms low -> release
     * 
     * Total sequence: ~400ms, well within the 1s window.
     */
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_RESET);
    vTaskDelay(100);
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_SET);
    vTaskDelay(200);

    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_RESET);
    vTaskDelay(100);
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_SET);
}
