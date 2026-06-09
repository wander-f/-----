
/**
 * @file    dma.c
 * @brief   DMA 控制器初始化
 *          遥控器使用 DMA1 通道 1 为 ADC1 提供数据搬运服务。
 *          DMA 配置为外设到内存、循环模式、半字对齐。
 *
 * @note    DMA 循环模式确保 ADC 的 4 个通道值在内存数组中
 *          不断刷新。即使 CPU 读取不及时，也不会丢失最新数据。
 *
 * @attention
 *  Copyright (c) 2025 STMicroelectronics.
 *  All rights reserved.
 *
 * @date    2025
 * @author  STMicroelectronics / 四轴飞行器项目
 */

/* Includes ------------------------------------------------------------------*/
#include "dma.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure DMA                                                              */
/*----------------------------------------------------------------------------*/

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/**
 * @brief  初始化 DMA 控制器
 *         使能 DMA1 时钟，配置 DMA1 通道 1 的中断优先级为 0
 *         (最高，与 FreeRTOS 系统节拍同级) 并启用该中断。
 *
 * @note    DMA 通道的具体配置（传输方向、模式、数据宽度等）
 *          在 HAL_ADC_MspInit 中通过 HAL_DMA_Init 完成，
 *          因为 DMA 参数与外设绑定，放在外设的 MSP 中更合理。
 *
 * @retval None
 */
void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */

