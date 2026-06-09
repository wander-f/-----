/**
 * @file    Int_motor.h
 * @brief   Motor PWM control interface
 * @details Provides motor structure definition and PWM drive functions.
 *          Each motor is driven by a timer PWM channel with speed range 0~1000.
 */

#ifndef __INT_MOTOR_H__
#define __INT_MOTOR_H__

#include "tim.h"
#include "Com_debug.h"

/**
 * @brief Motor descriptor structure
 * 
 * Maps a physical motor to its timer resource and desired speed.
 * speed range: 0 (stop) ~ 1000 (full throttle)
 */
typedef struct
{
    TIM_HandleTypeDef *timer_handle;   /**< Timer handle for PWM generation */
    uint16_t           channel;         /**< Timer PWM output channel */
    int16_t            speed;           /**< Target speed value (0~1000) */
} Motor_Struct;

/**
 * @brief  Start PWM output for a motor
 * @details Sets compare value to 0 before enabling PWM to prevent 
 *          unintended full-speed spin at startup.
 * @param motor Pointer to motor descriptor
 */
void Int_motor_start(Motor_Struct *motor);

/**
 * @brief  Set motor speed by updating PWM compare value
 * @details Writes motor->speed directly to the timer CCR register.
 *          Hardware automatically updates PWM duty cycle.
 * @param motor Pointer to motor descriptor (speed field must be preset)
 */
void Int_motor_set_speed(Motor_Struct *motor);

#endif /* __INT_MOTOR_H__ */
