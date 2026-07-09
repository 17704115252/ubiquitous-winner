#include "attitude.h"
#include <math.h>

#define DEG_TO_RAD                  0.01745329252f
#define RAD_TO_DEG                  57.295779513f

static float inv_norm3(float x, float y, float z)
{
    float n = x * x + y * y + z * z;
    if (n <= 0.000001f) {
        return 0.0f;
    }
    return 1.0f / sqrtf(n);
}

static void normalize_quat(attitude_t *att)
{
    float inv = 1.0f / sqrtf(att->q0 * att->q0 + att->q1 * att->q1 +
                             att->q2 * att->q2 + att->q3 * att->q3);
    att->q0 *= inv;
    att->q1 *= inv;
    att->q2 *= inv;
    att->q3 *= inv;
}

void attitude_init(attitude_t *att)
{
    att->q0 = 1.0f;
    att->q1 = 0.0f;
    att->q2 = 0.0f;
    att->q3 = 0.0f;
    att->pitch_deg = 0.0f;
    att->roll_deg = 0.0f;
    att->yaw_deg = 0.0f;
}

void attitude_update(attitude_t *att, const imu_sample_t *imu, float dt_s)
{
    float ax = imu->ax_g;
    float ay = imu->ay_g;
    float az = imu->az_g;
    float gx = imu->gx_dps * DEG_TO_RAD;
    float gy = imu->gy_dps * DEG_TO_RAD;
    float gz = imu->gz_dps * DEG_TO_RAD;
    float inv_acc;
    float vx;
    float vy;
    float vz;
    float ex;
    float ey;
    float ez;
    float q0 = att->q0;
    float q1 = att->q1;
    float q2 = att->q2;
    float q3 = att->q3;
    const float kp = 1.8f;

    inv_acc = inv_norm3(ax, ay, az);
    if (inv_acc > 0.0f) {
        ax *= inv_acc;
        ay *= inv_acc;
        az *= inv_acc;

        vx = 2.0f * (q1 * q3 - q0 * q2);
        vy = 2.0f * (q0 * q1 + q2 * q3);
        vz = q0 * q0 - q1 * q1 - q2 * q2 + q3 * q3;

        ex = ay * vz - az * vy;
        ey = az * vx - ax * vz;
        ez = ax * vy - ay * vx;

        gx += kp * ex;
        gy += kp * ey;
        gz += kp * ez;
    }

    att->q0 += 0.5f * (-q1 * gx - q2 * gy - q3 * gz) * dt_s;
    att->q1 += 0.5f * ( q0 * gx + q2 * gz - q3 * gy) * dt_s;
    att->q2 += 0.5f * ( q0 * gy - q1 * gz + q3 * gx) * dt_s;
    att->q3 += 0.5f * ( q0 * gz + q1 * gy - q2 * gx) * dt_s;

    normalize_quat(att);

    q0 = att->q0;
    q1 = att->q1;
    q2 = att->q2;
    q3 = att->q3;

    att->roll_deg = atan2f(2.0f * (q0 * q1 + q2 * q3),
                           1.0f - 2.0f * (q1 * q1 + q2 * q2)) * RAD_TO_DEG;
    att->pitch_deg = asinf(2.0f * (q0 * q2 - q3 * q1)) * RAD_TO_DEG;
    att->yaw_deg = atan2f(2.0f * (q0 * q3 + q1 * q2),
                          1.0f - 2.0f * (q2 * q2 + q3 * q3)) * RAD_TO_DEG;
}
