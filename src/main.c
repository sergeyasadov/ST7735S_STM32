#include <ST7735S/ST7735S.h>
#include <ST7735S/ST7735S_Display.h>
#include <Graphics/Graphics.h>

#include <stm32f0xx.h>

int main(void)
{
    ST7735S_Init();

    for (;;) {
        for(uint16_t i = 0; i < 0xFFFFU; i++) {
            Graphics_FillScreen(&ST7735S_Display, i);
            ST7735S_SetEnabled(true);
        }
    }
}
