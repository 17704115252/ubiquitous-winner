# Pin Map

Target MCU: STM32F405RGT6.

| Function | MCU Pin | Peripheral | Note |
| --- | --- | --- | --- |
| M601/BMI270 SCL | PB6 | I2C1_SCL | Pull-up required |
| M601/BMI270 SDA | PB7 | I2C1_SDA | Pull-up required |
| Debug TX | PA9 | USART1_TX | 115200 bps |
| Debug RX | PA10 | USART1_RX | Optional |
| LoRa TX | PA2 | USART2_TX | 9600 bps default |
| LoRa RX | PA3 | USART2_RX | Config receiving |
| Vcap sense | PA0 | ADC1_IN0 | Resistor divider input |
| Status LED | PC13 | GPIO output | Low active on common boards |
| Buzzer | PB0 | GPIO output | Active high |
| Alarm output | PB1 | GPIO output | Active high |

If the competition board uses different pins, update the GPIO setup in:

- `Core/Src/i2c_bus.c`
- `Core/Src/uart_lora.c`
- `Core/Src/adc_vcap.c`
- `Core/Src/board.c`
