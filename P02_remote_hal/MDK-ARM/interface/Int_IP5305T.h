/**
 * @file    Int_IP5305T.h
 * @brief   IP5305T 电源管理芯片接口
 * @details 提供模拟按键唤醒功能，防止 IP5305T 在无操作时自动关机。
 */

#ifndef __INT_IP5305T_H__
#define __INT_IP5305T_H__

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

/**
 * @brief  模拟按键触发 IP5305T 启动
 * @details IP5305T 检测到 POWER_KEY 引脚低电平 >50ms 会被视为按键按下。
 *          此处拉低 100ms 后释放，确保触发唤醒但不触发开关机切换。
 */
void Int_IP5305T_start(void);

#endif /* __INT_IP5305T_H__ */
