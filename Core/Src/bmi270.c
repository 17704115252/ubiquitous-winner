#include "bmi270.h"
#include "app_config.h"
#include "board.h"
#include "i2c_bus.h"

#define BMI270_REG_CHIP_ID          0x00U
#define BMI270_REG_ACC_X_LSB        0x0CU
#define BMI270_REG_ACC_CONF         0x40U
#define BMI270_REG_ACC_RANGE        0x41U
#define BMI270_REG_GYR_CONF         0x42U
#define BMI270_REG_GYR_RANGE        0x43U
#define BMI270_REG_CMD              0x7EU
#define BMI270_REG_PWR_CONF         0x7CU
#define BMI270_REG_PWR_CTRL         0x7DU

#define BMI270_CHIP_ID              0x24U

static bool write_u8(uint8_t reg, uint8_t value)
{
    return i2c_write_reg(BMI270_I2C_ADDR, reg, &value, 1U);
}

static int16_t read_i16_le(const uint8_t *p)
{
    return (int16_t)((uint16_t)p[1] << 8U | p[0]);
}

bool bmi270_init(void)
{
    uint8_t id;

    if (!i2c_read_reg(BMI270_I2C_ADDR, BMI270_REG_CHIP_ID, &id, 1U)) {
        return false;
    }
    if (id != BMI270_CHIP_ID) {
        return false;
    }

    write_u8(BMI270_REG_CMD, 0xB6U);
    board_delay_ms(10U);
    write_u8(BMI270_REG_PWR_CONF, 0x00U);
    write_u8(BMI270_REG_PWR_CTRL, 0x0EU);
    write_u8(BMI270_REG_ACC_CONF, 0xA8U);
    write_u8(BMI270_REG_ACC_RANGE, 0x03U);
    write_u8(BMI270_REG_GYR_CONF, 0xA9U);
    write_u8(BMI270_REG_GYR_RANGE, 0x00U);
    board_delay_ms(5U);
    return true;
}

bool bmi270_read_sample(imu_sample_t *sample)
{
    uint8_t raw[12];
    int16_t ax;
    int16_t ay;
    int16_t az;
    int16_t gx;
    int16_t gy;
    int16_t gz;

    if (sample == 0) {
        return false;
    }
    if (!i2c_read_reg(BMI270_I2C_ADDR, BMI270_REG_ACC_X_LSB, raw, sizeof(raw))) {
        return false;
    }

    ax = read_i16_le(&raw[0]);
    ay = read_i16_le(&raw[2]);
    az = read_i16_le(&raw[4]);
    gx = read_i16_le(&raw[6]);
    gy = read_i16_le(&raw[8]);
    gz = read_i16_le(&raw[10]);

    sample->ax_g = (float)ax / 2048.0f;
    sample->ay_g = (float)ay / 2048.0f;
    sample->az_g = (float)az / 2048.0f;
    sample->gx_dps = (float)gx / 16.384f;
    sample->gy_dps = (float)gy / 16.384f;
    sample->gz_dps = (float)gz / 16.384f;
    return true;
}
