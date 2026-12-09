#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>



struct Display {
    uint16_t width;
    uint16_t height;
    bool (*BeginWrite)(uint16_t x, uint16_t y, uint16_t width, uint16_t height);
    void (*Write)(const uint8_t *data, size_t size);
    void (*EndWrite)(void);
};

#endif
