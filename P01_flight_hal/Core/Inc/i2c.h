/**
 * @file    i2c.h
 * @brief   I2C 外设初始化接口
 *          飞控板使用两路 I2C：
 *          - I2C1 (PB6-SCL, PB7-SDA)：连接 MPU6050 六轴惯性测量单元
 *          - I2C2 (PB10-SCL, PB11-SDA)：连接 MS5611 气压高度计
 *
 * @note    两路 I2C 均配置为 400kHz 快速模式，7 位地址。
 *
 * @attention
 *  Copyright (c) 2025 STMicroelectronics.
 *  All rights reserved.
 *
 * @date    2025
 * @author  STMicroelectronics / 四轴飞行器项目
 */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __I2C_H__
#define __I2C_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/** @brief I2C1 句柄（MPU6050 传感器总线） */
extern I2C_HandleTypeDef hi2c1;

/** @brief I2C2 句柄（MS5611 气压计总线） */
extern I2C_HandleTypeDef hi2c2;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 I2C1 外设 (PB6-SCL, PB7-SDA)
 *         配置为 400kHz 快速模式，7 位地址，用于 MPU6050 通信。
 */
void MX_I2C1_Init(void);

/**
 * @brief  初始化 I2C2 外设 (PB10-SCL, PB11-SDA)
 *         配置为 400kHz 快速模式，7 位地址，用于 MS5611 通信。
 */
void MX_I2C2_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __I2C_H__ */

