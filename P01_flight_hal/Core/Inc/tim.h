/**
 * @file    tim.h
 * @brief   定时器外设初始化接口
 *          飞控板使用 4 路定时器产生 PWM 信号驱动无刷电调：
 *          - TIM1_CH3 (PA10)：电机 1
 *          - TIM2_CH2 (PA1)： 电机 2
 *          - TIM3_CH1 (PB4)： 电机 3
 *          - TIM4_CH4 (PB9)： 电机 4
 *
 * @note    所有定时器均配置为向上计数、PWM 模式 1，
 *          预分频和自动重载值一致以实现统一的 PWM 周期。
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
#ifndef __TIM_H__
#define __TIM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/** @brief TIM1 句柄 — 电机 1 PWM (CH3, PA10) */
extern TIM_HandleTypeDef htim1;

/** @brief TIM2 句柄 — 电机 2 PWM (CH2, PA1) */
extern TIM_HandleTypeDef htim2;

/** @brief TIM3 句柄 — 电机 3 PWM (CH1, PB4) */
extern TIM_HandleTypeDef htim3;

/** @brief TIM4 句柄 — 电机 4 PWM (CH4, PB9) */
extern TIM_HandleTypeDef htim4;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 TIM1（电机 1 PWM）
 *         配置 CH3 (PA10) 为 PWM 模式 1，预分频 3，周期 999。
 */
void MX_TIM1_Init(void);

/**
 * @brief  初始化 TIM2（电机 2 PWM）
 *         配置 CH2 (PA1) 为 PWM 模式 1，预分频 3，周期 999。
 */
void MX_TIM2_Init(void);

/**
 * @brief  初始化 TIM3（电机 3 PWM）
 *         配置 CH1 (PB4) 为 PWM 模式 1，预分频 3，周期 999。
 */
void MX_TIM3_Init(void);

/**
 * @brief  初始化 TIM4（电机 4 PWM）
 *         配置 CH4 (PB9) 为 PWM 模式 1，预分频 3，周期 999。
 */
void MX_TIM4_Init(void);

/**
 * @brief  TIM GPIO 后初始化回调
 *         由 CubeMX 在 TIM 外设初始化完成后调用，配置各通道的 GPIO。
 * @param  htim  TIM 句柄指针
 */
void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __TIM_H__ */

