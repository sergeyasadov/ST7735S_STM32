#ifndef ST7735S_GPIO_H
#define ST7735S_GPIO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


void ST7735S_GPIO_Init(void);
void ST7735S_GPIO_Select(bool selected);
void ST7735S_GPIO_DataMode(bool data);
void ST7735S_GPIO_Reset(bool asserted);
void ST7735S_GPIO_Write(const uint8_t *data, size_t size);
void ST7735S_GPIO_DelayMs(uint32_t milliseconds);


#endif
