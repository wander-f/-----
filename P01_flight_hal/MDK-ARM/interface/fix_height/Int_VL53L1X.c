/**
 * @file    Int_VL53L1X.c
 * @brief   VL53L1X laser ranging sensor implementation
 * @details Wraps ST VL53L1X API with I2C2 at address 0x52.
 *          Long-range mode with 20ms timing budget for ~50Hz update rate.
 */

#include "Int_VL53L1X.h"
#include "Com_debug.h"

static const uint16_t VL53L1X_DEV_ADDR = 0x52;

void Int_VL53L1X_Init(void)
{
    /*
     * Step 1: Hardware reset via XSHUT pin.
     * Toggle low then high to ensure clean power-on state.
     */
    HAL_GPIO_WritePin(VX_XSHUT_GPIO_Port, VX_XSHUT_Pin, GPIO_PIN_RESET);
    vTaskDelay(2);
    HAL_GPIO_WritePin(VX_XSHUT_GPIO_Port, VX_XSHUT_Pin, GPIO_PIN_SET);
    vTaskDelay(2);

    /* Step 2: Verify chip identity */
    uint8_t byte_data = 0;
    uint8_t sensor_state = 0;

    VL53L1_RdByte(VL53L1X_DEV_ADDR, 0x010F, &byte_data);
    debug_printf("VL53L1X Model_ID: 0x%X\n", byte_data);
    VL53L1_RdByte(VL53L1X_DEV_ADDR, 0x0110, &byte_data);
    debug_printf("VL53L1X Module_Type: 0x%X\n", byte_data);

    /* Step 3: Wait for boot completion */
    while (sensor_state == 0)
    {
        VL53L1X_BootState(VL53L1X_DEV_ADDR, &sensor_state);
        vTaskDelay(2);
    }
    debug_printf("VL53L1X booted\n");

    /* Step 4: Initialize with default settings */
    VL53L1X_SensorInit(VL53L1X_DEV_ADDR);

    /*
     * Step 5: Configure for application needs.
     * Long distance mode for altitude hold (up to 4m).
     * 20ms timing budget matches ~50Hz desired update rate.
     * Inter-measurement period = timing budget (no gap between measurements).
     */
    VL53L1X_SetDistanceMode(VL53L1X_DEV_ADDR, 2);           /* 1=short, 2=long */
    VL53L1X_SetTimingBudgetInMs(VL53L1X_DEV_ADDR, 20);      /* 20ms budget */
    VL53L1X_SetInterMeasurementInMs(VL53L1X_DEV_ADDR, 20);  /* IM must be >= TB */

    debug_printf("VL53L1X initialized, starting ranging\n");
    VL53L1X_StartRanging(VL53L1X_DEV_ADDR);
}

uint16_t Int_VL53L1X_GetDistance(void)
{
    uint16_t distance = 0;
    VL53L1X_GetDistance(VL53L1X_DEV_ADDR, &distance);
    return distance;
}
