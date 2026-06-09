/**
 * @file    App_process_data.c
 * @brief   Remote controller data processing implementation
 * @details Handles ADC-to-value conversion, zero-offset calibration,
 *          key-trim adjustment, and data output for transmission.
 */

#include "App_process_data.h"

/* ======================== Global Data ======================== */

Joystick_Struct joystick = {0};
Remote_Data remote_data = {0};

/* ======================== Trim Offsets ======================== */

int16_t key_pit_offset = 0;    /**< Key-based pitch trim (+ = forward) */
int16_t key_roll_offset = 0;   /**< Key-based roll trim (+ = right) */

/* ======================== Calibration Offsets ======================== */

int16_t thr_offset = 0;    /**< Throttle zero offset */
int16_t yaw_offset = 0;    /**< Yaw center offset */
int16_t pit_offset = 0;    /**< Pitch center offset */
int16_t rol_offset = 0;    /**< Roll center offset */

/* ======================== Internal Constants ======================== */

#define ADC_MAX_VALUE       4095
#define MID_VALUE           500
#define MAX_VALUE           1000
#define CALIB_SAMPLES       10
#define TRIM_STEP           10
#define CALIB_INTERVAL_MS   10

/**
 * @brief  Convert ADC raw value (0~4095) to user space (0~1000) with polarity inversion
 * @details Formula: result = 1000 - (raw * 1000 / 4095)
 *          Inversion is needed because joystick potentiometer is wired reverse:
 *          pushing stick forward increases ADC value, but we want higher = forward.
 * @param raw ADC raw value
 * @return User-space value (0~1000)
 */
static int16_t convert_adc_to_percentage(uint16_t raw)
{
    return (int16_t)(MAX_VALUE - (raw * MAX_VALUE / ADC_MAX_VALUE));
}

/**
 * @brief  Apply calibration offset and key trim, then clamp to [0, 1000]
 * @param value  Processed channel value
 * @param offset Zero-offset calibration value
 * @param trim   Key-based trim adjustment
 * @return Clamped final value
 */
static int16_t apply_corrections(int16_t value, int16_t offset, int16_t trim)
{
    int16_t corrected = value - offset + trim;
    return Com_limit(corrected, 0, MAX_VALUE);
}

/* ======================== Public Interface ======================== */

void App_process_key_data(void)
{
    Key_type key = Int_key_get();

    switch (key)
    {
        case KEY_UP:
            key_pit_offset += TRIM_STEP;
            break;

        case KEY_DOWN:
            key_pit_offset -= TRIM_STEP;
            break;

        case KEY_LEFT:
            key_roll_offset -= TRIM_STEP;
            break;

        case KEY_RIGHT:
            key_roll_offset += TRIM_STEP;
            break;

        case KEY_LEFT_X:
            /* Mark shutdown for next transmission cycle */
            remote_data.shutdown = 1;
            break;

        case KEY_RIGHT_X:
            /* Toggle altitude hold on next transmission */
            remote_data.fix_height = 1;
            break;

        case KEY_RIGHT_X_LONG:
            /*
             * Long press (>1s) triggers calibration.
             * Blocking ~100ms, but priority 2 doesn't affect comms (pri=3) or power (pri=4).
             */
            App_calibrate_joystick();
            break;

        default:
            break;
    }
}

void App_process_joystick_data(void)
{
    /*
     * Critical section prevents the same-priority key task from reading
     * partially updated joystick data during ADC conversion.
     */
    taskENTER_CRITICAL();

    /* Step 1: Read 4-channel ADC raw values from DMA buffer */
    Int_joystick_get(&joystick);

    /*
     * Step 2: Convert and invert polarity.
     * Potentiometers are reverse-wired: stick forward = ADC high.
     * We invert so forward = higher value in user space.
     */
    joystick.thr = convert_adc_to_percentage((uint16_t)joystick.thr);
    joystick.yaw = convert_adc_to_percentage((uint16_t)joystick.yaw);
    joystick.pit = convert_adc_to_percentage((uint16_t)joystick.pit);
    joystick.rol = convert_adc_to_percentage((uint16_t)joystick.rol);

    /* Step 3: Apply calibration offsets and key trims, then clamp */
    joystick.thr = apply_corrections(joystick.thr, thr_offset, 0);
    joystick.yaw = apply_corrections(joystick.yaw, yaw_offset, 0);
    joystick.pit = apply_corrections(joystick.pit, pit_offset, key_pit_offset);
    joystick.rol = apply_corrections(joystick.rol, rol_offset, key_roll_offset);

    taskEXIT_CRITICAL();

    /* Step 4: Write to remote data structure for transmit and display modules */
    remote_data.thr = joystick.thr;
    remote_data.yaw = joystick.yaw;
    remote_data.pit = joystick.pit;
    remote_data.rol = joystick.rol;
}

void App_calibrate_joystick(void)
{
    /*
     * Clear key trims first: we want to measure the joystick's natural center,
     * not a user-adjusted one.
     */
    key_pit_offset = 0;
    key_roll_offset = 0;

    int16_t thr_sum = 0, yaw_sum = 0, pit_sum = 0, rol_sum = 0;

    for (uint8_t i = 0; i < CALIB_SAMPLES; i++)
    {
        /* Process fresh data into joystick struct */
        App_process_joystick_data();

        /*
         * Calculate offset from expected position.
         * THR: expected 0 (idle position at bottom)
         * YAW/PIT/ROL: expected 500 (center)
         */
        thr_sum += joystick.thr - 0;
        yaw_sum += joystick.yaw - MID_VALUE;
        pit_sum += joystick.pit - MID_VALUE;
        rol_sum += joystick.rol - MID_VALUE;

        vTaskDelay(CALIB_INTERVAL_MS);
    }

    /*
     * Accumulate average offset.
     * Using += (not =) allows iterative calibration to converge.
     */
    thr_offset += thr_sum / CALIB_SAMPLES;
    yaw_offset += yaw_sum / CALIB_SAMPLES;
    pit_offset += pit_sum / CALIB_SAMPLES;
    rol_offset += rol_sum / CALIB_SAMPLES;
}
