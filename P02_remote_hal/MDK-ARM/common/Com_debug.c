/**
 * @file    Com_debug.c
 * @brief   Debug logging implementation (remote controller)
 * @details Redirects printf output to USART1 via fputc.
 */

#include "Com_debug.h"

int fputc(int ch, FILE *f)
{
    (void)f;
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 1000);
    return ch;
}
