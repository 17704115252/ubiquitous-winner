#ifndef I2C_BUS_H
#define I2C_BUS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void i2c1_init(void);
bool i2c_write_reg(uint8_t addr7, uint8_t reg, const uint8_t *data, size_t len);
bool i2c_read_reg(uint8_t addr7, uint8_t reg, uint8_t *data, size_t len);

#endif
