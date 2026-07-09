#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

void board_init(void);
uint32_t board_millis(void);
void board_delay_ms(uint32_t ms);
void board_set_led(bool on);
void board_set_buzzer(bool on);
void board_set_alarm_out(bool on);

#endif
