#include "spi.h"

#include <stm32f0xx.h>

static void spi1_wait_idle(void)
{
    /* TXE alone does not mean the STM32F0 transmit FIFO is empty. */
    while ((SPI1->SR & SPI_SR_FTLVL) != 0U) {
    }
    while ((SPI1->SR & SPI_SR_BSY) != 0U) {
    }
}

static inline void spi1_push_byte(uint8_t value)
{
    while ((SPI1->SR & SPI_SR_TXE) == 0U) {
    }

    /* Byte access avoids packing an unintended second frame into the FIFO. */
    *(__IO uint8_t *)&SPI1->DR = value;
}

void spi1_init(spi1_prescaler_t prescaler)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    (void)RCC->AHBENR;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    (void)RCC->APB2ENR;

    RCC->APB2RSTR |= RCC_APB2RSTR_SPI1RST;
    RCC->APB2RSTR &= ~RCC_APB2RSTR_SPI1RST;

    /* AF0, push-pull, high speed, no pulls; preserve all other GPIO pins. */
    GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL5 | GPIO_AFRL_AFSEL7);
    GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_5 | GPIO_OTYPER_OT_7);
    GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEEDR5 | GPIO_OSPEEDR_OSPEEDR7;
    GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPDR5 | GPIO_PUPDR_PUPDR7);

    /* One-line output mode disables reception, avoiding RX FIFO overruns. */
    SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI
              | SPI_CR1_BIDIMODE | SPI_CR1_BIDIOE
              | ((uint32_t)prescaler << SPI_CR1_BR_Pos);
    SPI1->CR2 = SPI_CR2_DS_0 | SPI_CR2_DS_1 | SPI_CR2_DS_2;
    SPI1->CR1 |= SPI_CR1_SPE;

    /* Connect the pins after configuring the idle clock polarity. */
    GPIOA->MODER = (GPIOA->MODER & ~(GPIO_MODER_MODER5 | GPIO_MODER_MODER7))
                 | GPIO_MODER_MODER5_1 | GPIO_MODER_MODER7_1;
}

void spi1_write_byte(uint8_t value)
{
    spi1_push_byte(value);
    spi1_wait_idle();
}

void spi1_write(const uint8_t *data, size_t size)
{
    if (size == 0U) {
        return;
    }

    do {
        spi1_push_byte(*data++);
    } while (--size != 0U);

    spi1_wait_idle();
}
