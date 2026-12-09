#include <Graphics/Graphics.h>

enum {
    FILL_BLOCK_PIXELS = 32
};


void Graphics_FillRect(const struct Display *display, uint16_t x, uint16_t y,
                       uint16_t width, uint16_t height, uint16_t color)
{
    if (x >= display->width || y >= display->height
        || width == 0U || height == 0U)
        return;

    if (width > display->width - x)
        width = (uint16_t)(display->width - x);

    if (height > display->height - y)
        height = (uint16_t)(display->height - y);

    if (!display->BeginWrite(x, y, width, height))
        return;

    uint8_t block[FILL_BLOCK_PIXELS * 2U];
    for (size_t i = 0U; i < sizeof(block); i += 2U) {
        block[i] = (uint8_t)(color >> 8U);
        block[i + 1U] = (uint8_t)color;
    }

    uint32_t remaining = (uint32_t)width * height;
    while (remaining != 0U) {
        const uint32_t count = remaining < FILL_BLOCK_PIXELS
                             ? remaining : FILL_BLOCK_PIXELS;
        display->Write(block, (size_t)count * 2U);
        remaining -= count;
    }
    display->EndWrite();
}

void Graphics_FillScreen(const struct Display *display, uint16_t color)
{
    Graphics_FillRect(display, 0U, 0U, display->width, display->height, color);
}
