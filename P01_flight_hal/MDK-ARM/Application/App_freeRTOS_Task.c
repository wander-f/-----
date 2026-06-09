/**
 * @file    App_freeRTOS_Task.c
 * @brief   Flight controller FreeRTOS multi-task implementation
 * @details Creates 4 periodic tasks managing power, flight control, LED indication,
 *          and 2.4G communication. STM32F103C8T6: 20KB SRAM with 12KB for FreeRTOS.
 *
 * Task table (descending priority):
 *   power_task   (pri=4, 10s)  - Periodic IP5305T wake, receives shutdown notification
 *   com_task     (pri=4, 10ms) - Radio data receive, connection state, flight state
 *   flight_task  (pri=3, 6ms)  - Attitude estimation, PID control, motor output
 *   led_task     (pri=1, 100ms)- LED status indication
 *
 * @note Stack size 128 words (512B) per task. Priority 0 is reserved (idle).
 */

#include "App_freeRTOS_Task.h"

/* ======================== Global State Variables ======================== */

/** LED descriptors for 4 physical LEDs (top-left, top-right, bottom-right, bottom-left) */
LED_Struct left_top_led     = {.port = LED1_GPIO_Port, .pin = LED1_Pin};
LED_Struct right_top_led    = {.port = LED2_GPIO_Port, .pin = LED2_Pin};
LED_Struct right_bottom_led = {.port = LED3_GPIO_Port, .pin = LED3_Pin};
LED_Struct left_bottom_led  = {.port = LED4_GPIO_Port, .pin = LED4_Pin};

/** Current remote control connection status */
Remote_State remote_state = REMOTE_DISCONNECTED;

/** Current flight state machine state */
Flight_State flight_state = IDLE;

/** Parsed remote control data (post-validation) */
Remote_Data remote_data = {.thr = 0, .yaw = 500, .pit = 500, .rol = 500, .fix_height = 0, .shutdown = 0};

/** Altitude hold target height in mm (captured when FIX_HEIGHT entered) */
uint16_t fix_height = 0;

/** Battery voltage string buffer for telemetry back-transmission */
uint8_t back_buff[TX_PLOAD_WIDTH] = {0};

/* ======================== Task Handles ======================== */

TaskHandle_t power_task_handle;

/* ======================== Power Management Task ======================== */

#define POWER_TASK_STACK_SIZE   128 /**< Stack in words (128*4=512B) */
#define POWER_TASK_PRIORITY     4   /**< Highest priority (0=idle, max=4) */
#define POWER_TASK_PERIOD       10000 /**< Wake interval in ms */

/**
 * @brief  Keep IP5305T alive or process shutdown command
 * @details Uses ulTaskNotifyTake to block until either:
 *          - A shutdown notification is received (from com_task when remote shutdown=1)
 *          - Period expires (10s timeout), triggering a keep-alive pulse
 *          This avoids busy-waiting on the power management pin.
 */
static void power_task(void *parameter);

TaskHandle_t com_task_handle;

/* ======================== Communication Task ======================== */

#define COM_TASK_STACK_SIZE   128
#define COM_TASK_PRIORITY     4
#define COM_TASK_PERIOD       10

/**
 * @brief  Receive, validate, and process remote control data
 * @details Pipeline: SI24R1 receive -> frame validation -> connection state update 
 *          -> shutdown command dispatch -> flight state machine -> battery readback
 */
static void com_task(void *parameter);

/* ======================== Flight Control Task ======================== */

#define FLIGHT_TASK_STACK_SIZE   128
#define FLIGHT_TASK_PRIORITY     3
#define FLIGHT_TASK_PERIOD       6

/**
 * @brief  Main flight control loop: sensor fusion, PID, motor output
 * @details Runs at 166Hz (6ms). Sequence: read MPU6050 -> filter -> attitude 
 *          estimation -> cascaded PID -> motor mixing -> PWM output.
 *          Altitude hold PID runs at 1/4 rate (24ms) to match VL53L1X update.
 */
static void flight_task(void *parameter);

/* ======================== LED Indication Task ======================== */

#define LED_TASK_STACK_SIZE   128
#define LED_TASK_PRIORITY     1
#define LED_TASK_PERIOD       100

/**
 * @brief  Visual status indication via 4 LEDs
 * @details Top 2 LEDs: connection status (on=connected, off=disconnected)
 *          Bottom 2 LEDs: flight status (IDLE=slow blink, NORMAL=fast blink,
 *          FIX_HEIGHT=solid on, FAIL=off)
 */
static void led_task(void *parameter);

/* ======================== Task Implementations ======================== */

void App_freeRTOS_start(void)
{
    /*
     * Create tasks in dependency order. Power task first ensures IP5305T
     * doesn't auto-shutdown before other tasks initialize.
     */
    xTaskCreate(power_task,  "power_task",  POWER_TASK_STACK_SIZE,  NULL, POWER_TASK_PRIORITY,  &power_task_handle);
    xTaskCreate(flight_task, "flight_task", FLIGHT_TASK_STACK_SIZE, NULL, FLIGHT_TASK_PRIORITY, NULL);
    xTaskCreate(led_task,    "led_task",    LED_TASK_STACK_SIZE,    NULL, LED_TASK_PRIORITY,    NULL);
    xTaskCreate(com_task,    "com_task",    COM_TASK_STACK_SIZE,    NULL, COM_TASK_PRIORITY,    &com_task_handle);

    /* Transfer control to FreeRTOS scheduler - never returns */
    vTaskStartScheduler();
}

