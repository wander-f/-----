/**
 * @file    Com_tool.h
 * @brief   Common utility functions interface
 * @details Provides basic numerical operations like value clamping.
 */

#ifndef __COM_TOOL_H__
#define __COM_TOOL_H__

#include "main.h"

/**
 * @brief  Clamp a value within [min, max] range
 * @param value  Input value
 * @param min    Lower bound
 * @param max    Upper bound
 * @return Value clamped within [min, max]
 */
int16_t Com_limit(int16_t value, int16_t min, int16_t max);

#endif /* __COM_TOOL_H__ */
