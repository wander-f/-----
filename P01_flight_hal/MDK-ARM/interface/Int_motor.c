/**
 * @file    Int_motor.c
 * @brief   Motor PWM control implementation
 * @details Timer PWM outputs drive four coreless/brushless motors.
 *          Speed range 0~1000 maps directly to timer CCR value (ARR=1000).
 */

#include "Int_motor.h"

void Int_motor_start(Motor_Struct *motor)
{
    /*
     * Set compare to 0 BEFORE starting PWM to prevent brief full-speed spike.
     * If PWM starts with uninitialized CCR, the output may be at max duty cycle.
     */
    __HAL_TIM_SET_COMPARE(motor->timer_handle, motor->channel, 0);
    HAL_TIM_PWM_Start(motor->timer_handle, motor->channel);
}

void Int_motor_set_speed(Motor_Struct *motor)
{
    if (motor->speed > 1000)
    {
        debug_printf("Motor speed exceeds maximum (1000): %d\r\n", motor->speed);
        return;
    }

    /* Write speed to timer CCR; hardware updates PWM duty cycle automatically */
    __HAL_TIM_SET_COMPARE(motor->timer_handle, motor->channel, motor->speed);
}
