/**
 * @file    Com_filter.h
 * @brief   Digital filter algorithms interface
 * @details Provides 1st-order low-pass (IIR) and Kalman filter implementations
 *          for smoothing noisy sensor measurements.
 */

#ifndef __COMMON_FILTER_H
#define __COMMON_FILTER_H

#include "Com_debug.h"

/**
 * @brief Kalman filter state structure
 * 
 * Implements a 1-D Kalman filter for real-time sensor noise reduction.
 * Tracks estimation error covariance and optimal Kalman gain dynamically.
 */
typedef struct
{
    float LastP;     /**< Previous estimation error covariance */
    float Now_P;     /**< Current estimation error covariance */
    float out;       /**< Filter output (estimated state) */
    float Kg;        /**< Kalman gain - balances prediction vs measurement */
    float Q;         /**< Process noise covariance (model uncertainty) */
    float R;         /**< Measurement noise covariance (sensor noise) */
} KalmanFilter_Struct;

/** @brief Three Kalman filter instances for X/Y/Z axes */
extern KalmanFilter_Struct kfs[3];

/**
 * @brief  1st-order low-pass filter (IIR exponential weighted moving average)
 * @details Formula: output = alpha * new_value + (1-alpha) * previous_output
 *          A smaller alpha produces stronger smoothing at the cost of slower response.
 * @param new_value           Current sample value
 * @param previous_filtered   Previous filter output value
 * @return Filtered output value
 */
int16_t Common_Filter_LowPass(int16_t new_value, int16_t previous_filtered);

/**
 * @brief  1-D Kalman filter for a single measurement variable
 * @details Implements the standard predict-update cycle:
 *          Predict: P = P + Q
 *          Update:  Kg = P / (P + R), out = out + Kg * (measurement - out), P = (1-Kg) * P
 * @param kf     Pointer to Kalman filter state structure
 * @param input  Current measurement value
 * @return Filtered estimate
 */
double Common_Filter_KalmanFilter(KalmanFilter_Struct *kf, double input);

#endif /* __COMMON_FILTER_H */
