/**
 * @file    adc.h
 * @brief   遥控器 ADC1 外设初始化接口
 *          遥控器使用 ADC1 的 4 个通道采集摇杆位置：
 *          - CH1 (PA1): 左摇杆 X
 *          - CH2 (PA2): 左摇杆 Y
 *          - CH3 (PA3): 右摇杆 X
 *          - CH6 (PA6): 右摇杆 Y
 *
 * @note    ADC 采用 DMA 循环模式将转换结果自动搬运到内存缓冲区，
 *          无需 CPU 轮询各通道。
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

/** @brief ADC1 句柄 */
extern ADC_HandleTypeDef hadc1;

/** @brief ADC1 DMA 句柄 */
extern DMA_HandleTypeDef hdma_adc1;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 ADC1 外设（摇杆采样）
 *         配置为扫描模式、4 通道、连续转换、软件触发。
 *         通道顺序：CH1 → CH6 → CH2 → CH3。
 */
void MX_ADC1_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

