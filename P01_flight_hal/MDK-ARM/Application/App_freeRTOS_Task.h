/**
 * @file    App_freeRTOS_Task.h
 * @brief   Flight controller FreeRTOS task declarations and startup interface
 * @details Declares 4 FreeRTOS task handles and global state variables.
 *          STM32F103C8T6 SRAM = 20KB, 12KB allocated to FreeRTOS.
 */

#ifndef __APP_FREERTOS_TASK__
#define __APP_FREERTOS_TASK__

#include "FreeRTOS.h"
#include "task.h"
#include "Com_debug.h"
#include "Com_config.h"
#include "Int_IP5305T.h"
#include "Int_motor.h"
#include "Int_led.h"
#include "Int_SI24R1.h"
#include "Int_bat_ADC.h"
#include "App_receive_data.h"
#include "App_flight.h"

/**
 * @brief  Create all FreeRTOS tasks and start the scheduler
 * @note   Hardware peripherals must be initialized prior to calling this.
 *         This function never returns.
 */
void App_freeRTOS_start(void);

#endif /* __APP_FREERTOS_TASK__ */
