#include "SPI1.h"

#include <stm32f0xx.h>


static void p_SPI1_WaitIdle(void)
{
    while ((SPI1->SR & SPI_SR_FTLVL) != 0U);
    while ((SPI1->SR & SPI_SR_BSY) != 0U);
}

static inline void p_SPI1_PushByte(uint8_t value)
{
    while ((SPI1->SR & SPI_SR_TXE) == 0U);
    *(__IO uint8_t *)&SPI1->DR = value;
}

void SPI1_Init(enum SPI1_Prescaler prescaler)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    (void)RCC->AHBENR;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    (void)RCC->APB2ENR;

    RCC->APB2RSTR |= RCC_APB2RSTR_SPI1RST;
    RCC->APB2RSTR &= ~RCC_APB2RSTR_SPI1RST;

    GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL5 | GPIO_AFRL_AFSEL7);
    GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_5 | GPIO_OTYPER_OT_7);
    GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEEDR5 | GPIO_OSPEEDR_OSPEEDR7;
    GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPDR5 | GPIO_PUPDR_PUPDR7);

    SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI
              | SPI_CR1_BIDIMODE | SPI_CR1_BIDIOE
              | ((uint32_t)prescaler << SPI_CR1_BR_Pos);
    SPI1->CR2 = SPI_CR2_DS_0 | SPI_CR2_DS_1 | SPI_CR2_DS_2;
    SPI1->CR1 |= SPI_CR1_SPE;

    GPIOA->MODER = (GPIOA->MODER & ~(GPIO_MODER_MODER5 | GPIO_MODER_MODER7))
                 | GPIO_MODER_MODER5_1 | GPIO_MODER_MODER7_1;
}

void SPI1_WriteByte(uint8_t value)
{
    p_SPI1_PushByte(value);
    p_SPI1_WaitIdle();
}

void SPI1_Write(const uint8_t *data, size_t size)
{
    if (size == 0U)
        return;

    do {
        p_SPI1_PushByte(*data++);
    } while (--size != 0U);

    p_SPI1_WaitIdle();
}
