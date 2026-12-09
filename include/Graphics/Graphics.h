#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <Display.h>

#define GRAPHICS_BLACK 0x0000U
#define GRAPHICS_RED   0xF800U
#define GRAPHICS_GREEN 0x07E0U
#define GRAPHICS_BLUE  0x001FU
#define GRAPHICS_WHITE 0xFFFFU


/* display must reference a valid RGB565 surface. Rectangles are clipped to
 * its right/bottom edges; empty/outside rectangles produce no bus traffic.
 */
void Graphics_FillRect(const struct Display *display, uint16_t x, uint16_t y,
                       uint16_t width, uint16_t height, uint16_t color);

void Graphics_FillScreen(const struct Display *display, uint16_t color);

#endif
