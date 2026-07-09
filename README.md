# STM32F4 Flexible Elderly Care Monitor

This package is the Keil MDK source project for the flexible elderly monitoring
and edge alarm node described in the report.

## Project Entry

Open this file with Keil MDK:

`Project/MDK-ARM/FlexibleCare_STM32F405.uvprojx`

Target MCU:

`STM32F405RGT6`

## Main Functions

- M601 digital temperature acquisition over I2C.
- BMI270 six-axis IMU acquisition over I2C.
- Quaternion complementary attitude estimation.
- Lightweight decision tree for five activity states:
  rest, walk, get-up, turn-over, fall.
- Alarm rules for bed-leave, fall, high/low temperature, no-motion and low power.
- Supercapacitor voltage feedback and adaptive duty-cycle scheduling.
- 15-byte LoRa binary frame with CRC16.
- Remote threshold update through JSON-like config strings over LoRa UART.

## Source Layout

- `Core/Src/elder_monitor.c`: main application loop.
- `Core/Src/m601.c`: M601 temperature sensor driver.
- `Core/Src/bmi270.c`: BMI270 IMU driver.
- `Core/Src/attitude.c`: attitude estimation.
- `Core/Src/activity_recognition.c`: activity feature extraction and decision tree.
- `Core/Src/alarm_engine.c`: elderly-care alarm rules.
- `Core/Src/power_manager.c`: Vcap-based adaptive schedule.
- `Core/Src/protocol.c`: 15-byte data frame pack/parse.
- `Core/Src/rule_parser.c`: lightweight remote rule update parser.
- `Core/Src/board.c`: SysTick, LED, buzzer and alarm output.
- `Core/Src/i2c_bus.c`: I2C1 register-level driver.
- `Core/Src/uart_lora.c`: USART1 debug and USART2 LoRa UART.
- `Core/Src/adc_vcap.c`: ADC acquisition of supercapacitor voltage.

## Data Frame

Frame size: 15 bytes.

| Byte | Field |
| --- | --- |
| 0 | Header, fixed 0xAA |
| 1 | Node ID |
| 2-5 | Timestamp, little-endian seconds |
| 6-7 | Temperature, signed Q8, unit 1/256 deg C |
| 8 | Activity state |
| 9 | Alarm flags |
| 10-11 | Supercapacitor voltage, mV |
| 12 | Sequence number |
| 13-14 | CRC16-Modbus over bytes 0-12 |

## Remote Rule Example

Send a line ending with `\n` through the LoRa UART:

```json
{"temp_warn":37.3,"temp_high":37.5,"temp_low":35.0,"fall_svm":2.5,"fall_angle":60,"no_motion_ms":7200000}
```

## Hardware Notes

Default pin mapping is listed in `Docs/pin_map.md`.

The M601 address/register map and BMI270 configuration values may need to be
adjusted according to the final device datasheets and actual PCB wiring. The
application and algorithm interfaces are already separated, so the sensor
drivers can be replaced without changing the upper-layer activity and alarm
logic.
