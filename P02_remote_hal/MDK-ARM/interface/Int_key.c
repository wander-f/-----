/**
 * @file    Int_key.c
 * @brief   按键扫描实现
 * @details 实现统一的按键检测流程：消抖(5ms) → 等待释放 → 返回按键类型。
 *          右上按键额外支持长按检测，通过 vTaskGetTickCount 计算按下持续时间。
 *          所有按键均配置为上拉输入，按下为低电平。
 */

#include "Int_key.h"

/* ======================== 按键检测参数 ======================== */

/** @brief 消抖延迟时间 (ms) */
#define DEBOUNCE_DELAY_MS       5
/** @brief 等待释放时的轮询间隔 (ms) */
#define POLL_INTERVAL_MS        1
/** @brief 长按判定阈值 (ms) */
#define LONG_PRESS_THRESHOLD_MS 1000

/* ======================== 按键信息映射表 ======================== */

/**
 * @brief 单个按键的描述
 */
typedef struct
{
    GPIO_TypeDef *port;     /*!< GPIO 端口 */
    uint16_t      pin;      /*!< GPIO 引脚 */
    Key_type      click;    /*!< 短按返回的按键类型 */
    Key_type      long_press; /*!< 长按返回的按键类型（KEY_NONE 表示不支持长按） */
} Key_Entry;

/*
 * 按键映射表（按优先级排列，先声明先检测）。
 * 每个按键都经过消抖和等待释放流程。
 * 右上按键(KEY_RIGHT_X)支持长按 >1s 触发 KEY_RIGHT_X_LONG。
 */
static const Key_Entry key_map[] = {
    {KEY_UP_GPIO_Port,      KEY_UP_Pin,        KEY_UP,         KEY_NONE},
    {KEY_DOWN_GPIO_Port,    KEY_DOWN_Pin,      KEY_DOWN,       KEY_NONE},
    {KEY_LEFT_GPIO_Port,    KEY_LEFT_Pin,      KEY_LEFT,       KEY_NONE},
    {KEY_RIGHT_GPIO_Port,   KEY_RIGHT_Pin,     KEY_RIGHT,      KEY_NONE},
    {KEY_LEFT_X_GPIO_Port,  KEY_LEFT_X_Pin,    KEY_LEFT_X,     KEY_NONE},
    {KEY_RIGHT_X_GPIO_Port, KEY_RIGHT_X_Pin,   KEY_RIGHT_X,    KEY_RIGHT_X_LONG},
};

/** @brief 按键映射表条目数 */
#define KEY_MAP_COUNT (sizeof(key_map) / sizeof(key_map[0]))

/* ======================== 内部辅助函数 ======================== */

/**
 * @brief  读指定 GPIO 引脚的电平状态
 * @param port  GPIO 端口
 * @param pin   GPIO 引脚
 * @return uint8_t  0=低电平(按下), 1=高电平(释放)
 */
static uint8_t read_pin_level(GPIO_TypeDef *port, uint16_t pin)
{
    return (uint8_t)HAL_GPIO_ReadPin(port, pin);
}

/**
 * @brief  消抖并等待按键释放
 * @details 先延时 5ms 消除机械抖动，再次确认按键仍为按下状态后，
 *          循环轮询等待按键释放。释放后函数返回。
 * @param port  GPIO 端口
 * @param pin   GPIO 引脚
 * @return uint8_t  1 = 消抖通过（按键确实被按下），0 = 消抖失败（抖动误触）
 */
static uint8_t debounce_and_wait_release(GPIO_TypeDef *port, uint16_t pin)
{
    /*
     * 首次检测到低电平后，先等待 5ms 避开机械触点的抖动窗口，
     * 避免按键弹跳导致的误触发。
     */
    vTaskDelay(DEBOUNCE_DELAY_MS);

    /* 消抖后再次确认电平状态 */
    if (read_pin_level(port, pin) != GPIO_PIN_RESET)
    {
        return 0; /* 抖动误触，不是真实按键 */
    }

    /*
     * 等待按键释放：人按下的时间通常 >50ms，如果不等待释放就返回，
     * 则下次调用时会再次检测到同一个按键，导致重复触发。
     */
    while (read_pin_level(port, pin) == GPIO_PIN_RESET)
    {
        /* vTaskDelay(1) 让出 CPU 给其他任务，避免忙等 */
        vTaskDelay(POLL_INTERVAL_MS);
    }

    return 1;
}

/**
 * @brief  检测右上按键的短按/长按
 * @details 消抖后在等待释放的同时记录按下持续时间。
 *          若按键持续时间 >1s 则判为长按，否则判为短按。
 * @param click_type   短按类型
 * @param long_type    长按类型
 * @return Key_type  短按或长按对应的按键类型
 */
static Key_type detect_click_or_long_press(Key_type click_type, Key_type long_type)
{
    /*
     * 记录按下起始的系统 tick，用于后续计算按下时长。
     * tick 分辨率为 1ms (FreeRTOS configTICK_RATE_HZ = 1000)。
     */
    TickType_t press_start = xTaskGetTickCount();

    /* 消抖处理 */
    vTaskDelay(DEBOUNCE_DELAY_MS);

    if (read_pin_level(KEY_RIGHT_X_GPIO_Port, KEY_RIGHT_X_Pin) != GPIO_PIN_RESET)
    {
        return KEY_NONE; /* 抖动误触 */
    }

    /* 等待释放，同时持续检测是否达到长按阈值 */
    while (read_pin_level(KEY_RIGHT_X_GPIO_Port, KEY_RIGHT_X_Pin) == GPIO_PIN_RESET)
    {
        vTaskDelay(POLL_INTERVAL_MS);
    }

    TickType_t press_end = xTaskGetTickCount();

    /* 根据按下持续时间区分短按和长按 */
    if ((press_end - press_start) > LONG_PRESS_THRESHOLD_MS)
    {
        return long_type;   /* 长按: 触发校准 */
    }
    else
    {
        return click_type;  /* 短按: 触发定高切换 */
    }
}

/* ======================== 公共接口 ======================== */

/**
 * @brief  轮询检测所有按键，返回最先检测到的按键类型
 * @details 按 key_map 顺序依次检测，一旦检测到有效按键立即返回。
 *          通常每秒调用约 50 次(20ms 周期)，足以覆盖人手的按键速度。
 * @return Key_type  当前按下的按键类型
 */
Key_type Int_key_get(void)
{
    for (uint8_t i = 0; i < KEY_MAP_COUNT; i++)
    {
        if (read_pin_level(key_map[i].port, key_map[i].pin) == GPIO_PIN_RESET)
        {
            /*
             * 右上按键(KEY_RIGHT_X)需要区分短按和长按，
             * 其余按键仅需消抖检测。
             */
            if (key_map[i].long_press != KEY_NONE)
            {
                return detect_click_or_long_press(
                    key_map[i].click, key_map[i].long_press);
            }
            else
            {
                if (debounce_and_wait_release(key_map[i].port, key_map[i].pin))
                {
                    return key_map[i].click;
                }
            }
        }
    }

    return KEY_NONE;
}
