/**
 * @file    Int_key.h
 * @brief   按键扫描接口
 * @details 定义按键类型枚举，提供带消抖和长按检测的按键读取函数。
 *
 * 按键引脚映射 (GPIOB, 上拉输入, 低电平触发):
 *   PB2  → KEY_LEFT_X   (左上)
 *   PB10 → KEY_RIGHT_X  (右上, 长按>1s 为 KEY_RIGHT_X_LONG)
 *   PB11 → KEY_UP
 *   PB12 → KEY_RIGHT
 *   PB13 → KEY_LEFT
 *   PB14 → KEY_DOWN
 */

#ifndef __INT_KEY_H__
#define __INT_KEY_H__

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

/**
 * @brief 按键类型枚举
 */
typedef enum
{
    KEY_NONE = 0,          /*!< 无按键按下 */
    KEY_UP,                /*!< 上方向键 */
    KEY_DOWN,              /*!< 下方向键 */
    KEY_LEFT,              /*!< 左方向键 */
    KEY_RIGHT,             /*!< 右方向键 */
    KEY_LEFT_X,            /*!< 左上功能键 */
    KEY_RIGHT_X,           /*!< 右上功能键（短按） */
    KEY_RIGHT_X_LONG,      /*!< 右上功能键（长按 >1s） */
} Key_type;

/**
 * @brief  检测按键并返回按键类型
 * @details 内部包含 5ms 消抖和等待释放逻辑。
 *          右上按键(KEY_RIGHT_X)支持长按检测(>1s)。
 * @return Key_type  当前按下的按键类型，无按键时返回 KEY_NONE
 */
Key_type Int_key_get(void);

#endif /* __INT_KEY_H__ */
