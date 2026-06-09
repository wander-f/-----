/**
 * @file    App_transmit_data.h
 * @brief   Remote data wireless transmission interface
 * @details Frame format: header(3B) + THR(2B) + YAW(2B) + PIT(2B) + ROL(2B)
 *          + shutdown(1B) + fix_height(1B) + checksum(4B) = 17B
 */

#ifndef __APP_TRANSMIT_DATA_H__
#define __APP_TRANSMIT_DATA_H__

#include "Int_SI24R1.h"
#include "App_process_data.h"
#include "FreeRTOS.h"
#include "task.h"

/** @brief Frame header bytes identifying remote controller data */
#define FRAME_HEAD_CHECK_1  's'
#define FRAME_HEAD_CHECK_2  'g'
#define FRAME_HEAD_CHECK_3  'g'

/** @brief Transmit buffer (17-byte data frame) */
extern uint8_t transmit_buff[TX_PLOAD_WIDTH];
/** @brief Receive buffer for return telemetry data */
extern uint8_t post_buff[TX_PLOAD_WIDTH];

/**
 * @brief  Pack and transmit remote control data
 * @details Builds a 17-byte frame from remote_data, transmits via SI24R1,
 *          then switches to RX mode to wait for return telemetry.
 *          Frame: [sgg][THR_H:L][YAW_H:L][PIT_H:L][ROL_H:L][shutdown][fix_height][CS32]
 */
void App_transmit_data(void);

#endif /* __APP_TRANSMIT_DATA_H__ */
