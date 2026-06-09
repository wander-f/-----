/**
 * @file    usart.h
 * @brief   USART2 串口初始化接口
 *          飞控板通过 USART2 (PA2-TX, PA3-RX) 输出调试日志信息，
 *          波特率 115200，8N1 格式。
 *
 * @note    调试日志通过 printf 重定向到 USART2 输出，
 *          需在链接脚本中实现 _write 或 fputc 的 HAL 映射。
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
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/** @brief USART2 句柄（调试串口） */
extern UART_HandleTypeDef huart2;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 USART2 串口
 *         配置 PA2-TX, PA3-RX，波特率 115200，8 位数据，1 位停止位，无校验。
 * @note   CubeMX 生成的自动初始化函数。
 */
void MX_USART2_UART_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

