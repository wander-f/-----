/**
 * @file    Com_debug.h
 * @brief   Debug logging interface (remote controller)
 * @details Provides file:line annotated debug_printf macro.
 *          Controlled by DEBUG_LOG_ENABLE. Zero overhead when disabled.
 *          Uses USART1 for output.
 */

#ifndef __COM_DEBUG_H__
#define __COM_DEBUG_H__

#include "usart.h"
#include "stdio.h"
#include <string.h>

#define DEBUG_LOG_ENABLE 1

#ifdef DEBUG_LOG_ENABLE

#define __FILE_NAME__ (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)
#define __FILE_NAME   (strrchr(__FILE_NAME__, '/') ? strrchr(__FILE_NAME__, '/') + 1 : __FILE_NAME__)

#define debug_printf(format, ...) \
    printf("[%s:%d]  " format, __FILE_NAME, __LINE__, ##__VA_ARGS__)

#else

#define debug_printf(format, ...)

#endif /* DEBUG_LOG_ENABLE */

#endif /* __COM_DEBUG_H__ */
