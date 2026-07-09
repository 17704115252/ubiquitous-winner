#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    POWER_MODE_FULL = 0,
    POWER_MODE_NORMAL,
    POWER_MODE_ECO,
    POWER_MODE_SURVIVAL
} power_mode_t;

typedef struct {
    power_mode_t mode;
    uint16_t sample_period_ms;
    uint16_t report_period_ms;
} power_schedule_t;

void power_manager_update(uint16_t vcap_mv, power_schedule_t *schedule);
const char *power_mode_to_string(power_mode_t mode);

#endif
