#ifndef ATTITUDE_H
#define ATTITUDE_H

#include "bmi270.h"

typedef struct {
    float q0;
    float q1;
    float q2;
    float q3;
    float pitch_deg;
    float roll_deg;
    float yaw_deg;
} attitude_t;

void attitude_init(attitude_t *att);
void attitude_update(attitude_t *att, const imu_sample_t *imu, float dt_s);

#endif
