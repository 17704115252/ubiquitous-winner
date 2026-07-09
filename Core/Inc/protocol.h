#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "activity_recognition.h"

#define CARE_FRAME_HEADER           0xAAU
#define CARE_FRAME_SIZE             15U

typedef struct {
    uint8_t node_id;
    uint32_t timestamp_s;
    int16_t temp_q8;
    activity_state_t activity;
    uint8_t alarm_flags;
    uint16_t vcap_mv;
    uint8_t sequence;
} care_frame_t;

size_t protocol_pack_frame(const care_frame_t *frame, uint8_t *out, size_t max_len);
bool protocol_parse_frame(const uint8_t *data, size_t len, care_frame_t *frame);

#endif
