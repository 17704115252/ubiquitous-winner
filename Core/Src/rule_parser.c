#include "rule_parser.h"
#include <stdlib.h>
#include <string.h>

static bool json_get_float(const char *json, const char *key, float *out)
{
    const char *p = strstr(json, key);
    if (p == 0) {
        return false;
    }
    p = strchr(p, ':');
    if (p == 0) {
        return false;
    }
    *out = (float)strtod(p + 1, 0);
    return true;
}

static bool json_get_u32(const char *json, const char *key, uint32_t *out)
{
    const char *p = strstr(json, key);
    if (p == 0) {
        return false;
    }
    p = strchr(p, ':');
    if (p == 0) {
        return false;
    }
    *out = (uint32_t)strtoul(p + 1, 0, 10);
    return true;
}

bool rule_parser_apply_json(const char *json, alarm_rules_t *rules)
{
    uint32_t u32_value;
    bool changed = false;

    if ((json == 0) || (rules == 0)) {
        return false;
    }

    changed |= json_get_float(json, "temp_warn", &rules->temp_warn_c);
    changed |= json_get_float(json, "temp_high", &rules->temp_high_c);
    changed |= json_get_float(json, "temp_low", &rules->temp_low_c);
    changed |= json_get_float(json, "fall_svm", &rules->fall_svm_g);
    changed |= json_get_float(json, "fall_angle", &rules->fall_angle_dps);
    changed |= json_get_float(json, "no_motion_var", &rules->no_motion_var);
    if (json_get_u32(json, "no_motion_ms", &u32_value)) {
        rules->no_motion_ms = u32_value;
        changed = true;
    }
    return changed;
}
