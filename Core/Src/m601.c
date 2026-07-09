#include "m601.h"
#include "app_config.h"
#include "i2c_bus.h"

#define M601_REG_TEMP_MSB           0x00U
#define M601_REG_CONFIG             0x01U

bool m601_init(void)
{
    uint8_t cfg = 0x00U;
    return i2c_write_reg(M601_I2C_ADDR, M601_REG_CONFIG, &cfg, 1U);
}

bool m601_read_temperature(float *temperature_c)
{
    uint8_t raw[2];
    int16_t temp_q8;

    if (temperature_c == 0) {
        return false;
    }
    if (!i2c_read_reg(M601_I2C_ADDR, M601_REG_TEMP_MSB, raw, sizeof(raw))) {
        return false;
    }

    temp_q8 = (int16_t)((uint16_t)raw[0] << 8U | raw[1]);
    *temperature_c = (float)temp_q8 / TEMP_SCALE_Q8;
    return true;
}
