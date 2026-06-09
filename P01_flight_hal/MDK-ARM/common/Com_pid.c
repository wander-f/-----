/**
 * @file    Com_pid.c
 * @brief   PID controller implementation
 * @details Implements single-loop and cascaded (outer+inner) PID computation
 *          with position-form algorithm. Sampling period PID_PERIOD is used 
 *          for proper integral and derivative scaling.
 */

#include "Com_pid.h"

void Com_PID_Calc(PID_Struct *pid)
{
    /* Step 1: Calculate current error */
    pid->err = pid->measure - pid->desire;

    /* Step 2: Accumulate integral term */
    pid->integral += pid->err;

    /* Step 3: Initialize last_err on first call */
    if (pid->last_err == 0)
    {
        pid->last_err = pid->err;
    }

    /* Step 4: Calculate derivative (rate of error change) */
    float derivative = pid->err - pid->last_err;

    /*
     * Step 5: Compute PID output (position form).
     *   P: kp * err
     *   I: ki * integral * PID_PERIOD (scaled by sample time)
     *   D: kd * derivative / PID_PERIOD (scaled by sample time)
     */
    pid->output = pid->kp * pid->err 
                + (pid->ki * pid->integral * PID_PERIOD) 
                + (pid->kd * derivative / PID_PERIOD);

    /* Step 6: Save current error for next derivative calculation */
    pid->last_err = pid->err;
}

void Com_PID_Calc_Chain(PID_Struct *outer_pid, PID_Struct *inner_pid)
{
    /*
     * Cascaded PID: outer loop output becomes inner loop setpoint.
     * 
     * Example: angle control
     *   Outer: desired_angle vs measured_angle -> target_angular_rate
     *   Inner: target_angular_rate vs measured_angular_rate -> motor_command
     * 
     * This two-stage approach provides better disturbance rejection than a single PID.
     */
    Com_PID_Calc(outer_pid);
    inner_pid->desire = outer_pid->output;
    Com_PID_Calc(inner_pid);
}

int16_t Com_limit(int16_t value, int16_t max_value, int16_t min_value)
{
    if (value > max_value)
    {
        return max_value;
    }
    else if (value < min_value)
    {
        return min_value;
    }
    return value;
}
