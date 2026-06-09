/**
 * @file    Com_debug.h
 * @brief   Debug logging interface
 * @details Provides file-and-line annotated logging via debug_printf macro.
 *          Controlled by DEBUG_LOG_ENABLE: when disabled, all logging compiles 
 *          to zero-cost no-ops. Critical for flight debugging since serial 
 *          output (~1ms/10bytes @115200bps) impacts real-time control loops.
 */

#ifndef __COM_DEBUG_H__
#define __COM_DEBUG_H__

#include "usart.h"
#include "stdio.h"
#include "stdarg.h"
#include <string.h>

/**
 * @def DEBUG_LOG_ENABLE
 * @brief Log output master switch
 * @details Set to 1 to enable debug output, 0 to disable completely.
 *          Disable for flight operations to avoid timing interference.
 */
#define DEBUG_LOG_ENABLE 1

#ifdef DEBUG_LOG_ENABLE

/* 
 * Extract filename only from __FILE__ path.
 * strrchr searches backward for separator, supporting both Windows(\\) and Unix(/) paths.
 */
#define __FILE_NAME__ (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)
#define __FILE_NAME   (strrchr(__FILE_NAME__, '/') ? strrchr(__FILE_NAME__, '/') + 1 : __FILE_NAME__)

/**
 * @brief printf wrapper that prefixes file:line info automatically
 * @param format printf-style format string
 * @param ...    Variable arguments for format
 */
#define debug_printf(format, ...) \
    printf("[%s:%d]  " format, __FILE_NAME, __LINE__, ##__VA_ARGS__)

#else

/* Compile out all log calls when logging is disabled */
#define debug_printf(format, ...)

#endif /* DEBUG_LOG_ENABLE */

#endif /* __COM_DEBUG_H__ */
