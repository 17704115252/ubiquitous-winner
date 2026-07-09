#include "i2c_bus.h"
#include "stm32f4xx_min.h"

#define I2C_TIMEOUT                 200000UL

static bool wait_set(volatile uint32_t *reg, uint32_t mask)
{
    uint32_t timeout = I2C_TIMEOUT;
    while (((*reg) & mask) == 0UL) {
        if (timeout-- == 0UL) {
            return false;
        }
    }
    return true;
}

static void i2c_clear_addr(void)
{
    volatile uint32_t dummy;
    dummy = I2C1->SR1;
    dummy = I2C1->SR2;
    (void)dummy;
}

void i2c1_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    GPIOB->MODER &= ~((3UL << 12U) | (3UL << 14U));
    GPIOB->MODER |=  ((2UL << 12U) | (2UL << 14U));
    GPIOB->OTYPER |= (1UL << 6U) | (1UL << 7U);
    GPIOB->PUPDR &= ~((3UL << 12U) | (3UL << 14U));
    GPIOB->PUPDR |=  ((1UL << 12U) | (1UL << 14U));
    GPIOB->OSPEEDR |= (3UL << 12U) | (3UL << 14U);
    GPIOB->AFR[0] &= ~((0xFUL << 24U) | (0xFUL << 28U));
    GPIOB->AFR[0] |=  ((4UL << 24U) | (4UL << 28U));

    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;
    I2C1->CR2 = (I2C1->CR2 & ~I2C_CR2_FREQ_MASK) | 42UL;
    I2C1->CCR = 210UL;
    I2C1->TRISE = 43UL;
    I2C1->CR1 = I2C_CR1_PE;
}

bool i2c_write_reg(uint8_t addr7, uint8_t reg, const uint8_t *data, size_t len)
{
    size_t i;

    I2C1->CR1 |= I2C_CR1_START;
    if (!wait_set(&I2C1->SR1, I2C_SR1_SB)) {
        return false;
    }
    I2C1->DR = (uint32_t)(addr7 << 1);
    if (!wait_set(&I2C1->SR1, I2C_SR1_ADDR)) {
        return false;
    }
    i2c_clear_addr();

    if (!wait_set(&I2C1->SR1, I2C_SR1_TXE)) {
        return false;
    }
    I2C1->DR = reg;

    for (i = 0U; i < len; ++i) {
        if (!wait_set(&I2C1->SR1, I2C_SR1_TXE)) {
            return false;
        }
        I2C1->DR = data[i];
    }
    if (!wait_set(&I2C1->SR1, I2C_SR1_BTF)) {
        return false;
    }
    I2C1->CR1 |= I2C_CR1_STOP;
    return true;
}

bool i2c_read_reg(uint8_t addr7, uint8_t reg, uint8_t *data, size_t len)
{
    size_t i;

    if (len == 0U) {
        return true;
    }

    I2C1->CR1 |= I2C_CR1_START;
    if (!wait_set(&I2C1->SR1, I2C_SR1_SB)) {
        return false;
    }
    I2C1->DR = (uint32_t)(addr7 << 1);
    if (!wait_set(&I2C1->SR1, I2C_SR1_ADDR)) {
        return false;
    }
    i2c_clear_addr();

    if (!wait_set(&I2C1->SR1, I2C_SR1_TXE)) {
        return false;
    }
    I2C1->DR = reg;
    if (!wait_set(&I2C1->SR1, I2C_SR1_BTF)) {
        return false;
    }

    I2C1->CR1 |= I2C_CR1_START;
    if (!wait_set(&I2C1->SR1, I2C_SR1_SB)) {
        return false;
    }
    I2C1->DR = (uint32_t)((addr7 << 1) | 1U);
    if (!wait_set(&I2C1->SR1, I2C_SR1_ADDR)) {
        return false;
    }

    if (len == 1U) {
        I2C1->CR1 &= ~I2C_CR1_ACK;
        i2c_clear_addr();
        I2C1->CR1 |= I2C_CR1_STOP;
        if (!wait_set(&I2C1->SR1, I2C_SR1_RXNE)) {
            return false;
        }
        data[0] = (uint8_t)I2C1->DR;
        I2C1->CR1 |= I2C_CR1_ACK;
        return true;
    }

    I2C1->CR1 |= I2C_CR1_ACK;
    i2c_clear_addr();
    for (i = 0U; i < len; ++i) {
        if (i == (len - 1U)) {
            I2C1->CR1 &= ~I2C_CR1_ACK;
            I2C1->CR1 |= I2C_CR1_STOP;
        }
        if (!wait_set(&I2C1->SR1, I2C_SR1_RXNE)) {
            return false;
        }
        data[i] = (uint8_t)I2C1->DR;
    }
    I2C1->CR1 |= I2C_CR1_ACK;
    return true;
}
