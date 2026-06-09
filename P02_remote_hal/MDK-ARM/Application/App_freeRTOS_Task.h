/**
 * @file    App_freeRTOS_Task.h
 * @brief   Remote controller FreeRTOS task declarations and startup interface
 * @details Declares 5 FreeRTOS task handles for power, communication, keys,
 *          joystick, and OLED display tasks.
 *          STM32F103C8T6 SRAM = 20KB, 12KB allocated to FreeRTOS.
 */

#ifndef __APP_FREERTOS_TASK_H__
#define __APP_FREERTOS_TASK_H__

#include "FreeRTOS.h"
#include "task.h"
#include "Com_debug.h"
#include "Int_IP5305T.h"
#include "Int_SI24R1.h"
#include "App_process_data.h"
#include "App_transmit_data.h"
#include "App_display.h"

/** @brief Power management task handle */
extern TaskHandle_t power_task_handle;
/** @brief Communication task handle */
extern TaskHandle_t com_task_handle;
/** @brief Key scan task handle */
extern TaskHandle_t key_task_handle;
/** @brief Joystick task handle */
extern TaskHandle_t joy_task_handle;
/** @brief OLED display task handle */
extern TaskHandle_t oled_task_handle;

/**
 * @brief  Create all FreeRTOS tasks and start the scheduler
 * @note   Hardware must be initialized before calling. Never returns.
 */
void App_freeRTOS_start(void);

#endif /* __APP_FREERTOS_TASK_H__ */
