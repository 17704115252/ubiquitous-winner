#include "power_manager.h"
#include "app_config.h"

void power_manager_update(uint16_t vcap_mv, power_schedule_t *schedule)
{
    if (vcap_mv >= POWER_FULL_MV) {
        schedule->mode = POWER_MODE_FULL;
        schedule->sample_period_ms = 20U;
        schedule->report_period_ms = 1000U;
    } else if (vcap_mv >= POWER_NORMAL_MV) {
        schedule->mode = POWER_MODE_NORMAL;
        schedule->sample_period_ms = 40U;
        schedule->report_period_ms = 3000U;
    } else if (vcap_mv >= POWER_LOW_MV) {
        schedule->mode = POWER_MODE_ECO;
        schedule->sample_period_ms = 100U;
        schedule->report_period_ms = 10000U;
    } else {
        schedule->mode = POWER_MODE_SURVIVAL;
        schedule->sample_period_ms = 500U;
        schedule->report_period_ms = 30000U;
    }
}

const char *power_mode_to_string(power_mode_t mode)
{
    switch (mode) {
    case POWER_MODE_FULL:
        return "full";
    case POWER_MODE_NORMAL:
        return "normal";
    case POWER_MODE_ECO:
        return "eco";
    case POWER_MODE_SURVIVAL:
        return "survival";
    default:
        return "unknown";
    }
}
