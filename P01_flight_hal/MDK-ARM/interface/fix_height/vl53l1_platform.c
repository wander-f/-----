/**
 * @file    vl53l1_platform.c
 * @brief   VL53L1X platform-specific I2C abstraction implementation
 * @details Implements the I2C read/write callbacks required by ST VL53L1X API.
 *          Uses I2C2 (hi2c2) with 16-bit register addressing.
 *          Multi-byte values use big-endian byte order per ST specification.
 */

#include "vl53l1_platform.h"
#include <string.h>

/* Write/Read Multi (unused - VL53L1X API uses single byte/word/dword functions) */

int8_t VL53L1_WriteMulti(uint16_t dev, uint16_t index, uint8_t *pdata, uint32_t count)
{
    (void)dev;
    (void)index;
    (void)pdata;
    (void)count;
    return 0;
}

int8_t VL53L1_ReadMulti(uint16_t dev, uint16_t index, uint8_t *pdata, uint32_t count)
{
    (void)dev;
    (void)index;
    (void)pdata;
    (void)count;
    return 0;
}

/* Single-byte write */
int8_t VL53L1_WrByte(uint16_t dev, uint16_t index, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c2, dev, index, I2C_MEMADD_SIZE_16BIT, &data, 1, 1000);
    return 0;
}

/* Two-byte write (big-endian) */
int8_t VL53L1_WrWord(uint16_t dev, uint16_t index, uint16_t data)
{
    uint8_t buffer[2];
    buffer[0] = (uint8_t)(data >> 8);    /* MSB first */
    buffer[1] = (uint8_t)(data & 0xFF);  /* LSB second */

    HAL_I2C_Mem_Write(&hi2c2, dev, index, I2C_MEMADD_SIZE_16BIT, buffer, 2, 1000);
    return 0;
}

/* Four-byte write (big-endian) */
int8_t VL53L1_WrDWord(uint16_t dev, uint16_t index, uint32_t data)
{
    uint8_t buffer[4];
    buffer[0] = (uint8_t)(data >> 24);
    buffer[1] = (uint8_t)(data >> 16);
    buffer[2] = (uint8_t)(data >> 8);
    buffer[3] = (uint8_t)(data & 0xFF);

    HAL_I2C_Mem_Write(&hi2c2, dev, index, I2C_MEMADD_SIZE_16BIT, buffer, 4, 1000);
    return 0;
}

/* Single-byte read */
int8_t VL53L1_RdByte(uint16_t dev, uint16_t index, uint8_t *data)
{
    HAL_I2C_Mem_Read(&hi2c2, dev, index, I2C_MEMADD_SIZE_16BIT, data, 1, 1000);
    return 0;
}

/* Two-byte read (assemble from big-endian) */
int8_t VL53L1_RdWord(uint16_t dev, uint16_t index, uint16_t *data)
{
    uint8_t buffer[2];
    HAL_I2C_Mem_Read(&hi2c2, dev, index, I2C_MEMADD_SIZE_16BIT, buffer, 2, 1000);

    *data = ((uint16_t)buffer[0] << 8) | buffer[1];  /* Big-endian to host */
    return 0;
}

/* Four-byte read (assemble from big-endian) */
int8_t VL53L1_RdDWord(uint16_t dev, uint16_t index, uint32_t *data)
{
    uint8_t buffer[4];
    HAL_I2C_Mem_Read(&hi2c2, dev, index, I2C_MEMADD_SIZE_16BIT, buffer, 4, 1000);

    *data = ((uint32_t)buffer[0] << 24) | ((uint32_t)buffer[1] << 16)
          | ((uint32_t)buffer[2] << 8)  | buffer[3];
    return 0;
}

int8_t VL53L1_WaitMs(uint16_t dev, int32_t wait_ms)
{
    (void)dev;
    (void)wait_ms;
    return 0;
}
