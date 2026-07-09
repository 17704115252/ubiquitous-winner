#ifndef UART_LORA_H
#define UART_LORA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void uart_debug_init(uint32_t baudrate);
void uart_lora_init(uint32_t baudrate);
void uart_debug_write(const char *s);
void uart_debug_write_bytes(const uint8_t *data, size_t len);
void lora_send_bytes(const uint8_t *data, size_t len);
bool lora_read_config_line(char *line, size_t max_len);

#endif
