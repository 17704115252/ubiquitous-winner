#include "board.h"
#include "stm32f4xx_min.h"

static volatile uint32_t g_ms_ticks;

static void gpio_set_output(GPIO_TypeDef *gpio, uint32_t pin)
{
    gpio->MODER &= ~(3UL << (pin * 2U));
    gpio->MODER |= (1UL << (pin * 2U));
    gpio->OSPEEDR |= (2UL << (pin * 2U));
}

void SysTick_Handler(void)
{
    g_ms_ticks++;
}

void board_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;

    gpio_set_output(GPIOC, 13U);
    gpio_set_output(GPIOB, 0U);
    gpio_set_output(GPIOB, 1U);

    board_set_led(false);
    board_set_buzzer(false);
    board_set_alarm_out(false);

    SYST_RVR = (SystemCoreClock / 1000UL) - 1UL;
    SYST_CVR = 0UL;
    SYST_CSR = 7UL;
}

uint32_t board_millis(void)
{
    return g_ms_ticks;
}

void board_delay_ms(uint32_t ms)
{
    uint32_t start = board_millis();
    while ((board_millis() - start) < ms) {
    }
}

void board_set_led(bool on)
{
    if (on) {
        GPIOC->BSRR = (1UL << (13U + 16U));
    } else {
        GPIOC->BSRR = (1UL << 13U);
    }
}

void board_set_buzzer(bool on)
{
    if (on) {
        GPIOB->BSRR = (1UL << 0U);
    } else {
        GPIOB->BSRR = (1UL << (0U + 16U));
    }
}

void board_set_alarm_out(bool on)
{
    if (on) {
        GPIOB->BSRR = (1UL << 1U);
    } else {
        GPIOB->BSRR = (1UL << (1U + 16U));
    }
}
