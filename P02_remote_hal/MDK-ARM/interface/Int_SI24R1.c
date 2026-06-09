/**
 * @file    Int_SI24R1.c
 * @brief   SI24R1 / nRF24L01P 2.4G 无线通信实现
 * @details 通过 SPI1 与 SI24R1 通信。支持寄存器读写、信道配置、
 *          TX/RX 模式切换、数据包收发。
 *          通信速率: 1Mbps, 发射功率: 4dBm, 自动重发: 10 次。
 */

#include "Int_SI24R1.h"

/* ======================== 本地常量 ======================== */

/*
 * 收发地址 (5 字节)。发送地址与接收通道 0 地址相同，
 * 这是实现自动应答(ACK)的前提：只有地址匹配的设备才能回复 ACK。
 */
static const uint8_t TX_ADDRESS[TX_ADR_WIDTH] = {0x0A, 0x01, 0x06, 0x1E, 0x01};

/** @brief SI24R1 自检缓冲区 */
static uint8_t si24r1_self_check_buf[5] = {0};

/* ======================== 内部辅助函数 ======================== */

/**
 * @brief  通过 SPI 收发一个字节
 * @param byte  待发送的字节
 * @return 同时接收到的字节
 */
static uint8_t spi_read_write_byte(uint8_t byte)
{
    uint8_t rx_data = 0;
    HAL_SPI_TransmitReceive(&hspi1, &byte, &rx_data, 1, 1000);
    return rx_data;
}

/* ======================== 寄存器操作 ======================== */

/**
 * @brief  写单字节寄存器
 * @param reg   寄存器地址 (需按位或 SI24R1_WRITE_REG = 0x20)
 * @param value 写入值
 * @return 状态寄存器 (STATUS) 的值
 */
uint8_t Int_SI24R1_Write_Reg(uint8_t reg, uint8_t value)
{
    CS_LOW;
    uint8_t status = spi_read_write_byte(reg);
    spi_read_write_byte(value);
    CS_HIGH;
    return status;
}

/**
 * @brief  写多字节寄存器 / TX 载荷 / RX 地址
 * @param reg   寄存器地址或命令
 * @param pBuf  数据源指针
 * @param size  字节数
 * @return 状态寄存器 (STATUS) 的值
 */
uint8_t Int_SI24R1_Write_Buf(uint8_t reg, const uint8_t *pBuf, uint8_t size)
{
    CS_LOW;
    uint8_t status = spi_read_write_byte(reg);
    for (uint8_t i = 0; i < size; i++)
    {
        spi_read_write_byte(pBuf[i]);
    }
    CS_HIGH;
    return status;
}

/**
 * @brief  读单字节寄存器
 * @param reg 寄存器地址 (需按位或 SI24R1_READ_REG = 0x00)
 * @return 寄存器值
 */
uint8_t Int_SI24R1_Read_Reg(uint8_t reg)
{
    CS_LOW;
    spi_read_write_byte(reg);
    uint8_t value = spi_read_write_byte(0); /* 发送 NOP 以获取返回值 */
    CS_HIGH;
    return value;
}

/**
 * @brief  读多字节寄存器 / RX 载荷
 * @param reg   寄存器地址或命令
 * @param pBuf  接收缓冲区指针
 * @param size  期望读取的字节数
 * @return 状态寄存器 (STATUS) 的值
 */
uint8_t Int_SI24R1_Read_Buf(uint8_t reg, uint8_t *pBuf, uint8_t size)
{
    CS_LOW;
    uint8_t status = spi_read_write_byte(reg);
    for (uint8_t i = 0; i < size; i++)
    {
        pBuf[i] = spi_read_write_byte(0);
    }
    CS_HIGH;
    return status;
}

/* ======================== 模式切换 ======================== */

/**
 * @brief  初始化为接收 (RX) 模式
 * @details 配置接收通道 0 的地址与发送地址一致（用于接收自己的 ACK 或飞控回传）。
 *          使能自动应答、16 位 CRC、1Mbps 数据率。
 */
void Int_SI24R1_RX_Mode(void)
{
    CE_LOW;

    /* 接收通道 0 地址 = TX_ADDRESS，确保与发送端地址匹配 */
    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + RX_ADDR_P0,
                         TX_ADDRESS, TX_ADR_WIDTH);
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_AA, 0x01);      /* 使能通道0自动应答 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_RXADDR, 0x01);   /* 使能通道0接收 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_CH, CHANNEL);     /* 射频信道 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RX_PW_P0, TX_PLOAD_WIDTH); /* 载荷宽度 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_SETUP, 0x06);    /* 1Mbps, 4dBm */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + CONFIG, 0x0f);      /* CRC16, 上电, RX */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, 0xff);      /* 清除所有中断标志 */
    CE_HIGH;
}

/**
 * @brief  初始化为发送 (TX) 模式
 * @details 设置发送地址和接收通道 0 地址（用于自动应答）。
 *          自动重发: 等待 250μs+86μs，最多重试 10 次。
 */
void Int_SI24R1_TX_Mode(void)
{
    CE_LOW;

    /* 设置发送地址和接收通道0地址（ACK 回传需要） */
    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + TX_ADDR, TX_ADDRESS, TX_ADR_WIDTH);
    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + RX_ADDR_P0, TX_ADDRESS, TX_ADR_WIDTH);

    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_AA, 0x01);       /* 使能自动应答 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_RXADDR, 0x01);    /* 使能通道0 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + SETUP_RETR, 0x0a);   /* 重发延时250+86μs, 10次 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_CH, CHANNEL);     /* 射频信道 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_SETUP, 0x06);     /* 1Mbps, 4dBm */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + CONFIG, 0x0e);       /* CRC16, 上电 (无PRIM_RX) */
    CE_HIGH;
}

