/**
 * @file    Int_joystick.c
 * @brief   摇杆 ADC 接口实现
 * @details 使用 STM32F103 的 ADC1 在 DMA 循环模式下连续采集 4 个通道的摇杆电位器值。
 *          采集顺序: THR(PA1) → YAW(PA6) → PIT(PA2) → ROL(PA3)
 */

#include "Int_joystick.h"

/** @brief DMA 循环缓冲区，存放 4 通道 ADC 原始值 (半字对齐) */
static uint16_t adc_buffer[4] = {0};

/**
 * @brief  启动 ADC DMA 连续转换
 * @note   DMA 在后台持续运行，adc_buffer 中始终保存最新采样值。
 *         每个转换周期约 14μs(ADC 时钟 12MHz, 采样周期 239.5 周期)。
 */
void Int_joystick_init(void)
{
    /*
     * 启动 ADC1 的 DMA 传输，将转换结果自动存入 adc_buffer。
     * 参数意义: (ADC句柄, DMA目标地址, 转换次数)
     * 每次转换 4 个通道，DMA 设为循环模式，转换完成后自动重启。
     */
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buffer, 4);
}

/**
 * @brief  从 DMA 循环缓冲区读取四通道最新 ADC 值
 * @details 直接内存拷贝，不涉及外设通信，执行时间极短(μs 级别)。
 *          由于 DMA 在后台持续更新缓冲区，读取无需等待。
 * @param joystick  输出参数，接收四个通道的当前 ADC 原始值
 */
void Int_joystick_get(Joystick_Struct *joystick)
{
    /*
     * 通道映射关系必须与 CUBEMX ADC 配置的 Rank 顺序一致:
     * Rank1 → adc_buffer[0] = THR (ADC1_IN1, PA1)
     * Rank2 → adc_buffer[1] = YAW (ADC1_IN6, PA6)
     * Rank3 → adc_buffer[2] = PIT (ADC1_IN2, PA2)
     * Rank4 → adc_buffer[3] = ROL (ADC1_IN3, PA3)
     */
    joystick->thr = adc_buffer[0];
    joystick->yaw = adc_buffer[1];
    joystick->pit = adc_buffer[2];
    joystick->rol = adc_buffer[3];
}
