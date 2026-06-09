/**
 * @file    Int_SI24R1.c
 * @brief   SI24R1 2.4GHz wireless transceiver driver implementation
 * @details SPI-based register access, TX/RX mode control, packet transport.
 *          Pin-compatible with nRF24L01+ using Enhanced ShockBurst protocol.
 */

#include "Int_SI24R1.h"

/* Common transmit address (receiver uses same address for Pipe 0) */
static const uint8_t TX_ADDRESS[TX_ADR_WIDTH] = {0x0A, 0x01, 0x06, 0x1E, 0x01};

/* ======================== SPI Primitive ======================== */

/**
 * @brief  SPI read/write one byte
 * @param byte Data byte to send
 * @return Data byte received from SI24R1
 */
static uint8_t spi_read_write(uint8_t byte)
{
    uint8_t rx_data = 0;
    HAL_SPI_TransmitReceive(&hspi1, &byte, &rx_data, 1, 1000);
    return rx_data;
}

/* ======================== Register Access ======================== */

uint8_t Int_SI24R1_Write_Reg(uint8_t reg, uint8_t value)
{
    uint8_t status;
    CS_LOW;
    status = spi_read_write(reg);
    spi_read_write(value);
    CS_HIGH;
    return status;
}

uint8_t Int_SI24R1_Write_Buf(uint8_t reg, const uint8_t *buffer, uint8_t size)
{
    uint8_t status;
    CS_LOW;
    status = spi_read_write(reg);
    for (uint8_t i = 0; i < size; i++)
    {
        spi_read_write(buffer[i]);
    }
    CS_HIGH;
    return status;
}

uint8_t Int_SI24R1_Read_Reg(uint8_t reg)
{
    uint8_t value;
    CS_LOW;
    spi_read_write(reg);
    value = spi_read_write(0);
    CS_HIGH;
    return value;
}

uint8_t Int_SI24R1_Read_Buf(uint8_t reg, uint8_t *buffer, uint8_t size)
{
    uint8_t status;
    CS_LOW;
    status = spi_read_write(reg);
    for (uint8_t i = 0; i < size; i++)
    {
        buffer[i] = spi_read_write(0);
    }
    CS_HIGH;
    return status;
}

/* ======================== Mode Configuration ======================== */

void Int_SI24R1_RX_Mode(void)
{
    CE_LOW;

    /* RX Pipe 0 uses same address as TX for auto-acknowledgment */
    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + RX_ADDR_P0, TX_ADDRESS, TX_ADR_WIDTH);
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_AA,      0x01);   /* Enable auto-ack on pipe 0 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_RXADDR,   0x01);   /* Enable pipe 0 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_CH,       CHANNEL); /* Set RF channel */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RX_PW_P0,    TX_PLOAD_WIDTH); /* Match payload width */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_SETUP,    0x06);   /* 1Mbps, +4dBm */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + CONFIG,      0x0F);   /* CRC enabled (16-bit), RX mode, power up */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS,      0xFF);   /* Clear all interrupts */

    CE_HIGH;
}

void Int_SI24R1_TX_Mode(void)
{
    CE_LOW;

    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + TX_ADDR,    TX_ADDRESS, TX_ADR_WIDTH);
    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + RX_ADDR_P0, TX_ADDRESS, TX_ADR_WIDTH); /* For ACK */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_AA,       0x01);    /* Enable auto-ack on pipe 0 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_RXADDR,   0x01);    /* Enable pipe 0 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + SETUP_RETR,  0x0A);    /* Auto-retransmit: 250us+86us delay, 10 retries */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_CH,       CHANNEL);
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_SETUP,    0x06);    /* 1Mbps, +4dBm */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + CONFIG,      0x0E);    /* CRC enabled (16-bit), TX mode, power up */

    CE_HIGH;
}

/* ======================== Packet Transfer ======================== */

uint8_t Int_SI24R1_RxPacket(uint8_t *rx_buffer)
{
    /*
     * Read and clear status register simultaneously.
     * Status register uses write-1-to-clear for interrupt flags,
     * so we write back the same value we just read.
     */
    uint8_t status = Int_SI24R1_Read_Reg(STATUS);
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, status);

    if (status & RX_DR)
    {
        /* Data available in RX FIFO */
        Int_SI24R1_Read_Buf(RD_RX_PLOAD, rx_buffer, TX_PLOAD_WIDTH);
        Int_SI24R1_Write_Reg(FLUSH_RX, 0xFF);  /* Clear RX FIFO */
        return 0;
    }

    return 1;  /* No data received */
}

uint8_t Int_SI24R1_TxPacket(uint8_t *tx_buffer)
{
    uint8_t status;

    CE_LOW;
    Int_SI24R1_Write_Buf(WR_TX_PLOAD, tx_buffer, TX_PLOAD_WIDTH);
    CE_HIGH;  /* Pulse CE to start transmission */

    /*
     * Poll for TX completion.
     * We poll rather than use IRQ because this is called from a FreeRTOS task
     * and we can afford blocking with vTaskDelay between polls.
     */
    status = Int_SI24R1_Read_Reg(STATUS);
    while (((status & TX_DS) == 0) && ((status & MAX_RT) == 0))
    {
        status = Int_SI24R1_Read_Reg(STATUS);
        vTaskDelay(1);
    }

    /* Clear TX interrupt flags */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, status);

    if (status & MAX_RT)
    {
        /* Max auto-retransmits exceeded: clear TX FIFO and report failure */
        Int_SI24R1_Write_Reg(FLUSH_TX, 0xFF);
        return 1;
    }

    if (status & TX_DS)
    {
        return 0;  /* Transmit successful (ACK received) */
    }

    return 1;
}

/* ======================== Hardware Initialization ======================== */

static uint8_t si24r1_rx_buff[5] = {0};

/**
 * @brief  Verify SI24R1 connectivity via write-read-back test
 * @return 0=communication OK, 1=failed
 */
static uint8_t check_connectivity(void)
{
    /* First read ensures SPI is synchronized before write test */
    Int_SI24R1_Read_Buf(SI24R1_READ_REG + TX_ADDR, si24r1_rx_buff, TX_ADR_WIDTH);

    /* Write then read back TX_ADDR register */
    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + TX_ADDR, TX_ADDRESS, TX_ADR_WIDTH);
    Int_SI24R1_Read_Buf(SI24R1_READ_REG + TX_ADDR, si24r1_rx_buff, TX_ADR_WIDTH);

    for (uint8_t i = 0; i < TX_ADR_WIDTH; i++)
    {
        if (si24r1_rx_buff[i] != TX_ADDRESS[i])
        {
            return 1;
        }
    }

    return 0;
}

void Int_SI24R1_Init(void)
{
    /* Power-on stabilization delay per datasheet (>100ms) */
    HAL_Delay(200);

    /* Wait for successful communication verification */
    while (check_connectivity() == 1)
    {
        HAL_Delay(10);
    }

    /* Default to RX mode; TX mode is switched to only during transmission */
    Int_SI24R1_RX_Mode();

    debug_printf("SI24R1 init successful\r\n");
}
