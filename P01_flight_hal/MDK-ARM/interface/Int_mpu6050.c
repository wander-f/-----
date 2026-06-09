/**
 * @file    Int_mpu6050.c
 * @brief   MPU6050 6-axis IMU sensor driver implementation
 * @details I2C1 communication. Provides register access, initialization,
 *          zero-offset calibration, and data read functions.
 */

#include "Int_mpu6050.h"

/* ======================== Calibration Offsets ======================== */

static int32_t acc_x_offset = 0;
static int32_t acc_y_offset = 0;
static int32_t acc_z_offset = 0;
static int32_t gyro_x_offset = 0;
static int32_t gyro_y_offset = 0;
static int32_t gyro_z_offset = 0;

/* ======================== Register Access ======================== */

void Int_MPU6050_Write_Reg(uint8_t reg, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR_WRITE, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, 1000);
}

void Int_MPU6050_Read_Reg(uint8_t reg, uint8_t *data)
{
    HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR_READ, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}

/* ======================== Zero-Offset Calibration ======================== */

void Int_MPU6050_calculate_offset(void)
{
    /*
     * Phase 1: Wait for vehicle to be perfectly still.
     * Criterion: absolute difference between consecutive accel readings < 400, 
     * sustained for 100 consecutive samples. This ensures the vehicle is 
     * stationary before sampling calibration data.
     */
    Accel_struct current_accel = {0};
    Accel_struct last_accel = {0};
    uint8_t stable_count = 0;

    Int_MPU6050_Get_Acc(&last_accel);

    while (stable_count < 100)
    {
        Int_MPU6050_Get_Acc(&current_accel);

        /*
         * Threshold 400 is deliberately generous to account for
         * floor vibrations and sensor noise. A too-strict threshold
         * would make calibration fail on slightly imperfect surfaces.
         */
        if (abs(current_accel.accel_x - last_accel.accel_x) < 400
         && abs(current_accel.accel_y - last_accel.accel_y) < 400
         && abs(current_accel.accel_z - last_accel.accel_z) < 400)
        {
            stable_count++;
        }
        else
        {
            stable_count = 0;  /* Reset on any movement */
        }

        last_accel = current_accel;
        vTaskDelay(6);
    }

    /*
     * Phase 2: Sample 100 readings to compute average offset.
     * 
     * Accel Z offset: subtract 16384 (1g at ±2g range) since gravity
     * always pulls Z-axis when level.
     * Gyro offsets: should be near zero when stationary.
     */
    Gyro_Accel_Struct sample_data = {0};
    int32_t acc_x_sum = 0, acc_y_sum = 0, acc_z_sum = 0;
    int32_t gyro_x_sum = 0, gyro_y_sum = 0, gyro_z_sum = 0;

    for (uint8_t i = 0; i < 100; i++)
    {
        Int_MPU6050_Get_Data(&sample_data);

        acc_x_sum += sample_data.accel.accel_x;
        acc_y_sum += sample_data.accel.accel_y;
        acc_z_sum += (sample_data.accel.accel_z - 16384);  /* Remove gravity component */

        gyro_x_sum += sample_data.gyro.gyro_x;
        gyro_y_sum += sample_data.gyro.gyro_y;
        gyro_z_sum += sample_data.gyro.gyro_z;

        vTaskDelay(6);  /* Allow sensor to stabilize between samples */
    }

    acc_x_offset   = acc_x_sum / 100;
    acc_y_offset   = acc_y_sum / 100;
    acc_z_offset   = acc_z_sum / 100;
    gyro_x_offset  = gyro_x_sum / 100;
    gyro_y_offset  = gyro_y_sum / 100;
    gyro_z_offset  = gyro_z_sum / 100;
}

/* ======================== Initialization ======================== */

