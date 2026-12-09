#ifndef SPI_H
#define SPI_H

#include <stddef.h>
#include <stdint.h>

enum SPI1_Prescaler {
    SPI1_PRESCALER_DIV_2 = 0,
    SPI1_PRESCALER_DIV_4,
    SPI1_PRESCALER_DIV_8,
    SPI1_PRESCALER_DIV_16,
    SPI1_PRESCALER_DIV_32,
    SPI1_PRESCALER_DIV_64,
    SPI1_PRESCALER_DIV_128,
    SPI1_PRESCALER_DIV_256
};


void SPI1_Init(enum SPI1_Prescaler);

void SPI1_WriteByte(uint8_t value);

void SPI1_Write(const uint8_t *data, size_t size);

#endif
