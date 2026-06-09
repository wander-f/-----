/**
 * @file    adc.c
 * @brief   ADC1 外设初始化
 *          飞控板使用 ADC1 通道 9 (PB1) 采集电池电压。
 *          ADC 配置为连续转换模式，软件触发启动转换。
 *
 * @note    电池电压通过分压电阻网络输入 PB1，
 *          实际电压值 = ADC 读数 * 分压比 * VREF / 4096。
 *          采样前需使能 BAT_ADC_EN (PB5) 以接通分压电路，
 *          以降低不采样时的功耗。
 *
 * @attention
 *  Copyright (c) 2025 STMicroelectronics.
 *  All rights reserved.
 *
 * @date    2025
 * @author  STMicroelectronics / 四轴飞行器项目
 */
/* Includes ------------------------------------------------------------------*/
#include "adc.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

ADC_HandleTypeDef hadc1;

/**
 * @brief  初始化 ADC1 外设（电池电压采样）
 *         配置为单通道、连续转换、软件触发模式。
 *         通道 9 (PB1) 采样时间设为 13.5 个周期。
 *         数据右对齐，12 位分辨率。
 *
 * @note    NbrOfConversion=1 表示单通道扫描，而非启用扫描模式。
 *          连续转换模式使能后，ADC 将反复采集并更新数据寄存器。
 *
 * @retval None
 */
void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_13CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
 * @brief  ADC1 MSP 层初始化
 *         使能 ADC1 和 GPIOB 时钟，配置 PB1 为模拟输入模式。
 *         MSP (MCU Support Package) 是 HAL 库的分层设计模式，
 *         将与 MCU 相关的底层配置从外设初始化中解耦。
 *
 * @param  adcHandle  ADC 句柄指针
 * @retval None
 */
void HAL_ADC_MspInit(ADC_HandleTypeDef* adcHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(adcHandle->Instance==ADC1)
  {
  /* USER CODE BEGIN ADC1_MspInit 0 */

  /* USER CODE END ADC1_MspInit 0 */
    /* ADC1 clock enable */
    __HAL_RCC_ADC1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**ADC1 GPIO Configuration
    PB1     ------> ADC1_IN9
    */
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN ADC1_MspInit 1 */

  /* USER CODE END ADC1_MspInit 1 */
  }
}

/**
 * @brief  ADC1 MSP 层反初始化
 *         关闭 ADC1 时钟并释放 GPIOB 引脚配置。
 *         与 HAL_ADC_MspInit 逆向操作，用于低功耗模式或模块卸载。
 *
 * @param  adcHandle  ADC 句柄指针
 * @retval None
 */
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* adcHandle)
{

  if(adcHandle->Instance==ADC1)
  {
  /* USER CODE BEGIN ADC1_MspDeInit 0 */

  /* USER CODE END ADC1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_ADC1_CLK_DISABLE();

    /**ADC1 GPIO Configuration
    PB1     ------> ADC1_IN9
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_1);

  /* USER CODE BEGIN ADC1_MspDeInit 1 */

  /* USER CODE END ADC1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
