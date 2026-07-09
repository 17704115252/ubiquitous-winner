#include "stm32f4xx_min.h"

uint32_t SystemCoreClock = 168000000UL;

static void clock_init_hse_168mhz(void)
{
    volatile uint32_t timeout;

    RCC->CR |= (1UL << 16);
    timeout = 0x100000UL;
    while (((RCC->CR & (1UL << 17)) == 0UL) && (timeout-- > 0UL)) {
    }

    FLASH->ACR = (1UL << 8) | (1UL << 9) | (1UL << 10) | 5UL;

    if ((RCC->CR & (1UL << 17)) != 0UL) {
        RCC->PLLCFGR = (8UL << 0) | (336UL << 6) | (0UL << 16) |
                       (7UL << 24) | (1UL << 22);
    } else {
        RCC->PLLCFGR = (16UL << 0) | (336UL << 6) | (0UL << 16) |
                       (7UL << 24);
    }

    RCC->CFGR = (0UL << 4) | (5UL << 10) | (4UL << 13);
    RCC->CR |= (1UL << 24);
    while ((RCC->CR & (1UL << 25)) == 0UL) {
    }

    RCC->CFGR = (RCC->CFGR & ~3UL) | 2UL;
    while (((RCC->CFGR >> 2) & 3UL) != 2UL) {
    }

    SystemCoreClock = 168000000UL;
}

void SystemInit(void)
{
    SCB_CPACR |= (0xFUL << 20);
    clock_init_hse_168mhz();
}
