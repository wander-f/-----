/**
 * @file    Int_VL53L1X.h
 * @brief   VL53L1X laser ranging sensor interface
 * @details Wraps ST VL53L1X API with simplified init and read functions.
 *          I2C2 bus, device address 0x52. Long-range mode, 20ms timing budget.
 */

#ifndef __INT_VL53L1X__
#define __INT_VL53L1X__

#include "vl53l1_platform.h"
#include "VL53L1X_api.h"
#include "VL53L1X_calibration.h"
#include "FreeRTOS.h"
#include "task.h"

/**
 * @brief  Initialize VL53L1X sensor
 * @details Sequence: hardware reset -> detect chip ID -> SensorInit -> 
 *          long-range mode -> 20ms timing budget -> start ranging
 */
void Int_VL53L1X_Init(void);

/**
 * @brief  Read VL53L1X distance measurement
 * @return Distance in millimeters
 */
uint16_t Int_VL53L1X_GetDistance(void);

#endif /* __INT_VL53L1X__ */
