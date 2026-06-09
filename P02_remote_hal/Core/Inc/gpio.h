/**
 * @file    gpio.h
 * @brief   遥控器 GPIO 外设初始化接口
 *          声明 MX_GPIO_Init 函数，用于配置遥控器所有 GPIO 引脚：
 *          - 6 个方向/摇杆按键输入（内部上拉）
 *          - 电源控制输出
 *          - SPI1 片选输出
 *          - SI24R1 无线模块使能输出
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
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化遥控器所有 GPIO 引脚
 *         配置按键输入（内部上拉）、电源控制输出、
 *         SPI1 片选输出、SI24R1 使能输出引脚的初始状态。
 */
void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

