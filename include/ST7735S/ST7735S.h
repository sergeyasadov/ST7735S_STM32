#ifndef ST7735S_H
#define ST7735S_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ST7735S_WIDTH  128U
#define ST7735S_HEIGHT 160U

void ST7735S_Init(void);

void ST7735S_SetEnabled(bool enabled);

/* Opens a pixel stream. Invalid/empty windows return false without bus traffic.
 * The entire window must fit the screen; clipping belongs to the drawing layer.
 */
bool ST7735S_BeginWrite(uint16_t x, uint16_t y, uint16_t width, uint16_t height);

/* After a successful BeginWrite, send exactly width * height RGB565 pixels,
 * high byte first, then call EndWrite. Writes are synchronous; data may be
 * reused on return. Do not interleave any other driver calls in a stream.
 * size is in bytes; data must be readable for size bytes (NULL for size 0).
 */
void ST7735S_WriteData(const uint8_t *data, size_t size);

void ST7735S_EndWrite(void);

#endif
