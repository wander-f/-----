/**
 * @file    main.h
 * @brief   飞控板主程序头文件
 *          定义飞控板硬件引脚映射、全局句柄声明和通用接口原型。
 *          本文件由 STM32CubeMX 生成并与 main.c 配套使用，用户代码
 *          应填入 USER CODE 区域以保持与 CubeMX 重新生成的兼容性。
 *
 * @note    飞控板基于 STM32F103 系列 MCU，集成 SI24R1 无线模块、
 *          FreeRTOS 实时操作系统、多路 PWM 输出及 I2C/SPI/UART 外设。
 *          引脚定义遵循 CubeMX 的命名规则，以 _Pin / _GPIO_Port 后缀
 *          区分引脚号和端口。
 *
 * @attention
 *  Copyright (c) 2025 STMicroelectronics.
 *  All rights reserved.
 *
 *  This software is licensed under terms that can be found in the LICENSE file
 *  in the root directory of this software component.
 *  If no LICENSE file comes with this software, it is provided AS-IS.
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
 *         HAL 库初始化或外设配置失败时调用此函数。
 *         实现上会禁用全局中断并进入死循环，
 *         以便调试器能够捕获错误现场。
 */
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/**
 * @name 引脚定义: SPI1 片选
 * @brief PA4 作为 SPI1 的 NSS (片选) 输出引脚，软件控制
 */
#define SPI1_NSS_Pin GPIO_PIN_4
#define SPI1_NSS_GPIO_Port GPIOA

/**
 * @name 引脚定义: 电源按键
 * @brief PB2 控制整机电源保持，高电平使能电源
 */
#define POWER_KEY_Pin GPIO_PIN_2
#define POWER_KEY_GPIO_Port GPIOB

/**
 * @name 引脚定义: 光流模块 XSHUT
 * @brief PB12 控制光流传感器 VL53L0X 的关断引脚，
 *        低电平使模块进入硬件复位
 */
#define VX_XSHUT_Pin GPIO_PIN_12
#define VX_XSHUT_GPIO_Port GPIOB

/**
 * @name 引脚定义: LED4 指示灯
 * @brief PB14 控制板载 LED4，低电平点亮
 */
#define LED4_Pin GPIO_PIN_14
#define LED4_GPIO_Port GPIOB

/**
 * @name 引脚定义: LED3 指示灯
 * @brief PB15 控制板载 LED3，低电平点亮
 */
#define LED3_Pin GPIO_PIN_15
#define LED3_GPIO_Port GPIOB

/**
 * @name 引脚定义: SI24R1 使能
 * @brief PA8 控制 SI24R1 无线模块的 CE 引脚，
 *        高电平使能无线收发
 */
#define SI_EN_Pin GPIO_PIN_8
#define SI_EN_GPIO_Port GPIOA

/**
 * @name 引脚定义: LED2 指示灯
 * @brief PA11 控制板载 LED2，低电平点亮
 */
#define LED2_Pin GPIO_PIN_11
#define LED2_GPIO_Port GPIOA

/**
 * @name 引脚定义: LED1 指示灯
 * @brief PA12 控制板载 LED1，低电平点亮
 */
#define LED1_Pin GPIO_PIN_12
#define LED1_GPIO_Port GPIOA

/**
 * @name 引脚定义: 电池 ADC 使能
 * @brief PB5 控制电池电压采样分压电路的通断，
 *        采样前使能以降低静态功耗
 */
#define BAT_ADC_EN_Pin GPIO_PIN_5
#define BAT_ADC_EN_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