/* ---------- Power Management ---------- */

static void power_task(void *parameter)
{
    (void)parameter;

    while (1)
    {
        /*
         * Block until notification received (shutdown command) or timeout (10s).
         * Using ulTaskNotifyTake avoids polling and lets lower-priority tasks run.
         * res != 0 means a shutdown notification was sent from com_task.
         */
        uint32_t notification = ulTaskNotifyTake(pdTRUE, POWER_TASK_PERIOD);

        if (notification != 0)
        {
            Int_IP5305T_shutdown();
        }
        else
        {
            /* Timeout: send keep-alive pulse to prevent IP5305T auto-shutdown */
            Int_IP5305T_start();
        }
    }
}

/* ---------- Flight Control ---------- */

static void flight_task(void *parameter)
{
    (void)parameter;
    TickType_t last_wake_time = xTaskGetTickCount();
    uint8_t altitude_divider = 0;

    /* One-time init: MPU6050, motors, and VL53L1X */
    App_flight_init();

    while (1)
    {
        /*
         * Step 1: Read MPU6050, apply filters, compute Euler angles.
         * This sensor fusion step must complete before PID calculation.
         */
        App_flight_get_euler_angle();

        /*
         * Step 2: Compute cascaded PID (outer angle loop + inner rate loop)
         * for pitch, roll, and yaw based on current Euler angles.
         */
        App_flight_pid_process();

        /*
         * Step 3: Altitude hold PID (conditional, 1/4 rate = every 24ms).
         * VL53L1X max update rate is ~50Hz, so we decimate to match.
         */
        if (flight_state == FIX_HEIGHT)
        {
            altitude_divider++;
            if (altitude_divider >= 4)
            {
                App_flight_fix_height_pid_process();
                altitude_divider = 0;
            }
        }

        /* Step 4: Mix PID outputs into motor speeds and apply PWM */
        App_flight_control_motor();

        vTaskDelayUntil(&last_wake_time, FLIGHT_TASK_PERIOD);
    }
}

/* ---------- LED Indication ---------- */

static void led_task(void *parameter)
{
    (void)parameter;
    TickType_t last_wake_time = xTaskGetTickCount();
    uint8_t blink_counter = 0;

    while (1)
    {
        blink_counter++;

        /* Top LEDs: remote connection status */
        if (remote_state == REMOTE_CONNECTED)
        {
            Int_led_turn_on(&left_top_led);
            Int_led_turn_on(&right_top_led);
        }
        else
        {
            Int_led_turn_off(&left_top_led);
            Int_led_turn_off(&right_top_led);
        }

        /* Bottom LEDs: flight state indication */
        switch (flight_state)
        {
            case IDLE:
                /* Slow blink: 500ms on, 500ms off (5 cycles at 100ms) */
                if (blink_counter % 5 == 0)
                {
                    Int_led_toggle(&left_bottom_led);
                    Int_led_toggle(&right_bottom_led);
                }
                break;

            case NORMAL:
                /* Fast blink: 200ms on, 200ms off (2 cycles at 100ms) */
                if (blink_counter % 2 == 0)
                {
                    Int_led_toggle(&left_bottom_led);
                    Int_led_toggle(&right_bottom_led);
                }
                break;

            case FIX_HEIGHT:
                /* Solid on: altitude hold active */
                Int_led_turn_on(&left_bottom_led);
                Int_led_turn_on(&right_bottom_led);
                break;

            case FAIL:
                /* Off: failure/emergency state */
                Int_led_turn_off(&left_bottom_led);
                Int_led_turn_off(&right_bottom_led);
                break;

            default:
                break;
        }

        /* Reset counter to prevent overflow/wrap-around issues */
        if (blink_counter == 10)
        {
            blink_counter = 0;
        }

        vTaskDelayUntil(&last_wake_time, LED_TASK_PERIOD);
    }
}

/* ---------- Communication ---------- */

static void com_task(void *parameter)
{
    (void)parameter;
    TickType_t last_wake_time = xTaskGetTickCount();

    Int_bat_ADC_Init();

    while (1)
    {
        /* Step 1: Receive and validate remote data frame */
        uint8_t receive_status = App_receive_data();

        /*
         * Step 2: Update connection state based on receive success/failure.
         * Updates remote_state globally for other tasks to observe.
         */
        App_process_connect_state(receive_status);

        /*
         * Step 3: Dispatch shutdown command via task notification.
         * Using FreeRTOS task notification is cleaner than calling
         * Int_IP5305T_shutdown() directly from this task.
         */
        if (remote_data.shutdown == 1)
        {
            xTaskNotifyGive(power_task_handle);
        }

        /*
         * Step 4: Run flight state machine transitions.
         * Failure state blocks here (ulTaskNotifyTake) until motors fully stop.
         */
        App_process_flight_state();

        /* Step 5: Read battery voltage and format for return telemetry */
        float voltage = Int_bat_ADC_Read();
        sprintf((char *)back_buff, "%.2f", voltage);

        vTaskDelayUntil(&last_wake_time, COM_TASK_PERIOD);
    }
}
