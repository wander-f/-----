
/**
 * @file    stm32f1xx_hal_msp.c
 * @brief   遥控器 HAL 库 MSP 初始化
 *          配置 SWD 调试接口为 SWD-only 模式以释放 JTAG 引脚，
 *          使能 AFIO 和 PWR 时钟。
 *
 * @note    遥控器的 SWD-only 配置与飞控板一致，
 *          释放的 JTAG 引脚 (PB3/PB4) 被 SPI1 重映射使用。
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
 *         使能 AFIO 和 PWR 时钟，将 JTAG 接口切换为 SWD-only 模式。
 *         SWD-only 释放 PB3/PB4 给 SPI1 重映射使用。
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
