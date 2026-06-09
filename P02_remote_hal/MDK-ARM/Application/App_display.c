/**
 * @file    App_display.c
 * @brief   Remote controller OLED display implementation
 * @details Renders Chinese characters and ASCII text on a 128x64 OLED.
 *          Bar charts use 12 predefined "progress bar" glyphs for visualization.
 *          Each channel maps to two 12px-wide bar segments (24px total width).
 */

#include "App_display.h"

extern Remote_Data remote_data;
extern uint8_t post_buff[TX_PLOAD_WIDTH];

/** @brief Maximum bar chart ticks (glyphs) */
#define BAR_MAX_TICKS       12
/** @brief Value-to-bar conversion divisor: 500/12=42, maps full range to 12 ticks */
#define VALUE_TO_BAR_DIVISOR    41

/**
 * @brief  Render a two-segment bar chart for a channel value
 * @details Splits 0~1000 range: 0-500 fills first segment partially,
 *          501-1000 fills first segment fully + second segment partially.
 *          This provides symmetric visual representation around center (500).
 * @param segment1_x  First bar segment X coordinate
 * @param segment2_x  Second bar segment X coordinate
 * @param y           Y coordinate (row)
 * @param value       Channel value to display (0~1000)
 */
static void render_bar(uint8_t segment1_x, uint8_t segment2_x, uint8_t y, int16_t value)
{
    if (value > 500)
    {
        /* Positive deviation: fill first bar fully, second bar partially */
        uint8_t ticks = (value - 500) / VALUE_TO_BAR_DIVISOR;
        OLED_Show_CH(segment1_x, y, BAR_MAX_TICKS, 12, 1);
        OLED_Show_CH(segment2_x, y, ticks, 12, 1);
    }
    else
    {
        /* Center or negative deviation: fill only first bar segment */
        uint8_t ticks = value / VALUE_TO_BAR_DIVISOR;
        OLED_Show_CH(segment1_x, y, ticks, 12, 1);
        OLED_Show_CH(segment2_x, y, 0, 12, 1);
    }
}

void App_display_init(void)
{
    OLED_Init();
}

void App_display_show(void)
{
    /* === Row 1: Title "…–πËπ»«∂»Î Ω" === */
    for (uint8_t i = 0; i < 6; i++)
    {
        OLED_Show_CH(LINE1_BEGIN + 12 * i, Y0, i, 12, 1);
    }

    /* === Row 2: Channel number + battery voltage === */
    uint8_t channel_str[4] = {0};
    sprintf((char *)channel_str, "%03d", CHANNEL);
    OLED_ShowString(LINE2_BEGIN, Y1, channel_str, 12, 1);

    OLED_ShowString(VOLTAGE_LABEL_X, Y1, "V:  ", 12, 1);
    OLED_ShowString(VOLTAGE_VALUE_X, Y1, post_buff, 12, 1);

    /* === Row 3: THR + ROL bar charts === */
    OLED_ShowString(LINE3_BEGIN, Y2, "THR:", 12, 1);
    render_bar(THR_BAR1_X, THR_BAR2_X, Y2, remote_data.thr);

    OLED_ShowString(LINE3_BEGIN2, Y2, "ROL:", 12, 1);
    render_bar(ROL_BAR1_X, ROL_BAR2_X, Y2, remote_data.rol);

    /* === Row 4: YAW + PIT bar charts === */
    OLED_ShowString(LINE4_BEGIN, Y3, "YAW:", 12, 1);
    render_bar(YAW_BAR1_X, YAW_BAR2_X, Y3, remote_data.yaw);

    OLED_ShowString(LINE4_BEGIN2, Y3, "PIT:", 12, 1);
    render_bar(PIT_BAR1_X, PIT_BAR2_X, Y3, remote_data.pit);

    /* Flush display buffer to OLED hardware */
    OLED_Refresh_Gram();
}
