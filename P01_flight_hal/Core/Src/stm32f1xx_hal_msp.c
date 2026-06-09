
/**
 * @file    stm32f1xx_hal_msp.c
 * @brief   HAL 库 MSP (MCU Support Package) 初始化
 *          实现 HAL 库的全局 MSP 初始化回调函数。
 *          主要功能：配置 SWD 调试接口为 SWD-only 模式（释放 JTAG 引脚）、
 *          使能 AFIO 和 PWR 时钟。
 *
 * @note    各个外设的 MSP 初始化（如 ADC、I2C、SPI、TIM、UART 的
 *          GPIO/时钟/DMA 配置）位于各自对应的 .c 文件中
 *          （如 adc.c 中的 HAL_ADC_MspInit），这是 HAL 库的分层设计。
 *
 * @attention
 *  Copyright (c) 2025 STMicroelectronics.
 *  All rights reserved.
 *
 * @date    2025
 * @author  STMicroelectronics / 四轴飞行器项目
 */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN Define */

/* USER CODE END Define */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN Macro */

/* USER CODE END Macro */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* External functions --------------------------------------------------------*/
/* USER CODE BEGIN ExternalFunctions */

/* USER CODE END ExternalFunctions */

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */
/**
 * @brief  全局 MSP 初始化
 *         使能 AFIO 和 PWR 时钟，配置 SWJ 接口为 SWD-only 模式。
 *         SWD-only 模式将 JTAG 引脚 (PA15, PB3, PB4) 释放为 GPIO，
 *         因为飞控板不使用 JTAG 调试接口，仅需 SWD (SWDIO/SWCLK)，
 *         这样可以复用 PB4 给 TIM3_CH1 使用。
 *
 * @retval None
 */
void HAL_MspInit(void)
{

  /* USER CODE BEGIN MspInit 0 */

  /* USER CODE END MspInit 0 */

  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_RCC_PWR_CLK_ENABLE();

  /* System interrupt init*/

  /** NOJTAG: JTAG-DP Disabled and SW-DP Enabled
  */
  __HAL_AFIO_REMAP_SWJ_NOJTAG();

  /* USER CODE BEGIN MspInit 1 */

  /* USER CODE END MspInit 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
