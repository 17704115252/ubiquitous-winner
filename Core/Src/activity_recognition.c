#include "activity_recognition.h"
#include <math.h>

static float fabs_local(float x)
{
    return x < 0.0f ? -x : x;
}

void activity_init(activity_context_t *ctx)
{
    feature_window_init(&ctx->svm_window);
    ctx->last_pitch = 0.0f;
    ctx->last_roll = 0.0f;
    ctx->initialized = 0U;
}

activity_state_t activity_update(activity_context_t *ctx,
                                 const imu_sample_t *imu,
                                 const attitude_t *att,
                                 float dt_s,
                                 activity_features_t *features)
{
    float svm = sqrtf(imu->ax_g * imu->ax_g + imu->ay_g * imu->ay_g + imu->az_g * imu->az_g);
    float d_pitch = 0.0f;
    float d_roll = 0.0f;

    if (ctx->initialized) {
        d_pitch = (att->pitch_deg - ctx->last_pitch) / dt_s;
        d_roll = (att->roll_deg - ctx->last_roll) / dt_s;
    } else {
        ctx->initialized = 1U;
    }

    ctx->last_pitch = att->pitch_deg;
    ctx->last_roll = att->roll_deg;

    feature_window_push(&ctx->svm_window, svm);

    features->svm_g = svm;
    features->svm_var = feature_window_var(&ctx->svm_window);
    features->d_pitch_dps = d_pitch;
    features->d_roll_dps = d_roll;
    features->pitch_deg = att->pitch_deg;
    features->roll_deg = att->roll_deg;

    if ((svm > 2.5f) &&
        ((fabs_local(d_pitch) > 60.0f) || (fabs_local(d_roll) > 60.0f) ||
         (fabs_local(att->pitch_deg) > 70.0f) || (fabs_local(att->roll_deg) > 70.0f))) {
        return ACTIVITY_FALL;
    }
    if ((fabs_local(d_roll) > 35.0f) && (features->svm_var > 0.02f)) {
        return ACTIVITY_TURN_OVER;
    }
    if ((d_pitch > 25.0f) && (features->svm_var > 0.02f)) {
        return ACTIVITY_GET_UP;
    }
    if ((features->svm_var > 0.035f) && (svm > 0.75f) && (svm < 1.7f)) {
        return ACTIVITY_WALK;
    }
    return ACTIVITY_REST;
}

const char *activity_to_string(activity_state_t state)
{
    switch (state) {
    case ACTIVITY_REST:
        return "rest";
    case ACTIVITY_WALK:
        return "walk";
    case ACTIVITY_GET_UP:
        return "get_up";
    case ACTIVITY_TURN_OVER:
        return "turn";
    case ACTIVITY_FALL:
        return "fall";
    default:
        return "unknown";
    }
}
