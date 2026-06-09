/**
 * @file    Int_SI24R1.h
 * @brief   SI24R1 2.4GHz wireless transceiver interface
 * @details SPI-based driver for SI24R1 (nRF24L01+ compatible).
 *          Provides register access, TX/RX mode switching, packet send/receive.
 *          Channel 40, 1Mbps data rate, 5-byte address, 17-byte payload.
 */

#ifndef __nRF24L01P__
#define __nRF24L01P__

#include "spi.h"
#include "Com_debug.h"
#include "freeRTOS.h"
#include "task.h"

/* ======================== GPIO Macros ======================== */

#define CS_LOW  HAL_GPIO_WritePin(SPI1_NSS_GPIO_Port, SPI1_NSS_Pin, GPIO_PIN_RESET)
#define CS_HIGH HAL_GPIO_WritePin(SPI1_NSS_GPIO_Port, SPI1_NSS_Pin, GPIO_PIN_SET)
#define CE_LOW  HAL_GPIO_WritePin(SI_EN_GPIO_Port, SI_EN_Pin, GPIO_PIN_RESET)
#define CE_HIGH HAL_GPIO_WritePin(SI_EN_GPIO_Port, SI_EN_Pin, GPIO_PIN_SET)

/* ======================== Radio Configuration ======================== */

#define CHANNEL         40      /**< RF channel (0~125) */
#define TX_ADR_WIDTH    5       /**< TX/RX address width in bytes */
#define TX_PLOAD_WIDTH  17      /**< Payload width in bytes */

/* ======================== SPI Commands ======================== */

#define SI24R1_READ_REG     0x00
#define SI24R1_WRITE_REG    0x20
#define RD_RX_PLOAD         0x61
#define WR_TX_PLOAD         0xA0
#define FLUSH_TX            0xE1
#define FLUSH_RX            0xE2
#define REUSE_TX_PL         0xE3
#define NOP                 0xFF

/* ======================== Register Addresses ======================== */

#define CONFIG      0x00
#define EN_AA       0x01
#define EN_RXADDR   0x02
#define SETUP_AW    0x03
#define SETUP_RETR  0x04
#define RF_CH       0x05
#define RF_SETUP    0x06
#define STATUS      0x07
#define OBSERVE_TX  0x08
#define RSSI        0x09
#define RX_ADDR_P0  0x0A
#define RX_ADDR_P1  0x0B
#define RX_ADDR_P2  0x0C
#define RX_ADDR_P3  0x0D
#define RX_ADDR_P4  0x0E
#define RX_ADDR_P5  0x0F
#define TX_ADDR     0x10
#define RX_PW_P0    0x11
#define RX_PW_P1    0x12
#define RX_PW_P2    0x13
#define RX_PW_P3    0x14
#define RX_PW_P4    0x15
#define RX_PW_P5    0x16
#define FIFO_STATUS 0x17

/* ======================== Status Register Bits ======================== */

#define RX_DR   0x40    /**< RX data ready interrupt */
#define TX_DS   0x20    /**< TX data sent interrupt */
#define MAX_RT  0x10    /**< Max retransmits exceeded interrupt */

/* ======================== Function Prototypes ======================== */

/**
 * @brief  Write a single byte to a register
 * @param reg   Register address (SI24R1_WRITE_REG | reg)
 * @param value Value to write
 * @return Status register value
 */
uint8_t Int_SI24R1_Write_Reg(uint8_t reg, uint8_t value);

/**
 * @brief  Write multiple bytes to a register (burst)
 * @param reg   Register address (SI24R1_WRITE_REG | reg)
 * @param pBuf  Data buffer to write
 * @param size  Number of bytes to write
 * @return Status register value
 */
uint8_t Int_SI24R1_Write_Buf(uint8_t reg, const uint8_t *pBuf, uint8_t size);

/**
 * @brief  Read a single byte from a register
 * @param reg Register address (SI24R1_READ_REG | reg)
 * @return Register value
 */
uint8_t Int_SI24R1_Read_Reg(uint8_t reg);

/**
 * @brief  Read multiple bytes from a register (burst)
 * @param reg   Register address (SI24R1_READ_REG | reg)
 * @param pBuf  Buffer to store read data
 * @param size  Number of bytes to read
 * @return Status register value
 */
uint8_t Int_SI24R1_Read_Buf(uint8_t reg, uint8_t *pBuf, uint8_t size);

/**
 * @brief  Initialize SI24R1 in receive mode
 */
void Int_SI24R1_RX_Mode(void);

/**
 * @brief  Initialize SI24R1 in transmit mode
 */
void Int_SI24R1_TX_Mode(void);

/**
 * @brief  Check for and read received packet
 * @param rxbuf Buffer to store received data (TX_PLOAD_WIDTH bytes)
 * @return 0=packet received, 1=no data available
 */
uint8_t Int_SI24R1_RxPacket(uint8_t *rxbuf);

/**
 * @brief  Transmit a packet and wait for completion
 * @param txbuf Data buffer to transmit
 * @return 0=success, 1=failure (max retransmits exceeded or no ACK)
 */
uint8_t Int_SI24R1_TxPacket(uint8_t *txbuf);

/**
 * @brief  Initialize SI24R1 hardware (verify connectivity and set RX mode)
 */
void Int_SI24R1_Init(void);

#endif /* __nRF24L01P__ */
