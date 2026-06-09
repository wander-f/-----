/**
 * @file    Com_debug.c
 * @brief   Debug logging implementation
 * @details Redirects C library printf output to USART2 hardware.
 *          Implements fputc() which is the low-level character output 
 *          function called by printf() internally.
 */

#include "Com_debug.h"

/**
 * @brief  Redirect printf character output to USART2
 * @details Called by libc printf for each output character.
 *          Uses HAL UART blocking transmit for simplicity.
 * @param ch Character to transmit
 * @param f  File stream pointer (STDOUT, ignored)
 * @return The transmitted character
 */
int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, 1000);
    return ch;
}
