/**
 * @file    Int_IP5305T.c
 * @brief   IP5305T 电源管理芯片实现
 * @details IP5305T 是电源管理 IC，集成充电和升压功能。
 *          其自动休眠特性会在无负载一段时间后关闭输出，
 *          需要定时通过 POWER_KEY 引脚模拟按键操作来保持唤醒。
 */

#include "Int_IP5305T.h"

/**
 * @brief  模拟按键触发 IP5305T 启动/唤醒
 * @details POWER_KEY(PB15) 拉低 100ms 再释放。
 *          IP5305T 检测到低电平脉冲 >50ms 即视为按键事件，会重新开启输出。
 *
 *          注意: 此操作只用于"唤醒"而非"开关机切换"。
 *          若脉冲宽度精准控制，IP5305T 不会误判为开关机。
 */
void Int_IP5305T_start(void)
{
    /* 拉低 POWER_KEY，模拟按键按下 */
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_RESET);
    /* 保持 100ms，确保 IP5305T 检测到按键事件 */
    vTaskDelay(100);
    /* 释放 POWER_KEY */
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_SET);
}
