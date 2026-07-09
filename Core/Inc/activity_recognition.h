#ifndef ACTIVITY_RECOGNITION_H
#define ACTIVITY_RECOGNITION_H

#include <stdint.h>
#include "attitude.h"
#include "bmi270.h"
#include "filters.h"

typedef enum {
    ACTIVITY_REST = 0,
    ACTIVITY_WALK = 1,
    ACTIVITY_GET_UP = 2,
    ACTIVITY_TURN_OVER = 3,
    ACTIVITY_FALL = 4
} activity_state_t;

typedef struct {
    float svm_g;
    float svm_var;
    float d_pitch_dps;
    float d_roll_dps;
    float pitch_deg;
    float roll_deg;
} activity_features_t;

typedef struct {
    feature_window_t svm_window;
    float last_pitch;
    float last_roll;
    uint8_t initialized;
} activity_context_t;

void activity_init(activity_context_t *ctx);
activity_state_t activity_update(activity_context_t *ctx,
                                 const imu_sample_t *imu,
                                 const attitude_t *att,
                                 float dt_s,
                                 activity_features_t *features);
const char *activity_to_string(activity_state_t state);

#endif
