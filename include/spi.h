#ifndef SPI_H
#define SPI_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    SPI1_DIV_2 = 0,
    SPI1_DIV_4,
    SPI1_DIV_8,
    SPI1_DIV_16,
    SPI1_DIV_32,
    SPI1_DIV_64,
    SPI1_DIV_128,
    SPI1_DIV_256
} spi1_prescaler_t;

/*
 * SPI1 master, transmit only: PA5 = SCK, PA7 = MOSI (AF0).
 * Mode 0, 8-bit frames, MSB first. CS is managed by the caller.
 * SCK = PCLK / divider; choose a valid enum value and respect the MCU/device
 * frequency limits (STM32F030 SPI: 18 MHz maximum).
 * Call once before writing, with all connected devices deselected.
 */
void spi1_init(spi1_prescaler_t prescaler);

/*
 * Blocking writes: return after the FIFO and shift register are empty,
 * so the caller may immediately change CS or DC.
 * No timeout; SPI1 must remain enabled and clocked. Calls must be serialized
 * (including interrupts); this module exclusively owns SPI1, PA5 and PA7.
 */
void spi1_write_byte(uint8_t value);

/* data must contain size readable bytes; size == 0 is a no-op (NULL allowed). */
void spi1_write(const uint8_t *data, size_t size);

#endif
