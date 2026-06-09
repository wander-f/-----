/**
 * @file    Int_IP5305T.h
 * @brief   IP5305T power management IC interface
 * @details Controls IP5305T via simulated button presses on POWER_KEY pin.
 *          IP5305T detects >50ms low level as a button press.
 *          Two presses within 1 second triggers shutdown.
 */

#ifndef __INT_IP5305T__
#define __INT_IP5305T__

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

/**
 * @brief  Simulate button press to wake IP5305T (prevent auto-shutdown)
 * @details Pulls POWER_KEY low for 100ms to simulate a button press.
 *          IP5305T auto-shuts off after ~10s without load; call periodically.
 */
void Int_IP5305T_start(void);

/**
 * @brief  Simulate double-press to trigger IP5305T shutdown
 * @details IP5305T protocol: two button presses within 1 second = shutdown.
 *          Sequence: press 100ms -> release -> wait 200ms -> press 100ms -> release
 */
void Int_IP5305T_shutdown(void);

#endif /* __INT_IP5305T__ */
