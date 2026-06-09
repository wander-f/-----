/**
 * @file    dma.h
 * @brief   DMA 外设初始化接口
 *          遥控器使用 DMA1 通道 1 将 ADC1 的转换结果以循环方式
 *          自动搬运至内存缓冲区，无需 CPU 干预每个采样的读取。
 *
 * @note    DMA 循环模式确保 ADC 数据持续更新，适合摇杆/遥感的
 *          连续采样场景。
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
#ifndef __DMA_H__
#define __DMA_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* DMA memory to memory transfer handles -------------------------------------*/

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 DMA 控制器
 *         使能 DMA1 时钟，配置 DMA1 通道 1 中断优先级并启用。
 *         实际 DMA 与外设的链接在对应外设的 MSP 初始化中完成。
 */
void MX_DMA_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __DMA_H__ */

