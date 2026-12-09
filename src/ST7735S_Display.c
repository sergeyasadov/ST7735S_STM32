#include <ST7735S/ST7735S.h>
#include <ST7735S/ST7735S_Display.h>


const struct Display ST7735S_Display = {
    .width = ST7735S_WIDTH,
    .height = ST7735S_HEIGHT,
    .BeginWrite = ST7735S_BeginWrite,
    .Write = ST7735S_WriteData,
    .EndWrite = ST7735S_EndWrite
};
