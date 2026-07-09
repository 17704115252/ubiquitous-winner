# Important Code Submit Notes

Recommended submitted archive:

`STM32F4_FlexibleCare_Keil.rar`

The archive contains source code and Keil project files only. It does not
include build outputs, temporary objects, screenshots, or personal/school
information.

## Suggested Explanation for Teacher

This Keil project corresponds to the STM32F405 edge-processing part of the
flexible elderly monitoring system. The firmware reads M601 temperature data and
BMI270 six-axis motion data, performs filtering, attitude estimation, activity
classification, abnormal-event detection, adaptive low-power scheduling based on
supercapacitor voltage, and uploads a compact LoRa data frame to the monitoring
platform.

## Core Files for Review

- `Core/Src/elder_monitor.c`
- `Core/Src/activity_recognition.c`
- `Core/Src/attitude.c`
- `Core/Src/alarm_engine.c`
- `Core/Src/power_manager.c`
- `Core/Src/protocol.c`
- `Core/Src/rule_parser.c`
- `Core/Src/m601.c`
- `Core/Src/bmi270.c`

## Build Reminder

Open `Project/MDK-ARM/FlexibleCare_STM32F405.uvprojx` in Keil MDK. If Keil asks
for a device pack, install the STM32F4xx DFP pack. The project itself is written
with register-level drivers and does not require STM32Cube HAL source packages.