/* ======================== 数据收发 ======================== */

/**
 * @brief  检查 RX FIFO 中是否有数据并读取
 * @note   SI24R1 硬件将接收到的数据存入 FIFO 队列，通过 STATUS 寄存器
 *         的 RX_DR 位判断是否有数据。读取后需清除 FIFO 防止下溢。
 * @param rxbuf  接收数据缓冲区
 * @return 0=成功收到数据, 1=无可用数据
 */
uint8_t Int_SI24R1_RxPacket(uint8_t *rxbuf)
{
    /*
     * 读取 STATUS 寄存器会同时获得中断标志位状态。
     * 写回相同的值可清除 RX_DS 中断，因为 SI24R1 采用写 1 清除的设计。
     */
    uint8_t state = Int_SI24R1_Read_Reg(STATUS);
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, state);

    if (state & RX_DR)
    {
        /* 从 RX FIFO 读取载荷数据 */
        Int_SI24R1_Read_Buf(RD_RX_PLOAD, rxbuf, TX_PLOAD_WIDTH);
        /* 清空 RX FIFO，防止下次接收时读到旧数据 */
        Int_SI24R1_Write_Reg(FLUSH_RX, 0xff);
        return 0;
    }
    return 1;
}

/**
 * @brief  发送数据包并等待发送完成
 * @details 写入 TX FIFO 后拉高 CE 启动发送。使用轮询方式等待
 *          发送完成(TX_DS)或重发耗尽(MAX_RT)。不使用 IRQ 中断。
 * @param txbuf  待发送数据缓冲区
 * @return 0=发送成功(收到 ACK), 1=发送失败
 */
uint8_t Int_SI24R1_TxPacket(uint8_t *txbuf)
{
    CE_LOW;

    /* 写入 17 字节载荷到 TX FIFO */
    Int_SI24R1_Write_Buf(WR_TX_PLOAD, txbuf, TX_PLOAD_WIDTH);
    CE_HIGH; /* CE >10μs 脉冲触发发送 */

    /*
     * 轮询等待发送完成或达到最大重发次数。
     * 使用 vTaskDelay(1) 让出 CPU，避免阻塞低优先级任务。
     *
     * 若不使用中断，典型的发送时间:
     *   一次发送 ~1ms, 重发10次最多 ~10ms
     */
    uint8_t state = Int_SI24R1_Read_Reg(STATUS);
    while (((state & TX_DS) == 0) && ((state & MAX_RT) == 0))
    {
        vTaskDelay(1);
        state = Int_SI24R1_Read_Reg(STATUS);
    }

    /* 清除中断标志 */
    Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, state);

    if (state & MAX_RT)
    {
        /* 达到最大重发次数仍未收到 ACK，清空 TX FIFO */
        Int_SI24R1_Write_Reg(FLUSH_TX, 0xff);
        return 1;
    }

    /* TX_DS 位置位表示发送成功且收到 ACK */
    return (state & TX_DS) ? 0 : 1;
}

/* ======================== 自检与初始化 ======================== */

/**
 * @brief  SI24R1 SPI 通信自检
 * @details 写入一个已知地址数据到 TX_ADDR 寄存器，再回读对比。
 *          若读写一致说明 SPI 通信及 SI24R1 芯片均正常。
 * @return 0=检测通过, 1=检测失败
 */
uint8_t Int_SI24R1_Check(void)
{
    /*
     * 首次读取确保 SPI 时序稳定。
     * SI24R1 上电后某些寄存器为随机值，先读一次可避免首字节异常。
     */
    Int_SI24R1_Read_Buf(SI24R1_READ_REG + TX_ADDR, si24r1_self_check_buf, TX_ADR_WIDTH);

    /* 写入已知的发送地址 */
    Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + TX_ADDR, TX_ADDRESS, TX_ADR_WIDTH);

    /* 回读并逐字节比对 */
    Int_SI24R1_Read_Buf(SI24R1_READ_REG + TX_ADDR, si24r1_self_check_buf, TX_ADR_WIDTH);

    for (uint8_t i = 0; i < TX_ADR_WIDTH; i++)
    {
        if (si24r1_self_check_buf[i] != TX_ADDRESS[i])
        {
            return 1; /* 读写不一致，SPI 或芯片故障 */
        }
    }

    return 0;
}

/**
 * @brief  SI24R1 完整初始化
 * @details 上电后等待 200ms 让芯片稳定，然后循环检测直到 SPI 通信正常，
 *          最后设置默认状态为接收模式。
 */
void Int_SI24R1_Init(void)
{
    /* SI24R1 数据手册要求上电后 >100ms 才能进行 SPI 操作 */
    HAL_Delay(200);

    /*
     * 循环检测直到通信成功。理论上 SPI 和芯片正常工作后应立即通过，
     * 但如果硬件未上电或连接异常，会在此处死等。
     */
    while (Int_SI24R1_Check() == 1)
    {
        HAL_Delay(10);
    }

    /* 默认进入接收模式，等待飞控端数据 */
    Int_SI24R1_RX_Mode();
    debug_printf("SI24R1 Init Success!\r\n");
}
