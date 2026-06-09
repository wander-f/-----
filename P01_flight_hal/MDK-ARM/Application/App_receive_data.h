/**
 * @file    App_receive_data.h
 * @brief   Remote data reception and processing interface
 * @details Frame format: header(3B) + 4 channels(8B) + shutdown(1B) + fix_height(1B) + checksum(4B) = 17B
 *          Header: "sgg" identifies remote controller data frames.
 *          Checksum: 32-bit cumulative sum over first 13 bytes.
 */

#ifndef __APP_RECEIVE_DATA__
#define __APP_RECEIVE_DATA__

#include "Int_SI24R1.h"
#include "Com_config.h"
#include "Int_VL53L1X.h"

/** @brief Frame header bytes identifying remote controller data */
#define FRAME_HEAD_CHECK_1 's'
#define FRAME_HEAD_CHECK_2 'g'
#define FRAME_HEAD_CHECK_3 'g'

/** @brief Consecutive receive failures before declaring disconnect */
#define MAX_RETRY_TIMES 10

/**
 * @brief  Receive and parse remote control data
 * @details Receives 17 bytes via SI24R1, validates frame header and 32-bit 
 *          cumulative checksum, then extracts channel data into remote_data.
 * @return 0=validation passed, 1=no data received or validation failed
 */
uint8_t App_receive_data(void);

/**
 * @brief  Update remote connection state based on receive result
 * @param res  Return value from App_receive_data()
 */
void App_process_connect_state(uint8_t res);

/**
 * @brief  Run flight state machine transitions
 * @details Handles IDLE->NORMAL (unlock), NORMAL->FIX_HEIGHT, 
 *          NORMAL->FAIL (disconnect), and FAIL recovery.
 */
void App_process_flight_state(void);

#endif /* __APP_RECEIVE_DATA__ */
