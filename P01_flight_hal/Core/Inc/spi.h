/**
 * @file    spi.h
 * @brief   SPI1 外设初始化接口
 *          飞控板使用 SPI1 与 SI24R1 无线收发模块通信。
 *          SPI1 配置为：主机模式、全双工、8 位数据、MSB 优先。
 *
 * @note    SPI1 NSS 使用软件控制 (PA4)，通过 GPIO 手动拉低/拉高。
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
#ifndef __SPI_H__
#define __SPI_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/** @brief SPI1 句柄（SI24R1 无线模块总线） */
extern SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 SPI1 外设
 *         配置为：主机、全双工、8 位、CPOL=0 CPHA=0、软件 NSS、
 *         预分频 8（~9MHz @ 72MHz 系统时钟）、MSB 优先。
 * @note   CubeMX 生成的自动初始化函数。
 */
void MX_SPI1_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __SPI_H__ */

