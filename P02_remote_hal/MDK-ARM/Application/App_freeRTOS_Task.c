/**
 * @file    App_freeRTOS_Task.c
 * @brief   Remote controller FreeRTOS multi-task implementation
 * @details Creates 5 periodic tasks: power, communication, key scan, joystick, OLED.
 *          System tick = 1000Hz (1ms).
 *
 * Task table (descending priority):
 *   power_task  (pri=4, 10s)   - IP5305T keep-alive
 *   com_task    (pri=3, 10ms)  - SI24R1 data transmit/receive
 *   key_task    (pri=2, 20ms)  - Key scanning, trim, calibration
 *   joy_task    (pri=2, 20ms)  - ADC joystick data processing
 *   oled_task   (pri=1, 100ms) - OLED display refresh
 */

#include "App_freeRTOS_Task.h"

/* ======================== Task Configurations ======================== */

#define POWER_TASK_STACK_SIZE   128
#define POWER_TASK_PRIORITY     4
#define POWER_TASK_PERIOD       10000

#define COM_TASK_STACK_SIZE     128
#define COM_TASK_PRIORITY       3
#define COM_TASK_PERIOD         10

#define KEY_TASK_STACK_SIZE     128
#define KEY_TASK_PRIORITY       2
#define KEY_TASK_PERIOD         20

#define JOY_TASK_STACK_SIZE     128
#define JOY_TASK_PRIORITY       2
#define JOY_TASK_PERIOD         20

#define OLED_TASK_STACK_SIZE    128
#define OLED_TASK_PRIORITY      1
#define OLED_TASK_PERIOD        100

/* ======================== Task Handles ======================== */

TaskHandle_t power_task_handle;
TaskHandle_t com_task_handle;
TaskHandle_t key_task_handle;
TaskHandle_t joy_task_handle;
TaskHandle_t oled_task_handle;

/* ======================== Forward Declarations ======================== */

static void power_task(void *parameter);
static void com_task(void *parameter);
static void key_task(void *parameter);
static void joy_task(void *parameter);
static void oled_task(void *parameter);

/* ======================== Public Interface ======================== */

void App_freeRTOS_start(void)
{
    /* Power task first: prevents IP5305T auto-shutdown during other task init */
    xTaskCreate(power_task, "power_task", POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_task_handle);
    xTaskCreate(com_task,   "com_task",   COM_TASK_STACK_SIZE,   NULL, COM_TASK_PRIORITY,   &com_task_handle);
    xTaskCreate(key_task,   "key_task",   KEY_TASK_STACK_SIZE,   NULL, KEY_TASK_PRIORITY,   &key_task_handle);
    xTaskCreate(joy_task,   "joy_task",   JOY_TASK_STACK_SIZE,   NULL, JOY_TASK_PRIORITY,   &joy_task_handle);
    xTaskCreate(oled_task,  "oled_task",  OLED_TASK_STACK_SIZE,  NULL, OLED_TASK_PRIORITY,  &oled_task_handle);

    vTaskStartScheduler();
}

/* ======================== Power Task ======================== */

/**
 * @brief  Periodically wake IP5305T to prevent auto-shutdown
 * @details IP5305T auto-shuts off after ~10s without load.
 *          This task simulates a button press every 10s to keep power active.
 */
static void power_task(void *parameter)
{
    (void)parameter;
    TickType_t last_wake_time = xTaskGetTickCount();

    while (1)
    {
        vTaskDelayUntil(&last_wake_time, POWER_TASK_PERIOD);
        Int_IP5305T_start();
    }
}

/* ======================== Joystick Task ======================== */

/**
 * @brief  Read and process joystick ADC values at 20ms intervals
 * @details Initializes ADC+DMA once, then loops calling the processing pipeline.
 */
static void joy_task(void *parameter)
{
    (void)parameter;
    TickType_t last_wake_time = xTaskGetTickCount();

    Int_joystick_init();

    while (1)
    {
        App_process_joystick_data();
        vTaskDelayUntil(&last_wake_time, JOY_TASK_PERIOD);
    }
}

/* ======================== Key Scan Task ======================== */

/**
 * @brief  Scan physical keys and apply trim/calibration at 20ms intervals
 */
static void key_task(void *parameter)
{
    (void)parameter;
    TickType_t last_wake_time = xTaskGetTickCount();

    while (1)
    {
        App_process_key_data();
        vTaskDelayUntil(&last_wake_time, KEY_TASK_PERIOD);
    }
}

/* ======================== Communication Task ======================== */

/**
 * @brief  Transmit remote data and receive telemetry at 10ms intervals
 * @details Uses vTaskDelay (not vTaskDelayUntil) because transmission timing
 *          is variable - we want the remote and flight controller to
 *          gradually phase-align their 10ms cycles.
 */
static void com_task(void *parameter)
{
    (void)parameter;

    while (1)
    {
        App_transmit_data();
        vTaskDelay(COM_TASK_PERIOD);
    }
}

/* ======================== OLED Display Task ======================== */

/**
 * @brief  Refresh OLED display at 100ms intervals
 */
static void oled_task(void *parameter)
{
    (void)parameter;
    TickType_t last_wake_time = xTaskGetTickCount();

    App_display_init();

    while (1)
    {
        App_display_show();
        vTaskDelayUntil(&last_wake_time, OLED_TASK_PERIOD);
    }
}
