#include "protocol.h"
#include "crc16.h"

static void put_u16_le(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8U) & 0xFFU);
}

static void put_u32_le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8U) & 0xFFU);
    p[2] = (uint8_t)((v >> 16U) & 0xFFU);
    p[3] = (uint8_t)((v >> 24U) & 0xFFU);
}

static uint16_t get_u16_le(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[1] << 8U | p[0]);
}

static uint32_t get_u32_le(const uint8_t *p)
{
    return ((uint32_t)p[3] << 24U) | ((uint32_t)p[2] << 16U) |
           ((uint32_t)p[1] << 8U) | p[0];
}

size_t protocol_pack_frame(const care_frame_t *frame, uint8_t *out, size_t max_len)
{
    uint16_t crc;

    if ((frame == 0) || (out == 0) || (max_len < CARE_FRAME_SIZE)) {
        return 0U;
    }

    out[0] = CARE_FRAME_HEADER;
    out[1] = frame->node_id;
    put_u32_le(&out[2], frame->timestamp_s);
    put_u16_le(&out[6], (uint16_t)frame->temp_q8);
    out[8] = (uint8_t)frame->activity;
    out[9] = frame->alarm_flags;
    put_u16_le(&out[10], frame->vcap_mv);
    out[12] = frame->sequence;
    crc = crc16_modbus(out, 13U);
    put_u16_le(&out[13], crc);
    return CARE_FRAME_SIZE;
}

bool protocol_parse_frame(const uint8_t *data, size_t len, care_frame_t *frame)
{
    uint16_t rx_crc;
    uint16_t calc_crc;

    if ((data == 0) || (frame == 0) || (len < CARE_FRAME_SIZE)) {
        return false;
    }
    if (data[0] != CARE_FRAME_HEADER) {
        return false;
    }

    rx_crc = get_u16_le(&data[13]);
    calc_crc = crc16_modbus(data, 13U);
    if (rx_crc != calc_crc) {
        return false;
    }

    frame->node_id = data[1];
    frame->timestamp_s = get_u32_le(&data[2]);
    frame->temp_q8 = (int16_t)get_u16_le(&data[6]);
    frame->activity = (activity_state_t)data[8];
    frame->alarm_flags = data[9];
    frame->vcap_mv = get_u16_le(&data[10]);
    frame->sequence = data[12];
    return true;
}
