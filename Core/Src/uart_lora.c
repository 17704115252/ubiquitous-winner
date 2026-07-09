#include "uart_lora.h"
#include "stm32f4xx_min.h"

static void gpio_alt(GPIO_TypeDef *gpio, uint32_t pin, uint32_t af)
{
    gpio->MODER &= ~(3UL << (pin * 2U));
    gpio->MODER |= (2UL << (pin * 2U));
    gpio->OSPEEDR |= (3UL << (pin * 2U));
    gpio->PUPDR &= ~(3UL << (pin * 2U));
    gpio->PUPDR |= (1UL << (pin * 2U));
    gpio->AFR[pin >> 3U] &= ~(0xFUL << ((pin & 7U) * 4U));
    gpio->AFR[pin >> 3U] |= (af << ((pin & 7U) * 4U));
}

static void uart_init(USART_TypeDef *uart, uint32_t pclk_hz, uint32_t baudrate)
{
    uart->CR1 = 0UL;
    uart->BRR = (pclk_hz + (baudrate / 2U)) / baudrate;
    uart->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

static void uart_write_byte(USART_TypeDef *uart, uint8_t ch)
{
    while ((uart->SR & USART_SR_TXE) == 0UL) {
    }
    uart->DR = ch;
}

void uart_debug_init(uint32_t baudrate)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    gpio_alt(GPIOA, 9U, 7U);
    gpio_alt(GPIOA, 10U, 7U);
    uart_init(USART1, 84000000UL, baudrate);
}

void uart_lora_init(uint32_t baudrate)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    gpio_alt(GPIOA, 2U, 7U);
    gpio_alt(GPIOA, 3U, 7U);
    uart_init(USART2, 42000000UL, baudrate);
}

void uart_debug_write(const char *s)
{
    while (*s != '\0') {
        uart_write_byte(USART1, (uint8_t)*s++);
    }
}

void uart_debug_write_bytes(const uint8_t *data, size_t len)
{
    size_t i;
    for (i = 0U; i < len; ++i) {
        uart_write_byte(USART1, data[i]);
    }
}

void lora_send_bytes(const uint8_t *data, size_t len)
{
    size_t i;
    for (i = 0U; i < len; ++i) {
        uart_write_byte(USART2, data[i]);
    }
}

bool lora_read_config_line(char *line, size_t max_len)
{
    static size_t pos;

    if (max_len == 0U) {
        return false;
    }

    while ((USART2->SR & USART_SR_RXNE) != 0UL) {
        char ch = (char)(USART2->DR & 0xFFU);
        if (ch == '\n' || ch == '\r') {
            if (pos > 0U) {
                line[pos] = '\0';
                pos = 0U;
                return true;
            }
        } else if (pos < (max_len - 1U)) {
            line[pos++] = ch;
        } else {
            pos = 0U;
        }
    }
    return false;
}
