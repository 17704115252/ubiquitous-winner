#ifndef RULE_PARSER_H
#define RULE_PARSER_H

#include <stdbool.h>
#include "alarm_engine.h"

bool rule_parser_apply_json(const char *json, alarm_rules_t *rules);

#endif
