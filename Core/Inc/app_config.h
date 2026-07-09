#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#define APP_NODE_ID                 0x01U

#define M601_I2C_ADDR               0x48U
#define BMI270_I2C_ADDR             0x68U

#define VCAP_ADC_CHANNEL            0U
#define VCAP_DIVIDER_RATIO          2.0f

#define TEMP_SCALE_Q8               256.0f

#define ACTIVITY_WINDOW_SIZE        64U
#define CONFIG_LINE_MAX             128U

#define DEFAULT_TEMP_WARN_C         37.3f
#define DEFAULT_TEMP_HIGH_C         37.5f
#define DEFAULT_TEMP_LOW_C          35.0f
#define DEFAULT_FALL_SVM_G          2.5f
#define DEFAULT_FALL_ANGLE_DPS      60.0f
#define DEFAULT_NO_MOTION_VAR       0.05f
#define DEFAULT_NO_MOTION_MS        7200000UL

#define POWER_FULL_MV               3200U
#define POWER_NORMAL_MV             2800U
#define POWER_LOW_MV                2400U

#endif
