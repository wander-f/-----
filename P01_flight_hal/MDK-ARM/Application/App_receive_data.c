/**
 * @file    App_receive_data.c
 * @brief   Remote data reception and flight state machine implementation
 * @details Handles SI24R1 wireless reception, frame validation, connection
 *          state tracking, throttle-based unlock sequence, and flight state transitions.
 *          
 * Unlock sequence (safety interlock):
 *   FREE -> THR>900 for 1s+ -> LEAVE_MAX -> THR<100 for 1s -> MIN -> UNLOCK
 * This prevents accidental arming by requiring a deliberate full-throttle then idle sequence.
 */

#include "App_receive_data.h"

/* ======================== Local State ======================== */

/** Receive data buffer (17 bytes) */
uint8_t rx_buff[TX_PLOAD_WIDTH] = {0};

extern Remote_Data remote_data;
extern Remote_State remote_state;
extern Flight_State flight_state;
extern uint16_t fix_height;
extern uint8_t back_buff[TX_PLOAD_WIDTH];

/* Throttle unlock state machine */
Thr_state thr_state = FREE;
uint32_t max_enter_time = 0;
uint32_t min_enter_time = 0;
uint8_t retry_count = 0;

/* ======================== Implementation ======================== */

uint8_t App_receive_data(void)
{
    memset(rx_buff, 0, TX_PLOAD_WIDTH);

    /* Step 1: Try to receive data via SI24R1 */
    uint8_t receive_result = Int_SI24R1_RxPacket(rx_buff);

    if (receive_result == 0)
    {
        /* Data received: switch to TX mode for acknowledgment/telemetry return */
        Int_SI24R1_TX_Mode();

        /*
         * Send telemetry data back to remote.
         * Retry up to 5 times if transmission fails;
         * failure after all retries indicates lost link.
         */
        uint16_t retry_count_down = 5;
        while (Int_SI24R1_TxPacket(back_buff) == 1 && retry_count_down > 0)
        {
            retry_count_down--;
        }

        if (retry_count_down == 0)
        {
            /* All retries exhausted - link is down */
            remote_state = REMOTE_DISCONNECTED;
            Int_SI24R1_RX_Mode();
            return 1;
        }

        /* Switch back to receive mode for next cycle */
        Int_SI24R1_RX_Mode();
    }

    /* Step 2: Check if we have valid data in buffer */
    if (strlen((char *)rx_buff) == 0)
    {
        return 1;
    }

    /* Step 3: Validate frame header "sgg" */
    if (rx_buff[0] != FRAME_HEAD_CHECK_1 
     || rx_buff[1] != FRAME_HEAD_CHECK_2 
     || rx_buff[2] != FRAME_HEAD_CHECK_3)
    {
        return 1;
    }

    /* Step 4: Validate 32-bit cumulative checksum */
    uint32_t calculated_sum = 0;
    for (uint8_t i = 0; i < 13; i++)
    {
        calculated_sum += rx_buff[i];
    }

    /* Checksum is stored big-endian at bytes 13-16 */
    uint32_t received_sum = ((uint32_t)rx_buff[13] << 24) 
                          | ((uint32_t)rx_buff[14] << 16) 
                          | ((uint32_t)rx_buff[15] << 8) 
                          | rx_buff[16];

    if (calculated_sum != received_sum)
    {
        return 1;
    }

    /*
     * Step 5: Parse validated data into remote_data structure.
     * 4 channel values are 16-bit big-endian.
     */
    remote_data.thr        = (rx_buff[3] << 8) | rx_buff[4];
    remote_data.yaw        = (rx_buff[5] << 8) | rx_buff[6];
    remote_data.pit        = (rx_buff[7] << 8) | rx_buff[8];
    remote_data.rol        = (rx_buff[9] << 8) | rx_buff[10];
    remote_data.shutdown   = rx_buff[11];
    remote_data.fix_height = rx_buff[12];

    return 0;
}

void App_process_connect_state(uint8_t receive_result)
{
    if (receive_result == 0)
    {
        /* Single successful reception restores connection */
        remote_state = REMOTE_CONNECTED;
        retry_count = 0;
    }
    else
    {
        /* Count consecutive failures to debounce */
        retry_count++;
        if (retry_count >= MAX_RETRY_TIMES)
        {
            remote_state = REMOTE_DISCONNECTED;
            retry_count = 0;
        }
    }
}

/*
 * Throttle unlock state machine.
 * 
 * Safety requirement: pilot must perform a deliberate sequence to arm motors:
 *   1. Push throttle to max (>900) and hold for 1+ second
 *   2. Pull throttle to idle (<100) and hold for 1+ second
 * 
 * This prevents accidental arming from radio glitches or inadvertent stick movement.
 */
static uint8_t process_throttle_unlock(void)
{
    switch (thr_state)
    {
        case FREE:
            if (remote_data.thr >= 900)
            {
                thr_state = MAX;
                max_enter_time = xTaskGetTickCount();
            }
            break;

        case MAX:
            if (remote_data.thr < 900)
            {
                /* Check if throttle was held at max for at least 1 second */
                if (xTaskGetTickCount() - max_enter_time >= 1000)
                {
                    thr_state = LEAVE_MAX;
                }
                else
                {
                    /* 
                     * Throttle released too early: reset sequence.
                     * This prevents brute-forcing the unlock sequence quickly.
                     */
                    thr_state = FREE;
                }
            }
            break;

        case LEAVE_MAX:
            if (remote_data.thr <= 100)
            {
                thr_state = MIN;
                min_enter_time = xTaskGetTickCount();
            }
            break;

        case MIN:
            if (xTaskGetTickCount() - min_enter_time <= 1000)
            {
                /* Still counting down: check if throttle moved out of idle */
                if (remote_data.thr > 100)
                {
                    thr_state = FREE;
                }
            }
            else
            {
                /* Throttle held at idle for 1+ second: unlock confirmed */
                thr_state = UNLOCK;
            }
            break;

        case UNLOCK:
            /* Already unlocked, stay in this state */
            break;

        default:
            break;
    }

    return (thr_state == UNLOCK) ? 0 : 1;
}

void App_process_flight_state(void)
{
    switch (flight_state)
    {
        case IDLE:
            /* Attempt throttle unlock sequence */
            if (process_throttle_unlock() == 0)
            {
                flight_state = NORMAL;
                thr_state = FREE;  /* Reset for next lock cycle */
            }
            break;

        case NORMAL:
            /* Check for altitude hold toggle */
            if (remote_data.fix_height == 1)
            {
                flight_state = FIX_HEIGHT;
                remote_data.fix_height = 0;
                /* Capture current height as target for hold controller */
                fix_height = Int_VL53L1X_GetDistance();
            }

            /* Check for signal loss */
            if (remote_state == REMOTE_DISCONNECTED)
            {
                flight_state = FAIL;
            }
            break;

        case FIX_HEIGHT:
            /* Toggle back to normal mode */
            if (remote_data.fix_height == 1)
            {
                flight_state = NORMAL;
                remote_data.fix_height = 0;
            }

            /* Check for signal loss */
            if (remote_state == REMOTE_DISCONNECTED)
            {
                flight_state = FAIL;
            }
            break;

        case FAIL:
            /*
             * Block here until flight task completes emergency motor ramp-down.
             * flight_task notifies us via task notification when all motors = 0.
             * portMAX_DELAY means wait indefinitely.
             */
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

            flight_state = IDLE;
            break;

        default:
            break;
    }
}
