/**
 * @file    gpio.c
 * @brief   GPIO 引脚初始化
 *          配置飞控板各类输出/输入引脚的初始状态：
 *          - 输出引脚：SPI1 片选、LED 指示灯、电源保持、无线模块使能、ADC 使能
 *          - 所有输出引脚初始化为高电平（保持非活跃状态）
 *
 * @note    各引脚的具体功能定义见 main.h 中的宏。
 *          初始电平设置策略：LED 默认熄灭（高电平），
 *          无线模块 CE 默认失能（低电平），等待后续软件控制。
 *
 * @attention
 *  Copyright (c) 2025 STMicroelectronics.
 *  All rights reserved.
 *
 * @date    2025
 * @author  STMicroelectronics / 四轴飞行器项目
 */

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/**
 * @brief  配置飞控板所有 GPIO 引脚
 *         使能 GPIOA/B/C/D 时钟，配置以下功能：
 *         1. 输出引脚：SPI1_NSS、SI_EN、LED1~4、POWER_KEY、BAT_ADC_EN
 *            - SPI1_NSS、LED2、LED1 初始高电平（片选取消、LED 熄灭）
 *            - POWER_KEY、VX_XSHUT、LED4、LED3、BAT_ADC_EN 初始高电平
 *            - SI_EN 初始低电平（无线模块未使能）
 *         2. 各引脚驱动能力设为低速模式（GPIO_SPEED_FREQ_LOW）
 *
 * @note    此处不配置输入引脚（如按键、传感器中断），
 *          输入引脚仅在特定外设的 MSP 初始化中配置。
 *
 * @retval None
 */
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, SPI1_NSS_Pin|LED2_Pin|LED1_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, POWER_KEY_Pin|VX_XSHUT_Pin|LED4_Pin|LED3_Pin
                          |BAT_ADC_EN_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(SI_EN_GPIO_Port, SI_EN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : PAPin PAPin PAPin PAPin */
  GPIO_InitStruct.Pin = SPI1_NSS_Pin|SI_EN_Pin|LED2_Pin|LED1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PBPin PBPin PBPin PBPin
                           PBPin */
  GPIO_InitStruct.Pin = POWER_KEY_Pin|VX_XSHUT_Pin|LED4_Pin|LED3_Pin
                          |BAT_ADC_EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
