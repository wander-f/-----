/**
 * @file    stm32f1xx_it.h
 * @brief   STM32F1 中断服务例程头文件
 *          声明 Cortex-M3 内核异常处理器和飞控板使用的外设中断处理器。
 *          SysTick 中断用于驱动 FreeRTOS 系统节拍和 HAL 库延时。
 *
 * @note    中断处理器的实际实现在 stm32f1xx_it.c 中。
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
#ifndef __STM32F1xx_IT_H
#define __STM32F1xx_IT_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/

/** @brief 不可屏蔽中断处理器 */
void NMI_Handler(void);
/** @brief 硬件错误中断处理器 */
void HardFault_Handler(void);
/** @brief 内存管理错误中断处理器 */
void MemManage_Handler(void);
/** @brief 总线错误中断处理器 */
void BusFault_Handler(void);
/** @brief 用法错误中断处理器 */
void UsageFault_Handler(void);
/** @brief 调试监视器中断处理器 */
void DebugMon_Handler(void);
/**
 * @brief  系统节拍定时器中断处理器
 *         驱动 FreeRTOS 系统节拍和 HAL 库增量计时。
 */
void SysTick_Handler(void);
/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

#ifdef __cplusplus
}
#endif

#endif /* __STM32F1xx_IT_H */
