#ifndef ST7735S_UTILS_H
#define ST7735S_UTILS_H


#include <stdint.h>


static inline uint16_t ST7735S_Utils_RGB565(const uint8_t red, const uint8_t green, const uint8_t blue) {
    return (uint16_t)(((uint16_t)(red & 0xF8U) << 8U)
                    | ((uint16_t)(green & 0xFCU) << 3U) | (blue >> 3U));
}

#endif //
