/**
 * @file    App_transmit_data.c
 * @brief   Remote data wireless transmission implementation
 * @details Builds a 17-byte frame with header, channel data, command flags,
 *          and 32-bit cumulative checksum. Transmits via SI24R1 then waits
 *          for return telemetry data from the flight controller.
 */

#include "App_transmit_data.h"

/* ======================== Frame Field Offsets ======================== */

#define FRAME_HEAD_OFFSET_0     0
#define FRAME_HEAD_OFFSET_1     1
#define FRAME_HEAD_OFFSET_2     2
#define THR_HIGH_OFFSET         3
#define THR_LOW_OFFSET          4
#define YAW_HIGH_OFFSET         5
#define YAW_LOW_OFFSET          6
#define PIT_HIGH_OFFSET         7
#define PIT_LOW_OFFSET          8
#define ROL_HIGH_OFFSET         9
#define ROL_LOW_OFFSET          10
#define SHUTDOWN_OFFSET         11
#define FIX_HEIGHT_OFFSET       12
#define CHECKSUM_OFFSET         13

/** @brief Bytes covered by checksum (header + payload = 13 bytes) */
#define CHECKSUM_COVERED_BYTES  13
/** @brief Max polling loops waiting for return telemetry (~500ms) */
#define POST_RX_TIMEOUT_LOOPS   500

/* ======================== Global Buffers ======================== */

uint8_t transmit_buff[TX_PLOAD_WIDTH] = {0};
uint8_t post_buff[TX_PLOAD_WIDTH] = {0};

extern Remote_Data remote_data;

/* ======================== Internal Helpers ======================== */

static void build_frame_header(uint8_t *buffer)
{
    buffer[FRAME_HEAD_OFFSET_0] = FRAME_HEAD_CHECK_1;
    buffer[FRAME_HEAD_OFFSET_1] = FRAME_HEAD_CHECK_2;
    buffer[FRAME_HEAD_OFFSET_2] = FRAME_HEAD_CHECK_3;
}

static void pack_16bit_be(uint8_t *buffer, uint8_t offset, int16_t value)
{
    buffer[offset]     = (uint8_t)((uint16_t)value >> 8);
    buffer[offset + 1] = (uint8_t)((uint16_t)value & 0xFF);
}

static uint32_t calculate_checksum(const uint8_t *buffer, uint8_t length)
{
    uint32_t sum = 0;
    for (uint8_t i = 0; i < length; i++)
    {
        sum += buffer[i];
    }
    return sum;
}

static void pack_checksum_be(uint8_t *buffer, uint32_t sum)
{
    buffer[CHECKSUM_OFFSET]     = (uint8_t)(sum >> 24);
    buffer[CHECKSUM_OFFSET + 1] = (uint8_t)(sum >> 16);
    buffer[CHECKSUM_OFFSET + 2] = (uint8_t)(sum >> 8);
    buffer[CHECKSUM_OFFSET + 3] = (uint8_t)(sum & 0xFF);
}

/* ======================== Public Interface ======================== */

void App_transmit_data(void)
{
    /*
     * Frame structure (17 bytes total):
     *   [0-2]   : Header "sgg" - unique identifier for this remote
     *   [3-4]   : THR (big-endian 16-bit)
     *   [5-6]   : YAW (big-endian 16-bit)
     *   [7-8]   : PIT (big-endian 16-bit)
     *   [9-10]  : ROL (big-endian 16-bit)
     *   [11]    : Shutdown flag (edge-triggered)
     *   [12]    : Altitude hold toggle (edge-triggered)
     *   [13-16] : 32-bit cumulative checksum (big-endian)
     */

    /* Step 1: Write frame header */
    build_frame_header(transmit_buff);

    /* Step 2: Pack 4 channel values in big-endian byte order */
    pack_16bit_be(transmit_buff, THR_HIGH_OFFSET, remote_data.thr);
    pack_16bit_be(transmit_buff, YAW_HIGH_OFFSET, remote_data.yaw);
    pack_16bit_be(transmit_buff, PIT_HIGH_OFFSET, remote_data.pit);
    pack_16bit_be(transmit_buff, ROL_HIGH_OFFSET, remote_data.rol);

    /*
     * Step 3: Read and clear edge-triggered flags in critical section.
     * This ensures flags are not lost or duplicated between tasks.
     */
    taskENTER_CRITICAL();
    transmit_buff[SHUTDOWN_OFFSET]   = remote_data.shutdown;
    remote_data.shutdown             = 0;
    transmit_buff[FIX_HEIGHT_OFFSET] = remote_data.fix_height;
    remote_data.fix_height           = 0;
    taskEXIT_CRITICAL();

    /* Step 4: Compute and append 32-bit checksum */
    uint32_t checksum = calculate_checksum(transmit_buff, CHECKSUM_COVERED_BYTES);
    pack_checksum_be(transmit_buff, checksum);

    /* Step 5: Transmit via SI24R1 */
    Int_SI24R1_TX_Mode();
    uint8_t send_result = Int_SI24R1_TxPacket(transmit_buff);
    Int_SI24R1_RX_Mode();

    /*
     * Step 6: If transmit succeeded, wait for return telemetry (e.g., battery voltage).
     * Poll with timeout to avoid blocking the task indefinitely.
     */
    if (send_result == 0)
    {
        uint16_t timeout = POST_RX_TIMEOUT_LOOPS;
        while (Int_SI24R1_RxPacket(post_buff) == 1 && timeout > 0)
        {
            timeout--;
        }
    }
}
