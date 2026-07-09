#include "adc_vcap.h"
#include "app_config.h"
#include "stm32f4xx_min.h"

void adc_vcap_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    GPIOA->MODER |= (3UL << 0U);
    ADC1->CR1 = 0UL;
    ADC1->CR2 = ADC_CR2_ADON;
    ADC1->SMPR2 |= (7UL << 0U);
}

uint16_t adc_vcap_read_mv(void)
{
    uint32_t raw;
    uint32_t mv;

    ADC1->SQR3 = VCAP_ADC_CHANNEL;
    ADC1->CR2 |= ADC_CR2_SWSTART;
    while ((ADC1->SR & ADC_SR_EOC) == 0UL) {
    }
    raw = ADC1->DR & 0x0FFFUL;
    mv = (raw * 3300UL * (uint32_t)(VCAP_DIVIDER_RATIO * 1000.0f)) / (4095UL * 1000UL);
    return (uint16_t)mv;
}
