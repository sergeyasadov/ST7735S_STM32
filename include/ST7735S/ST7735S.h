#ifndef ST7735S_H
#define ST7735S_H


#include <stddef.h>
#include <stdint.h>


struct ST7735S {
    struct {
        uint8_t* data;
        uint16_t x;
        uint16_t y;
        uint16_t width;
        uint16_t height;
        size_t  data_size;
    } Draw;

    struct {
        void (*Init)(void);
        void (*Reset)(uint32_t asserted);
        void (*DelayMs)(uint32_t ms);
        void (*Select)(uint32_t selected);
        void (*Write)(const uint8_t* data, size_t size);
        void (*DataMode)(uint8_t data);
    } SPI;
};


void ST7735S_Init(struct ST7735S*);

void ST7735S_SetEnabled(const struct ST7735S*, const uint32_t enabled);

void ST7735S_Write(const struct ST7735S*);

uint32_t ST7735S_BeginWrite(const struct ST7735S*);

void ST7735S_WriteData(const struct ST7735S*);

void ST7735S_EndWrite(const struct ST7735S*);


#endif
