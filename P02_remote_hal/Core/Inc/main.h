/**
 * @file    main.h
 * @brief   遥控器主程序头文件
 *          定义遥控器硬件引脚映射、全局句柄声明和通用接口原型。
 *          本文件由 STM32CubeMX 生成并与 main.c 配套使用。
 *
 * @note    遥控器基于 STM32F103 系列 MCU，集成 SI24R1 无线模块、
 *          FreeRTOS 实时操作系统、摇杆/按键输入、ADC 采样及 SPI 通信。
 *          按键包括：LEFT_X, RIGHT_X, UP, RIGHT, LEFT, DOWN。
 *          摇杆通过 ADC 通道 1/2/3/6 采集。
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
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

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

/**
 * @brief  全局错误处理函数
 *         HAL 库初始化失败时调用，禁用中断后进入死循环。
 */
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/**
 * @name 引脚定义: 左摇杆 X 轴按键
 * @brief PB2 输入，内部上拉，按下为低电平
 */
#define KEY_LEFT_X_Pin GPIO_PIN_2
#define KEY_LEFT_X_GPIO_Port GPIOB

/**
 * @name 引脚定义: 右摇杆 X 轴按键
 * @brief PB10 输入，内部上拉，按下为低电平
 */
#define KEY_RIGHT_X_Pin GPIO_PIN_10
#define KEY_RIGHT_X_GPIO_Port GPIOB

/**
 * @name 引脚定义: 上方向按键
 * @brief PB11 输入，内部上拉，按下为低电平
 */
#define KEY_UP_Pin GPIO_PIN_11
#define KEY_UP_GPIO_Port GPIOB

/**
 * @name 引脚定义: 右方向按键
 * @brief PB12 输入，内部上拉，按下为低电平
 */
#define KEY_RIGHT_Pin GPIO_PIN_12
#define KEY_RIGHT_GPIO_Port GPIOB

/**
 * @name 引脚定义: 左方向按键
 * @brief PB13 输入，内部上拉，按下为低电平
 */
#define KEY_LEFT_Pin GPIO_PIN_13
#define KEY_LEFT_GPIO_Port GPIOB

/**
 * @name 引脚定义: 下方向按键
 * @brief PB14 输入，内部上拉，按下为低电平
 */
#define KEY_DOWN_Pin GPIO_PIN_14
#define KEY_DOWN_GPIO_Port GPIOB

/**
 * @name 引脚定义: 电源保持按键
 * @brief PB15 输出，高电平使能电源保持
 */
#define POWER_KEY_Pin GPIO_PIN_15
#define POWER_KEY_GPIO_Port GPIOB

/**
 * @name 引脚定义: SPI1 片选
 * @brief PA15 作为 SPI1 的 NSS (片选) 输出引脚，软件控制
 */
#define SPI1_NSS_Pin GPIO_PIN_15
#define SPI1_NSS_GPIO_Port GPIOA

/**
 * @name 引脚定义: SI24R1 无线模块使能
 * @brief PB7 控制 SI24R1 的 CE 引脚，高电平使能收发
 */
#define SI_EN_Pin GPIO_PIN_7
#define SI_EN_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
