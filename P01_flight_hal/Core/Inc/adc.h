/**
 * @file    adc.h
 * @brief   ADC1 外设初始化接口
 *          飞控板使用 ADC1 的通道 9 (PB1) 采集电池电压，
 *          通过分压电阻网络将电池电压降至 MCU 可测量的范围。
 *
 * @note    电池电压采样由 BAT_ADC_EN 引脚控制分压电路的通断，
 *          采样前需使能 BAT_ADC_EN 以降低待机功耗。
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
#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/** @brief ADC1 句柄，全局访问 */
extern ADC_HandleTypeDef hadc1;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 ADC1 外设
 *         配置 ADC1 为单通道连续转换模式，软件触发，
 *         通道 9 (PB1) 采样电池电压。
 * @note   CubeMX 生成的自动初始化函数，在 main() 中调用。
 */
void MX_ADC1_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

