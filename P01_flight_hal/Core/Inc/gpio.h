/**
 * @file    gpio.h
 * @brief   GPIO 外设初始化接口
 *          声明 MX_GPIO_Init 函数，用于配置飞控板所有 GPIO 引脚
 *          （包括 SPI 片选、状态指示灯、电源控制、无线模块使能等）。
 *
 * @note    引脚的具体功能映射在 main.h 中以宏定义方式给出，
 *          本文件仅负责函数原型的声明。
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
 * @brief  初始化所有 GPIO 引脚
 *         配置 SPI1_NSS、LED1~LED4、POWER_KEY、SI_EN、BAT_ADC_EN
 *         等引脚的模式、上下拉及初始输出电平。
 * @note   CubeMX 生成的自动初始化函数，在 main() 的 MX_xxx_Init 阶段调用。
 */
void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

