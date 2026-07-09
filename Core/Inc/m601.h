#ifndef M601_H
#define M601_H

#include <stdbool.h>

bool m601_init(void);
bool m601_read_temperature(float *temperature_c);

#endif
