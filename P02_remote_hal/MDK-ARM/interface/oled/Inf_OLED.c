/**
 * @file    Inf_OLED.c
 * @brief   OLED 显示驱动实现 (软件 SPI)
 * @details 使用 GPIO 模拟 SPI 协议的显存映射驱动。
 *          先写入显存缓冲区 OLED_GRAM，再通过 OLED_Refresh_Gram()
 *          一次性刷入 OLED 硬件，避免逐点刷新造成的闪烁。
 */

#include "Inf_OLED.h"
#include "Inf_font.h"

/* ======================== 显存缓冲区 ======================== */

/** @brief 显存缓冲区 [128列 × 8页]，每页 8 行 */
uint8_t OLED_GRAM[128][8];

/* ======================== 公共接口 ======================== */

/**
 * @brief  将显存缓冲区全量刷入 OLED
 * @details 按页(0~7)依次发送，每页从列 0 到列 127。
 *          这是批量更新方式，比逐点刷写高效。
 */
void OLED_Refresh_Gram(void)
{
    for (uint8_t page = 0; page < 8; page++)
    {
        /* 设置页地址 (0xb0 + page) */
        OLED_WR_Byte(0xb0 + page, OLED_CMD);
        /* 设置列地址低字节 */
        OLED_WR_Byte(0x00, OLED_CMD);
        /* 设置列地址高字节 */
        OLED_WR_Byte(0x10, OLED_CMD);

        /* 连续发送整页 128 字节数据 */
        for (uint8_t col = 0; col < 128; col++)
        {
            OLED_WR_Byte(OLED_GRAM[col][page], OLED_DATA);
        }
    }
}

/**
 * @brief  通过软件 SPI 向 OLED 写入一个字节
 * @param dat  数据字节
 * @param cmd  0=命令, 1=数据 → 控制 DC 引脚电平
 */
void OLED_WR_Byte(uint8_t dat, uint8_t cmd)
{
    /* 设置 DC 引脚: 命令模式或数据模式 */
    if (cmd)
        OLED_DC_Set();
    else
        OLED_DC_Clr();

    OLED_CS_Clr(); /* 选中 OLED */

    /*
     * 模拟 SPI 时序: MSB 优先，在 SCLK 上升沿数据被锁存。
     * 每次发送一个 bit 时，先拉低时钟，设置数据线，再拉高时钟。
     */
    for (uint8_t i = 0; i < 8; i++)
    {
        OLED_SCLK_Clr();

        if (dat & 0x80)
            OLED_SDIN_Set();
        else
            OLED_SDIN_Clr();

        OLED_SCLK_Set();
        dat <<= 1; /* 左移准备下一个 bit */
    }

    OLED_CS_Set(); /* 释放片选 */
    OLED_DC_Set(); /* 恢复 DC 为默认高电平 */
}

/**
 * @brief  开启 OLED 显示
 */
void OLED_Display_On(void)
{
    OLED_WR_Byte(0x8D, OLED_CMD); /* 设置 DCDC 命令 */
    OLED_WR_Byte(0x14, OLED_CMD); /* DCDC 开启 */
    OLED_WR_Byte(0xAF, OLED_CMD); /* 显示开启 */
}

/**
 * @brief  关闭 OLED 显示
 */
void OLED_Display_Off(void)
{
    OLED_WR_Byte(0x8D, OLED_CMD); /* 设置 DCDC 命令 */
    OLED_WR_Byte(0x10, OLED_CMD); /* DCDC 关闭 */
    OLED_WR_Byte(0xAE, OLED_CMD); /* 显示关闭 */
}

/**
 * @brief  清空显存并立即刷新 (全黑屏)
 */
void OLED_Clear(void)
{
    for (uint8_t page = 0; page < 8; page++)
    {
        for (uint8_t col = 0; col < 128; col++)
        {
            OLED_GRAM[col][page] = 0x00;
        }
    }
    OLED_Refresh_Gram();
}

