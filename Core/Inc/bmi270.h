#ifndef BMI270_H
#define BMI270_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    float ax_g;
    float ay_g;
    float az_g;
    float gx_dps;
    float gy_dps;
    float gz_dps;
} imu_sample_t;

bool bmi270_init(void);
bool bmi270_read_sample(imu_sample_t *sample);

#endif
