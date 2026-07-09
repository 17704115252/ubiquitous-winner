#ifndef ADC_VCAP_H
#define ADC_VCAP_H

#include <stdint.h>

void adc_vcap_init(void);
uint16_t adc_vcap_read_mv(void);

#endif
