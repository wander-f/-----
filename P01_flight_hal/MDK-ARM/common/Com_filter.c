/**
 * @file    Com_filter.c
 * @brief   Digital filter implementation
 * @details Implements 1st-order low-pass (IIR) and Kalman filters for 
 *          real-time sensor noise reduction in flight control loop.
 */

#include "Com_filter.h"

/**
 * @brief Low-pass filter coefficient.
 * Smaller alpha = stronger smoothing but slower response.
 * 0.15 is a good balance for gyroscope noise filtering at 166Hz.
 */
#define ALPHA 0.15

int16_t Common_Filter_LowPass(int16_t new_value, int16_t previous_filtered)
{
    /*
     * IIR low-pass filter: output = alpha * input + (1-alpha) * previous_output
     * This is a single-pole exponential moving average filter.
     */
    return (int16_t)(ALPHA * new_value + (1.0f - ALPHA) * previous_filtered);
}

/*
 * Kalman filter references:
 * https://www.mwrf.net/tech/basic/2023/30081.html
 * https://www.kalmanfilter.net/CN/default_cn.aspx
 */

KalmanFilter_Struct kfs[3] = {
    {0.02, 0, 0, 0, 0.001, 0.543},
    {0.02, 0, 0, 0, 0.001, 0.543},
    {0.02, 0, 0, 0, 0.001, 0.543}
};

double Common_Filter_KalmanFilter(KalmanFilter_Struct *kf, double input)
{
    /*
     * 1-D Kalman filter predict-update cycle:
     * 
     * Predict:  P(k|k-1) = P(k-1|k-1) + Q
     * Update:   Kg = P / (P + R)
     *           out = out + Kg * (measurement - out)
     *           P(k|k) = (1 - Kg) * P
     * 
     * Q (process noise) and R (measurement noise) are tuned constants.
     * The filter adaptively weights prediction vs measurement based on Kg.
     */
    kf->Now_P = kf->LastP + kf->Q;
    kf->Kg    = kf->Now_P / (kf->Now_P + kf->R);
    kf->out   = kf->out + kf->Kg * (input - kf->out);
    kf->LastP = (1.0f - kf->Kg) * kf->Now_P;

    return kf->out;
}