/**
 * @brief  在指定坐标画点
 * @param x  列 (0~127)
 * @param y  行 (0~63)
 * @param t  1=点亮, 0=擦除
 */
void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t)
{
    if (x > 127 || y > 63) return;

    /*
     * 显存布局: 每页 8 行，共 8 页。
     * pos = 7 - y/8 计算页号(从第7页倒排)
     * bx  = y%8     计算页内行偏移
     */
    uint8_t page = 7 - y / 8;
    uint8_t bit_in_page = y % 8;
    uint8_t mask = (uint8_t)(1 << (7 - bit_in_page));

    if (t)
        OLED_GRAM[x][page] |= mask;    /* 置位 */
    else
        OLED_GRAM[x][page] &= ~mask;   /* 清零 */
}

/**
 * @brief  在指定位置显示一个 ASCII 字符
 * @param x    列坐标
 * @param y    行坐标
 * @param chr  字符 (ASCII 码)
 * @param size 字体宽: 12 或 16
 * @param mode 0=反白, 1=正常
 */
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode)
{
    uint8_t y_start = y;
    chr -= ' '; /* 字库偏移: 空格(0x20)映射到索引0 */

    for (uint8_t col = 0; col < size; col++)
    {
        /*
         * 根据字体大小选择字库:
         * size=12 → oled_asc2_1206 (12×6)
         * size=16 → oled_asc2_1608 (16×8)
         */
        uint8_t font_data;
        if (size == 12)
            font_data = oled_asc2_1206[chr][col];
        else
            font_data = oled_asc2_1608[chr][col];

        /* 逐位绘制，MSB 在上 */
        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (font_data & 0x80)
                OLED_DrawPoint(x, y, mode);
            else
                OLED_DrawPoint(x, y, !mode);

            font_data <<= 1;
            y++;

            /* 到达当前列的高度上限，换列 */
            if ((y - y_start) == size)
            {
                y = y_start;
                x++;
                break;
            }
        }
    }
}

/**
 * @brief  显示半字 (6 字节点阵，下半部分)
 */
void OLED_ShowCH(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode)
{
    uint8_t y_start = y;

    for (uint8_t col = 0; col < size; col++)
    {
        uint8_t font_data = oled_CH_1616[chr][col];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (font_data & 0x80)
                OLED_DrawPoint(x, y, mode);
            else
                OLED_DrawPoint(x, y, !mode);

            font_data <<= 1;
            y++;

            if ((y - y_start) == size)
            {
                y = y_start;
                x++;
                break;
            }
        }
    }
}

/**
 * @brief  显示一个完整汉字 (两个 6 字节半字组合)
 * @note   中文字库中每个字由两个 6 字节半字(左半和右半)构成。
 *         chr 索引从 0 开始: 0=尚,1=硅,2=谷,3=嵌,4=入,5=式
 */
void OLED_Show_CH(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode)
{
    /* 左半部分 */
    OLED_ShowCH(x, y, chr * 2, size, 1);
    /* 右半部分: 偏移 size/2 = 6px */
    OLED_ShowCH(x + size / 2, y, chr * 2 + 1, size, 1);
}

/**
 * @brief  显示字符串 (自动换行)
 * @param x    列坐标
 * @param y    行坐标
 * @param p    字符串指针
 * @param size 字体大小
 * @param mode 0=反白, 1=正常
 */
void OLED_ShowString(uint8_t x, uint8_t y, const uint8_t *p, uint8_t size, uint8_t mode)
{
    /*
     * 最大边界: 列 122, 行 58 (128×64 减去边距)
     * 超出时自动换行
     */
    #define MAX_CHAR_POS_X  122
    #define MAX_CHAR_POS_Y  58

    while (*p != '\0')
    {
        if (x > MAX_CHAR_POS_X)
        {
            /* 换行: 回列首，下移 16 行 */
            x = 0;
            y += 16;
        }
        if (y > MAX_CHAR_POS_Y)
        {
            /* 超出底部则回原点 */
            y = 0;
            x = 0;
        }

        OLED_ShowChar(x, y, *p, size, mode);
        x += 8; /* 字符宽度 8px */
        p++;
    }
}

