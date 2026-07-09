#include "elder_monitor.h"
#include "activity_recognition.h"
#include "adc_vcap.h"
#include "alarm_engine.h"
#include "app_config.h"
#include "attitude.h"
#include "bmi270.h"
#include "board.h"
#include "i2c_bus.h"
#include "m601.h"
#include "power_manager.h"
#include "protocol.h"
#include "rule_parser.h"
#include "uart_lora.h"
#include <stdio.h>

typedef struct {
    attitude_t attitude;
    activity_context_t activity;
    alarm_engine_t alarm;
    power_schedule_t schedule;
    uint32_t last_sample_ms;
    uint32_t last_report_ms;
    uint32_t last_loop_ms;
    float temperature_c;
    uint16_t vcap_mv;
    uint8_t sequence;
    uint8_t sensor_ready;
} monitor_context_t;

static monitor_context_t g_ctx;

static int16_t temp_to_q8(float temp_c)
{
    float scaled = temp_c * TEMP_SCALE_Q8;
    if (scaled > 32767.0f) {
        scaled = 32767.0f;
    }
    if (scaled < -32768.0f) {
        scaled = -32768.0f;
    }
    return (int16_t)scaled;
}

static void debug_status(uint32_t now,
                         float temp_c,
                         uint16_t vcap_mv,
                         activity_state_t activity,
                         uint8_t alarms,
                         uint8_t level,
                         power_mode_t power_mode)
{
    char line[160];
    int temp_x10 = (int)(temp_c * 10.0f);
    int n = snprintf(line, sizeof(line),
                     "t=%lu temp=%d.%dC vcap=%umV state=%s alarm=0x%02X level=%u power=%s\r\n",
                     (unsigned long)(now / 1000UL),
                     temp_x10 / 10,
                     temp_x10 < 0 ? -(temp_x10 % 10) : (temp_x10 % 10),
                     vcap_mv,
                     activity_to_string(activity),
                     alarms,
                     level,
                     power_mode_to_string(power_mode));
    if (n > 0) {
        uart_debug_write(line);
    }
}

static void report_frame(uint32_t now,
                         float temp_c,
                         uint16_t vcap_mv,
                         activity_state_t activity,
                         uint8_t alarms)
{
    uint8_t buf[CARE_FRAME_SIZE];
    care_frame_t frame;
    size_t len;

    frame.node_id = APP_NODE_ID;
    frame.timestamp_s = now / 1000UL;
    frame.temp_q8 = temp_to_q8(temp_c);
    frame.activity = activity;
    frame.alarm_flags = alarms;
    frame.vcap_mv = vcap_mv;
    frame.sequence = g_ctx.sequence++;

    len = protocol_pack_frame(&frame, buf, sizeof(buf));
    if (len > 0U) {
        lora_send_bytes(buf, len);
        uart_debug_write("frame sent\r\n");
    }
}

static void apply_remote_config(void)
{
    char line[CONFIG_LINE_MAX];

    if (lora_read_config_line(line, sizeof(line))) {
        if (rule_parser_apply_json(line, &g_ctx.alarm.rules)) {
            uart_debug_write("rules updated\r\n");
        } else {
            uart_debug_write("rules ignored\r\n");
        }
    }
}

static void sample_once(uint32_t now)
{
    imu_sample_t imu;
    activity_features_t features;
    activity_state_t activity;
    uint8_t alarm_level;
    uint8_t alarms;
    uint32_t dt_ms;
    float dt_s;

    dt_ms = now - g_ctx.last_loop_ms;
    if (dt_ms == 0UL) {
        dt_ms = g_ctx.schedule.sample_period_ms;
    }
    dt_s = (float)dt_ms / 1000.0f;
    g_ctx.last_loop_ms = now;

    if (!m601_read_temperature(&g_ctx.temperature_c)) {
        g_ctx.temperature_c = 36.5f;
    }
    if (!bmi270_read_sample(&imu)) {
        imu.ax_g = 0.0f;
        imu.ay_g = 0.0f;
        imu.az_g = 1.0f;
        imu.gx_dps = 0.0f;
        imu.gy_dps = 0.0f;
        imu.gz_dps = 0.0f;
    }

    attitude_update(&g_ctx.attitude, &imu, dt_s);
    activity = activity_update(&g_ctx.activity, &imu, &g_ctx.attitude, dt_s, &features);

    alarms = alarm_engine_update(&g_ctx.alarm,
                                 g_ctx.temperature_c,
                                 g_ctx.vcap_mv,
                                 activity,
                                 &features,
                                 dt_ms,
                                 &alarm_level);

    board_set_led(alarm_level > 0U);
    board_set_buzzer(alarm_level >= 2U);
    board_set_alarm_out(alarm_level >= 2U);

    if ((now - g_ctx.last_report_ms) >= g_ctx.schedule.report_period_ms) {
        g_ctx.last_report_ms = now;
        report_frame(now, g_ctx.temperature_c, g_ctx.vcap_mv, activity, alarms);
        debug_status(now, g_ctx.temperature_c, g_ctx.vcap_mv, activity,
                     alarms, alarm_level, g_ctx.schedule.mode);
    }
}

void elder_monitor_run(void)
{
    uint32_t now;

    board_init();
    uart_debug_init(115200UL);
    uart_lora_init(9600UL);
    i2c1_init();
    adc_vcap_init();

    attitude_init(&g_ctx.attitude);
    activity_init(&g_ctx.activity);
    alarm_engine_init(&g_ctx.alarm);
    g_ctx.temperature_c = 36.5f;
    g_ctx.vcap_mv = 3300U;
    power_manager_update(g_ctx.vcap_mv, &g_ctx.schedule);

    uart_debug_write("Flexible elderly monitor start\r\n");

    g_ctx.sensor_ready = (uint8_t)(m601_init() && bmi270_init());
    if (!g_ctx.sensor_ready) {
        uart_debug_write("sensor init warning, using safe defaults on read failure\r\n");
    }

    g_ctx.last_sample_ms = board_millis();
    g_ctx.last_report_ms = board_millis();
    g_ctx.last_loop_ms = board_millis();

    while (1) {
        now = board_millis();
        apply_remote_config();

        g_ctx.vcap_mv = adc_vcap_read_mv();
        power_manager_update(g_ctx.vcap_mv, &g_ctx.schedule);

        if ((now - g_ctx.last_sample_ms) >= g_ctx.schedule.sample_period_ms) {
            g_ctx.last_sample_ms = now;
            sample_once(now);
        }
    }
}
