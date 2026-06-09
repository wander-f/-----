/**
 * @file    Inf_OLED.h
 * @brief   OLED 显示驱动接口 (软件 SPI)
 * @details 使用 GPIO 模拟 SPI 协议驱动 128×64 OLED 显示屏 (SSD1306 兼容)。
 *
 * GPIO 引脚映射:
 *   CS  (片选)   = PA4
 *   DC  (数据/命令) = PB1
 *   RST (复位)   = PB0
 *   SDIN (数据)  = PA7
 *   SCLK (时钟)  = PA5
 */

#ifndef __INF_OLED_H__
#define __INF_OLED_H__

#include "main.h"
#include "gpio.h"

/* ======================== GPIO 引脚宏 ======================== */

#define OLED_CS_GPIO    GPIOA
#define OLED_CS_Pin     GPIO_PIN_4

#define OLED_DC_GPIO    GPIOB
#define OLED_DC_Pin     GPIO_PIN_1

#define OLED_RST_GPIO   GPIOB
#define OLED_RST_Pin    GPIO_PIN_0

#define OLED_SDIN_GPIO  GPIOA
#define OLED_SDIN_Pin   GPIO_PIN_7

#define OLED_SCLK_GPIO  GPIOA
#define OLED_SCLK_Pin   GPIO_PIN_5

/* ======================== GPIO 操作内联宏 ======================== */

#define OLED_CS_Clr()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
#define OLED_CS_Set()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)

#define OLED_DC_Clr()   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET)
#define OLED_DC_Set()   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET)

#define OLED_RST_Clr()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET)
#define OLED_RST_Set()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET)

#define OLED_SDIN_Clr() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET)
#define OLED_SDIN_Set() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET)

#define OLED_SCLK_Clr() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET)
#define OLED_SCLK_Set() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET)

/* ======================== 类型常量 ======================== */

#define OLED_CMD   0   /*!< 写命令标志 */
#define OLED_DATA  1   /*!< 写数据标志 */

/* ======================== 显存 ======================== */

/** @brief OLED 显存缓冲区 [列 0~127][页 0~7] */
extern uint8_t OLED_GRAM[128][8];

/* ======================== 函数接口 ======================== */

/**
 * @brief  初始化 OLED 显示屏
 */
void OLED_Init(void);

/**
 * @brief  向 OLED 写入一个字节
 * @param dat  要写入的数据
 * @param cmd  0=命令, 1=数据
 */
void OLED_WR_Byte(uint8_t dat, uint8_t cmd);

/**
 * @brief  开启 OLED 显示 (DCDC 和显示使能)
 */
void OLED_Display_On(void);

/**
 * @brief  关闭 OLED 显示 (DCDC 和显示禁用)
 */
void OLED_Display_Off(void);

/**
 * @brief  将显存缓冲区内容刷新到 OLED
 */
void OLED_Refresh_Gram(void);

/**
 * @brief  清空显存并刷新 (全黑屏)
 */
void OLED_Clear(void);

/**
 * @brief  在指定位置画点
 * @param x  列坐标 (0~127)
 * @param y  行坐标 (0~63)
 * @param t  1=填充, 0=擦除
 */
void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t);

/**
 * @brief  在指定位置显示一个 ASCII 字符
 * @param x    列坐标
 * @param y    行坐标
 * @param chr  字符 ASCII 码
 * @param size 字体大小: 12 或 16
 * @param mode 0=反白, 1=正常
 */
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode);

/**
 * @brief  在指定位置显示字符串
 * @param x    列坐标
 * @param y    行坐标
 * @param p    字符串指针
 * @param size 字体大小: 12 或 16
 * @param mode 0=反白, 1=正常
 */
void OLED_ShowString(uint8_t x, uint8_t y, const uint8_t *p, uint8_t size, uint8_t mode);

/**
 * @brief  在指定位置显示半个汉字(6 字节点阵)
 * @param x    列坐标
 * @param y    行坐标
 * @param chr  汉字字模索引
 * @param size 字体大小(通常 12)
 * @param mode 0=反白, 1=正常
 */
void OLED_ShowCH(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode);

/**
 * @brief  在指定位置显示一个完整汉字(两个半字组合)
 * @param x    列坐标
 * @param y    行坐标
 * @param chr  汉字索引(0=尚,1=硅,2=谷,3=嵌,4=入,5=式)
 * @param size 字体大小
 * @param mode 0=反白, 1=正常
 */
void OLED_Show_CH(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode);

#endif /* __INF_OLED_H__ */
