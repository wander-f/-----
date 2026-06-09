/**
 * @file    Int_SI24R1.h
 * @brief   SI24R1 / nRF24L01P 2.4G 无线通信接口
 * @details 提供 SPI 寄存器读写、TX/RX 模式切换、数据包收发等底层操作。
 *          SI24R1 与 nRF24L01P 完全兼容，可直接替换。
 */

#ifndef __INT_SI24R1_H__
#define __INT_SI24R1_H__

#include "spi.h"
#include "Com_debug.h"
#include "FreeRTOS.h"
#include "task.h"

/* ======================== 硬件引脚宏定义 ======================== */

/* 片选 (NSS) - PA15 */
#define CS_LOW  HAL_GPIO_WritePin(SPI1_NSS_GPIO_Port, SPI1_NSS_Pin, GPIO_PIN_RESET)
#define CS_HIGH HAL_GPIO_WritePin(SPI1_NSS_GPIO_Port, SPI1_NSS_Pin, GPIO_PIN_SET)

/* 芯片使能 (CE) */
#define CE_LOW  HAL_GPIO_WritePin(SI_EN_GPIO_Port, SI_EN_Pin, GPIO_PIN_RESET)
#define CE_HIGH HAL_GPIO_WritePin(SI_EN_GPIO_Port, SI_EN_Pin, GPIO_PIN_SET)

/* ======================== 通信参数 ======================== */

/** @brief 射频信道号 (2400 + CHANNEL MHz) */
#define CHANNEL   40
/** @brief 收发地址宽度 (字节) */
#define TX_ADR_WIDTH     5
/** @brief 有效数据载荷宽度 (字节) */
#define TX_PLOAD_WIDTH   17

/* ======================== SPI 命令 ======================== */

#define SI24R1_READ_REG   0x00  /*!< 读寄存器命令 */
#define SI24R1_WRITE_REG  0x20  /*!< 写寄存器命令 */
#define RD_RX_PLOAD       0x61  /*!< 读 RX 载荷 */
#define WR_TX_PLOAD       0xA0  /*!< 写 TX 载荷 */
#define FLUSH_TX          0xE1  /*!< 清除 TX FIFO */
#define FLUSH_RX          0xE2  /*!< 清除 RX FIFO */
#define REUSE_TX_PL       0xE3  /*!< 重用 TX 载荷 */
#define NOP               0xFF  /*!< 空操作(读状态寄存器) */

/* ======================== 寄存器地址 ======================== */

#define CONFIG      0x00  /*!< 配置寄存器 */
#define EN_AA       0x01  /*!< 自动应答使能 */
#define EN_RXADDR   0x02  /*!< 接收通道使能 */
#define SETUP_AW    0x03  /*!< 地址宽度设置 */
#define SETUP_RETR  0x04  /*!< 自动重发设置 */
#define RF_CH       0x05  /*!< 射频信道 */
#define RF_SETUP    0x06  /*!< 射频参数 */
#define STATUS      0x07  /*!< 状态寄存器 */
#define OBSERVE_TX  0x08  /*!< TX 监测 */
#define RSSI        0x09  /*!< 信号强度指示 */
#define RX_ADDR_P0  0x0A  /*!< 接收通道0地址 */
#define RX_ADDR_P1  0x0B  /*!< 接收通道1地址 */
#define RX_ADDR_P2  0x0C  /*!< 接收通道2地址 */
#define RX_ADDR_P3  0x0D  /*!< 接收通道3地址 */
#define RX_ADDR_P4  0x0E  /*!< 接收通道4地址 */
#define RX_ADDR_P5  0x0F  /*!< 接收通道5地址 */
#define TX_ADDR     0x10  /*!< 发送地址 */
#define RX_PW_P0    0x11  /*!< 接收通道0数据宽度 */
#define RX_PW_P1    0x12  /*!< 接收通道1数据宽度 */
#define RX_PW_P2    0x13  /*!< 接收通道2数据宽度 */
#define RX_PW_P3    0x14  /*!< 接收通道3数据宽度 */
#define RX_PW_P4    0x15  /*!< 接收通道4数据宽度 */
#define RX_PW_P5    0x16  /*!< 接收通道5数据宽度 */
#define FIFO_STATUS 0x17  /*!< FIFO 状态寄存器 */

/* ======================== 状态位定义 ======================== */

#define RX_DR   0x40  /*!< 接收数据就绪 */
#define TX_DS   0x20  /*!< 发送完成 */
#define MAX_RT  0x10  /*!< 达到最大重发次数 */

/* ======================== 函数接口 ======================== */

/**
 * @brief  写单字节寄存器
 * @param reg   寄存器地址 (SI24R1_WRITE_REG | reg)
 * @param value 写入值
 * @return 状态寄存器值
 */
uint8_t Int_SI24R1_Write_Reg(uint8_t reg, uint8_t value);

/**
 * @brief  写多字节寄存器/缓冲区
 * @param reg   寄存器地址 (SI24R1_WRITE_REG | reg)
 * @param pBuf  数据缓冲区指针
 * @param size  写入字节数
 * @return 状态寄存器值
 */
uint8_t Int_SI24R1_Write_Buf(uint8_t reg, const uint8_t *pBuf, uint8_t size);

/**
 * @brief  读单字节寄存器
 * @param reg 寄存器地址 (SI24R1_READ_REG | reg)
 * @return 寄存器值
 */
uint8_t Int_SI24R1_Read_Reg(uint8_t reg);

/**
 * @brief  读多字节寄存器/缓冲区
 * @param reg   寄存器地址 (SI24R1_READ_REG | reg)
 * @param pBuf  接收缓冲区指针
 * @param size  读取字节数
 * @return 状态寄存器值
 */
uint8_t Int_SI24R1_Read_Buf(uint8_t reg, uint8_t *pBuf, uint8_t size);

/**
 * @brief  初始化 SI24R1 为接收模式
 */
void Int_SI24R1_RX_Mode(void);

/**
 * @brief  初始化 SI24R1 为发送模式
 */
void Int_SI24R1_TX_Mode(void);

/**
 * @brief  接收一个数据包
 * @param rxbuf  接收数据缓冲区
 * @return 0=收到数据, 1=无数据
 */
uint8_t Int_SI24R1_RxPacket(uint8_t *rxbuf);

/**
 * @brief  发送一个数据包
 * @param txbuf  要发送的数据
 * @return 0=发送成功, 1=发送失败(重发耗尽/超时)
 */
uint8_t Int_SI24R1_TxPacket(uint8_t *txbuf);

/**
 * @brief  硬件接口层 SI24R1 初始化（含 SPI 自检）
 */
void Int_SI24R1_Init(void);

#endif /* __INT_SI24R1_H__ */
