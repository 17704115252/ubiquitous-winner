#ifndef ALARM_ENGINE_H
#define ALARM_ENGINE_H

#include <stdint.h>
#include "activity_recognition.h"

typedef enum {
    ALARM_NONE          = 0x00,
    ALARM_BED_LEAVE     = 0x01,
    ALARM_FALL          = 0x02,
    ALARM_TEMP_HIGH     = 0x04,
    ALARM_TEMP_LOW      = 0x08,
    ALARM_NO_MOTION     = 0x10,
    ALARM_POWER_LOW     = 0x20
} alarm_flags_t;

typedef struct {
    float temp_warn_c;
    float temp_high_c;
    float temp_low_c;
    float fall_svm_g;
    float fall_angle_dps;
    float no_motion_var;
    uint32_t no_motion_ms;
} alarm_rules_t;

typedef struct {
    alarm_rules_t rules;
    uint32_t still_ms;
    uint8_t last_level;
} alarm_engine_t;

void alarm_engine_init(alarm_engine_t *engine);
uint8_t alarm_engine_update(alarm_engine_t *engine,
                            float temp_c,
                            uint16_t vcap_mv,
                            activity_state_t state,
                            const activity_features_t *features,
                            uint32_t dt_ms,
                            uint8_t *level);

#endif