/**
 * @brief  OLED 初始化序列
 * @details 按 SSD1306 数据手册初始化流程:
 *          复位 → 关闭显示 → 设置参数 → 清屏 → 开启显示
 */
void OLED_Init(void)
{
    /*
     * 重新初始化 OLED 引脚的 GPIO 为推挽输出。
     * 这是必要的，因为如果系统在之前配置过这些引脚的其他功能，
     * HAL 库不会自动切换模式。
     */
    GPIO_InitTypeDef gpio_init = {0};

    /* 配置 PA4(CS), PA5(SCLK), PA7(SDIN) */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4 | GPIO_PIN_7, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    gpio_init.Pin   = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_7;
    gpio_init.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init.Pull  = GPIO_NOPULL;
    gpio_init.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio_init);

    /* 配置 PB0(RST), PB1(DC) */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0 | GPIO_PIN_1, GPIO_PIN_SET);
    gpio_init.Pin   = GPIO_PIN_0 | GPIO_PIN_1;
    HAL_GPIO_Init(GPIOB, &gpio_init);

    /* 硬件复位: 低电平 ≥100μs */
    OLED_RST_Clr();
    HAL_Delay(100);
    OLED_RST_Set();

    /* SSD1306 初始化配置序列 */
    OLED_WR_Byte(0xAE, OLED_CMD); /* 关闭显示 */
    OLED_WR_Byte(0x00, OLED_CMD); /* 设置列地址低字节 */
    OLED_WR_Byte(0x10, OLED_CMD); /* 设置列地址高字节 */
    OLED_WR_Byte(0x40, OLED_CMD); /* 设置起始行 */
    OLED_WR_Byte(0x81, OLED_CMD); /* 对比度控制 */
    OLED_WR_Byte(0xCF, OLED_CMD); /* 对比度值 */
    OLED_WR_Byte(0xA1, OLED_CMD); /* 列段重映射 (正常) */
    OLED_WR_Byte(0xC0, OLED_CMD); /* COM 扫描方向 (正常) */
    OLED_WR_Byte(0xA6, OLED_CMD); /* 正常显示 (非反相) */
    OLED_WR_Byte(0xA8, OLED_CMD); /* 多路复用比率 */
    OLED_WR_Byte(0x3F, OLED_CMD); /* 1/64 duty */
    OLED_WR_Byte(0xD3, OLED_CMD); /* 显示偏移 */
    OLED_WR_Byte(0x00, OLED_CMD); /* 不偏移 */
    OLED_WR_Byte(0xD5, OLED_CMD); /* 时钟分频/振荡频率 */
    OLED_WR_Byte(0x80, OLED_CMD); /* 100 Frames/Sec */
    OLED_WR_Byte(0xD9, OLED_CMD); /* 预充电周期 */
    OLED_WR_Byte(0xF1, OLED_CMD); /* 预充电 15 时钟, 放电 1 时钟 */
    OLED_WR_Byte(0xDA, OLED_CMD); /* COM 引脚硬件配置 */
    OLED_WR_Byte(0x12, OLED_CMD); /* 交替 COM 引脚配置 */
    OLED_WR_Byte(0xDB, OLED_CMD); /* VCOMH 电压 */
    OLED_WR_Byte(0x30, OLED_CMD); /* VCOMH 电平 */
    OLED_WR_Byte(0x20, OLED_CMD); /* 页寻址模式 */
    OLED_WR_Byte(0x02, OLED_CMD); /* 页寻址 */
    OLED_WR_Byte(0x8D, OLED_CMD); /* 电荷泵 */
    OLED_WR_Byte(0x14, OLED_CMD); /* 电荷泵使能 */

    OLED_Clear();           /* 清屏 */
    OLED_WR_Byte(0xAF, OLED_CMD); /* 开启显示 */
}
