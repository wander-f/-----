/**
 * @file    spi.h
 * @brief   遥控器 SPI1 外设初始化接口
 *          遥控器使用 SPI1（已重映射至 PB3-SCK, PB4-MISO, PB5-MOSI）
 *          与 SI24R1 无线模块通信。
 *
 * @note    SPI1 的重映射是为了避免与 SWD 调试接口的引脚冲突。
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

/** @brief SPI1 句柄（重映射后连接 SI24R1 无线模块） */
extern SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
 * @brief  初始化 SPI1 外设
 *         配置参数同飞控板：主机、全双工、8 位、CPOL=0 CPHA=0、
 *         软件 NSS、预分频 /8、MSB 优先。
 *         使用重映射引脚 PB3/PB4/PB5。
 */
void MX_SPI1_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __SPI_H__ */

