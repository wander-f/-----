/**
 * @file    Com_pid.h
 * @brief   PID controller interface
 * @details Provides single-loop and cascaded (outer+inner loop) PID computation.
 *          PID_PERIOD defines the sampling period used in derivative term scaling.
 */

#ifndef __COM_PID__
#define __COM_PID__

#include "main.h"

/** @brief PID sampling period in seconds (6ms = flight control loop period) */
#define PID_PERIOD 0.006

/**
 * @brief PID controller state structure
 * 
 * Stores all PID parameters and runtime state for a single control loop.
 * The kp/ki/kd gains must be initialized before use. desire and measure 
 * should be set before each Calc call.
 */
typedef struct
{
    float kp;           /**< Proportional gain - larger = faster response */
    float ki;           /**< Integral gain - eliminates steady-state error (often 0 for drones) */
    float kd;           /**< Derivative gain - dampens overshoot and oscillations */
    float err;          /**< Current error (measure - desire) */
    float desire;       /**< Target/setpoint value */
    float measure;      /**< Current measured/feedback value */
    float last_err;     /**< Previous error value (for derivative calculation) */
    float integral;     /**< Accumulated integral term */
    float output;       /**< PID computed output */
} PID_Struct;

/**
 * @brief  Single-loop PID computation
 * @details Calculates: output = kp*err + ki*integral*PID_PERIOD + kd*derivative/PID_PERIOD
 * @param pid Pointer to PID structure (desire, measure must be preset)
 */
void Com_PID_Calc(PID_Struct *pid);

/**
 * @brief  Cascaded PID computation (outer + inner loop)
 * @details First computes outer PID output, then uses it as the setpoint 
 *          for the inner PID. Used for angle-rate cascaded control.
 * @param out_pid  Outer loop PID (e.g., angle controller)
 * @param in_pid   Inner loop PID (e.g., angular rate controller)
 */
void Com_PID_Calc_Chain(PID_Struct *out_pid, PID_Struct *in_pid);

/**
 * @brief  Clamp a value within [min, max] range
 * @param value      Input value
 * @param max_value  Upper bound
 * @param min_value  Lower bound
 * @return Clamped value within [min_value, max_value]
 */
int16_t Com_limit(int16_t value, int16_t max_value, int16_t min_value);

#endif /* __COM_PID__ */
