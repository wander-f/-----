/**
 * @file    Inf_font.h
 * @brief   OLED 字库字模声明
 * @details 声明 ASCII 和中文点阵字库的外部常量，供 OLED 驱动引用。
 */

#ifndef __INF_FONT_H__
#define __INF_FONT_H__

/* ======================== ASCII 字库 ======================== */

/** @brief 12×6 ASCII 字库 (95 个字符，每个 12 字节) */
extern const unsigned char oled_asc2_1206[95][12];

/** @brief 16×8 ASCII 字库 (95 个字符，每个 16 字节) */
extern const unsigned char oled_asc2_1608[95][16];

/* ======================== 中文 / 图标字库 ======================== */

/** @brief 16×16 中文字库和图标 (每字 12 字节，2 个 6 字节半字) */
extern const unsigned char oled_CH_1616[][12];

#endif /* __INF_FONT_H__ */
