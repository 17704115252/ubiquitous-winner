#ifndef STM32F4XX_MIN_H
#define STM32F4XX_MIN_H

#include <stdint.h>

#define __IO volatile

typedef struct {
    __IO uint32_t CR;
    __IO uint32_t PLLCFGR;
    __IO uint32_t CFGR;
    __IO uint32_t CIR;
    __IO uint32_t AHB1RSTR;
    __IO uint32_t AHB2RSTR;
    uint32_t RESERVED0[2];
    __IO uint32_t APB1RSTR;
    __IO uint32_t APB2RSTR;
    uint32_t RESERVED1[2];
    __IO uint32_t AHB1ENR;
    __IO uint32_t AHB2ENR;
    uint32_t RESERVED2[2];
    __IO uint32_t APB1ENR;
    __IO uint32_t APB2ENR;
    uint32_t RESERVED3[2];
    __IO uint32_t AHB1LPENR;
    __IO uint32_t AHB2LPENR;
    uint32_t RESERVED4[2];
    __IO uint32_t APB1LPENR;
    __IO uint32_t APB2LPENR;
    uint32_t RESERVED5[2];
    __IO uint32_t BDCR;
    __IO uint32_t CSR;
    uint32_t RESERVED6[2];
    __IO uint32_t SSCGR;
    __IO uint32_t PLLI2SCFGR;
} RCC_TypeDef;

typedef struct {
    __IO uint32_t ACR;
    __IO uint32_t KEYR;
    __IO uint32_t OPTKEYR;
    __IO uint32_t SR;
    __IO uint32_t CR;
    __IO uint32_t OPTCR;
} FLASH_TypeDef;

typedef struct {
    __IO uint32_t MODER;
    __IO uint32_t OTYPER;
    __IO uint32_t OSPEEDR;
    __IO uint32_t PUPDR;
    __IO uint32_t IDR;
    __IO uint32_t ODR;
    __IO uint32_t BSRR;
    __IO uint32_t LCKR;
    __IO uint32_t AFR[2];
} GPIO_TypeDef;

typedef struct {
    __IO uint32_t SR;
    __IO uint32_t DR;
    __IO uint32_t BRR;
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t CR3;
    __IO uint32_t GTPR;
} USART_TypeDef;

typedef struct {
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t OAR1;
    __IO uint32_t OAR2;
    __IO uint32_t DR;
    __IO uint32_t SR1;
    __IO uint32_t SR2;
    __IO uint32_t CCR;
    __IO uint32_t TRISE;
    __IO uint32_t FLTR;
} I2C_TypeDef;

typedef struct {
    __IO uint32_t SR;
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t SMPR1;
    __IO uint32_t SMPR2;
    __IO uint32_t JOFR1;
    __IO uint32_t JOFR2;
    __IO uint32_t JOFR3;
    __IO uint32_t JOFR4;
    __IO uint32_t HTR;
    __IO uint32_t LTR;
    __IO uint32_t SQR1;
    __IO uint32_t SQR2;
    __IO uint32_t SQR3;
    __IO uint32_t JSQR;
    __IO uint32_t JDR1;
    __IO uint32_t JDR2;
    __IO uint32_t JDR3;
    __IO uint32_t JDR4;
    __IO uint32_t DR;
} ADC_TypeDef;

#define PERIPH_BASE                 0x40000000UL
#define AHB1PERIPH_BASE             (PERIPH_BASE + 0x00020000UL)
#define APB1PERIPH_BASE             PERIPH_BASE
#define APB2PERIPH_BASE             (PERIPH_BASE + 0x00010000UL)

#define GPIOA                       ((GPIO_TypeDef *)(AHB1PERIPH_BASE + 0x0000UL))
#define GPIOB                       ((GPIO_TypeDef *)(AHB1PERIPH_BASE + 0x0400UL))
#define GPIOC                       ((GPIO_TypeDef *)(AHB1PERIPH_BASE + 0x0800UL))
#define RCC                         ((RCC_TypeDef *)(AHB1PERIPH_BASE + 0x3800UL))
#define FLASH                       ((FLASH_TypeDef *)0x40023C00UL)

#define USART1                      ((USART_TypeDef *)(APB2PERIPH_BASE + 0x1000UL))
#define USART2                      ((USART_TypeDef *)(APB1PERIPH_BASE + 0x4400UL))
#define I2C1                        ((I2C_TypeDef *)(APB1PERIPH_BASE + 0x5400UL))
#define ADC1                        ((ADC_TypeDef *)(APB2PERIPH_BASE + 0x2000UL))

#define SYST_CSR                    (*((__IO uint32_t *)0xE000E010UL))
#define SYST_RVR                    (*((__IO uint32_t *)0xE000E014UL))
#define SYST_CVR                    (*((__IO uint32_t *)0xE000E018UL))
#define SCB_CPACR                   (*((__IO uint32_t *)0xE000ED88UL))

#define RCC_AHB1ENR_GPIOAEN         (1UL << 0)
#define RCC_AHB1ENR_GPIOBEN         (1UL << 1)
#define RCC_AHB1ENR_GPIOCEN         (1UL << 2)
#define RCC_APB1ENR_USART2EN        (1UL << 17)
#define RCC_APB1ENR_I2C1EN          (1UL << 21)
#define RCC_APB2ENR_USART1EN        (1UL << 4)
#define RCC_APB2ENR_ADC1EN          (1UL << 8)

#define USART_SR_TXE                (1UL << 7)
#define USART_SR_TC                 (1UL << 6)
#define USART_SR_RXNE               (1UL << 5)
#define USART_CR1_UE                (1UL << 13)
#define USART_CR1_TE                (1UL << 3)
#define USART_CR1_RE                (1UL << 2)

#define I2C_CR1_PE                  (1UL << 0)
#define I2C_CR1_START               (1UL << 8)
#define I2C_CR1_STOP                (1UL << 9)
#define I2C_CR1_ACK                 (1UL << 10)
#define I2C_CR1_SWRST               (1UL << 15)
#define I2C_CR2_FREQ_MASK           0x3FUL
#define I2C_SR1_SB                  (1UL << 0)
#define I2C_SR1_ADDR                (1UL << 1)
#define I2C_SR1_BTF                 (1UL << 2)
#define I2C_SR1_RXNE                (1UL << 6)
#define I2C_SR1_TXE                 (1UL << 7)

#define ADC_CR2_ADON                (1UL << 0)
#define ADC_CR2_SWSTART             (1UL << 30)
#define ADC_SR_EOC                  (1UL << 1)

void SystemInit(void);
extern uint32_t SystemCoreClock;

#endif
