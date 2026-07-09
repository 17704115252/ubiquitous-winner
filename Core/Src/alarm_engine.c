#include "alarm_engine.h"
#include "app_config.h"

void alarm_engine_init(alarm_engine_t *engine)
{
    engine->rules.temp_warn_c = DEFAULT_TEMP_WARN_C;
    engine->rules.temp_high_c = DEFAULT_TEMP_HIGH_C;
    engine->rules.temp_low_c = DEFAULT_TEMP_LOW_C;
    engine->rules.fall_svm_g = DEFAULT_FALL_SVM_G;
    engine->rules.fall_angle_dps = DEFAULT_FALL_ANGLE_DPS;
    engine->rules.no_motion_var = DEFAULT_NO_MOTION_VAR;
    engine->rules.no_motion_ms = DEFAULT_NO_MOTION_MS;
    engine->still_ms = 0UL;
    engine->last_level = 0U;
}

uint8_t alarm_engine_update(alarm_engine_t *engine,
                            float temp_c,
                            uint16_t vcap_mv,
                            activity_state_t state,
                            const activity_features_t *features,
                            uint32_t dt_ms,
                            uint8_t *level)
{
    uint8_t flags = ALARM_NONE;
    uint8_t alarm_level = 0U;

    if (temp_c >= engine->rules.temp_high_c) {
        flags |= ALARM_TEMP_HIGH;
        alarm_level = 2U;
    } else if (temp_c >= engine->rules.temp_warn_c) {
        alarm_level = 1U;
    }

    if (temp_c <= engine->rules.temp_low_c) {
        flags |= ALARM_TEMP_LOW;
        alarm_level = 2U;
    }

    if ((state == ACTIVITY_FALL) ||
        ((features->svm_g > engine->rules.fall_svm_g) &&
         ((features->d_pitch_dps > engine->rules.fall_angle_dps) ||
          (features->d_roll_dps > engine->rules.fall_angle_dps)))) {
        flags |= ALARM_FALL;
        alarm_level = 2U;
    }

    if (state == ACTIVITY_GET_UP) {
        flags |= ALARM_BED_LEAVE;
        if (alarm_level < 1U) {
            alarm_level = 1U;
        }
    }

    if (features->svm_var < engine->rules.no_motion_var) {
        if (engine->still_ms < (0xFFFFFFFFUL - dt_ms)) {
            engine->still_ms += dt_ms;
        }
    } else {
        engine->still_ms = 0UL;
    }

    if (engine->still_ms >= engine->rules.no_motion_ms) {
        flags |= ALARM_NO_MOTION;
        if (alarm_level < 1U) {
            alarm_level = 1U;
        }
    }

    if (vcap_mv < POWER_LOW_MV) {
        flags |= ALARM_POWER_LOW;
        if (alarm_level < 1U) {
            alarm_level = 1U;
        }
    }

    engine->last_level = alarm_level;
    if (level != 0) {
        *level = alarm_level;
    }
    return flags;
}
