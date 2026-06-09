/**
 * @file    Int_joystick.h
 * @brief   摇杆 ADC 接口
 * @details 定义摇杆数据结构体，提供 ADC 初始化和读取接口。
 *          ADC 使用 DMA 循环模式连续采集，CPU 仅在需要时读取最新值。
 */

#ifndef __INT_JOYSTICK_H__
#define __INT_JOYSTICK_H__

#include "adc.h"

/**
 * @brief 摇杆四通道数据结构体
 */
typedef struct
{
    int16_t thr;    /*!< 油门 (ADC1_IN1, PA1) */
    int16_t yaw;    /*!< 偏航 (ADC1_IN6, PA6) */
    int16_t pit;    /*!< 俯仰 (ADC1_IN2, PA2) */
    int16_t rol;    /*!< 横滚 (ADC1_IN3, PA3) */
} Joystick_Struct;

/**
 * @brief  初始化摇杆 ADC（启动 DMA 连续转换）
 * @note   ADC 转换顺序固定为: Channel1(THR) → Channel6(YAW) → Channel2(PIT) → Channel3(ROL)
 */
void Int_joystick_init(void);

/**
 * @brief  从 DMA 缓冲区读取最新摇杆 ADC 值
 * @param joystick  输出参数，指向保存四通道数据的结构体
 */
void Int_joystick_get(Joystick_Struct *joystick);

#endif /* __INT_JOYSTICK_H__ */