void Int_MPU6050_Init(void)
{
    uint8_t reg_value = 0;

    /* Step 1: Reset chip - sets all registers to power-on defaults */
    Int_MPU6050_Write_Reg(MPU_PWR_MGMT1_REG, 0x80);

    /* Wait for reset to complete (PWR_MGMT1 returns 0x40 in sleep mode) */
    while (reg_value != 0x40)
    {
        Int_MPU6050_Read_Reg(MPU_PWR_MGMT1_REG, &reg_value);
    }

    /* Wake sensor: clear sleep bit to enter normal operation mode */
    Int_MPU6050_Write_Reg(MPU_PWR_MGMT1_REG, 0x00);

    /*
     * Step 2: Set sensor ranges.
     * Gyroscope: ±2000°/s (full scale = 0x1B, bits 4:3 = 11)
     * Accelerometer: ±2g (full scale = 0x1C, bits 4:3 = 00)
     * 
     * Choose the smallest range that covers expected motion:
     * smaller range = higher resolution.
     */
    Int_MPU6050_Write_Reg(MPU_GYRO_CFG_REG,  3 << 3);
    Int_MPU6050_Write_Reg(MPU_ACCEL_CFG_REG, 0x00);

    /* Step 3: Disable interrupts (not used - we poll for data) */
    Int_MPU6050_Write_Reg(MPU_INT_EN_REG, 0x00);

    /* Step 4: Disable FIFO and I2C master mode */
    Int_MPU6050_Write_Reg(MPU_USER_CTRL_REG, 0x00);

    /*
     * Step 5: Set sample rate divider.
     * Gyro output rate = 1kHz, sample rate = 1kHz / (divider+1)
     * divider=1 -> sample rate = 500Hz. Must be >= 2x control loop rate (Nyquist).
     */
    Int_MPU6050_Write_Reg(MPU_SAMPLE_RATE_REG, 0x01);

    /* Step 6: Set DLPF (Digital Low-Pass Filter) bandwidth ~184Hz */
    Int_MPU6050_Write_Reg(MPU_CFG_REG, 1);

    /* Step 7: Select PLL X-axis gyro as clock source (better stability than internal RC) */
    Int_MPU6050_Write_Reg(MPU_PWR_MGMT1_REG, 0x01);

    /* Step 8: Enable all sensors (gyro + accel) */
    Int_MPU6050_Write_Reg(MPU_PWR_MGMT2_REG, 0x00);

    /* Step 9: Run zero-offset calibration (vehicle must be still) */
    Int_MPU6050_calculate_offset();
}

/* ======================== Data Read Functions ======================== */

void Int_MPU6050_Get_Gyro(Gyro_struct *gyro)
{
    uint8_t high, low;

    Int_MPU6050_Read_Reg(MPU_GYRO_XOUTH_REG, &high);
    Int_MPU6050_Read_Reg(MPU_GYRO_XOUTL_REG, &low);
    gyro->gyro_x = (high << 8 | low) - gyro_x_offset;

    Int_MPU6050_Read_Reg(MPU_GYRO_YOUTH_REG, &high);
    Int_MPU6050_Read_Reg(MPU_GYRO_YOUTL_REG, &low);
    gyro->gyro_y = (high << 8 | low) - gyro_y_offset;

    Int_MPU6050_Read_Reg(MPU_GYRO_ZOUTH_REG, &high);
    Int_MPU6050_Read_Reg(MPU_GYRO_ZOUTL_REG, &low);
    gyro->gyro_z = (high << 8 | low) - gyro_z_offset;
}

void Int_MPU6050_Get_Acc(Accel_struct *acc)
{
    uint8_t high, low;

    Int_MPU6050_Read_Reg(MPU_ACCEL_XOUTH_REG, &high);
    Int_MPU6050_Read_Reg(MPU_ACCEL_XOUTL_REG, &low);
    acc->accel_x = (high << 8 | low) - acc_x_offset;

    Int_MPU6050_Read_Reg(MPU_ACCEL_YOUTH_REG, &high);
    Int_MPU6050_Read_Reg(MPU_ACCEL_YOUTL_REG, &low);
    acc->accel_y = (high << 8 | low) - acc_y_offset;

    Int_MPU6050_Read_Reg(MPU_ACCEL_ZOUTH_REG, &high);
    Int_MPU6050_Read_Reg(MPU_ACCEL_ZOUTL_REG, &low);
    acc->accel_z = (high << 8 | low) - acc_z_offset;
}

void Int_MPU6050_Get_Data(Gyro_Accel_Struct *data)
{
    Int_MPU6050_Get_Gyro(&data->gyro);
    Int_MPU6050_Get_Acc(&data->accel);
}
