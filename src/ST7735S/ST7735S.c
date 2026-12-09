#include <ST7735S/ST7735S.h>
#include <ST7735S/ST7735S_Config.h>
#include <ST7735S/ST7735S_GPIO.h>

enum {
    CMD_SLPOUT = 0x11,
    CMD_NORON = 0x13,
    CMD_INVOFF = 0x20,
    CMD_INVON = 0x21,
    CMD_DISPOFF = 0x28,
    CMD_DISPON = 0x29,
    CMD_CASET = 0x2A,
    CMD_RASET = 0x2B,
    CMD_MADCTL = 0x36,
    CMD_COLMOD = 0x3A,
    CMD_FRMCTR1 = 0xB1,
    CMD_FRMCTR2 = 0xB2,
    CMD_FRMCTR3 = 0xB3,
    CMD_INVCTR = 0xB4,
    CMD_PWCTR1 = 0xC0,
    CMD_PWCTR2 = 0xC1,
    CMD_PWCTR3 = 0xC2,
    CMD_PWCTR4 = 0xC3,
    CMD_PWCTR5 = 0xC4,
    CMD_VMCTR1 = 0xC5,
    MADCTL_MY = 0x80,
    MADCTL_MX = 0x40,
    MADCTL_BGR = 0x08,
    PIXEL_FORMAT_RGB565 = 0x05,
    CMD_RAMWR = 0x2Cd
};


static const uint8_t p_init_sequence[] = {
    CMD_FRMCTR1, 3, 0x01, 0x2C, 0x2D,
    CMD_FRMCTR2, 3, 0x01, 0x2C, 0x2D,
    CMD_FRMCTR3, 6, 0x01, 0x2C, 0x2D, 0x01, 0x2C, 0x2D,
    CMD_INVCTR,  1, 0x07,
    CMD_PWCTR1,  3, 0xA2, 0x02, 0x84,
    CMD_PWCTR2,  1, 0xC5,
    CMD_PWCTR3,  2, 0x0A, 0x00,
    CMD_PWCTR4,  2, 0x8A, 0x2A,
    CMD_PWCTR5,  2, 0x8A, 0xEE,
    CMD_VMCTR1,  1, 0x0E,
    CMD_MADCTL,  1, MADCTL_MY | MADCTL_MX | (ST7735S_BGR ? MADCTL_BGR : 0),
    CMD_COLMOD,  1, PIXEL_FORMAT_RGB565,
    ST7735S_INVERT ? CMD_INVON : CMD_INVOFF, 0,
    CMD_NORON,   0
};


static void p_ST7735S_WriteCommand(const struct ST7735S* st7735s, uint8_t command, const uint8_t *data, size_t size) {
    st7735s->SPI.DataMode(false);
    st7735s->SPI.Write(&command, 1U);
    if (size != 0U) {
        st7735s->SPI.DataMode(true);
        st7735s->SPI.Write(data, size);
    }
}

static void p_ST7735S_WriteRange(const struct ST7735S* st7735s, uint8_t command, uint16_t start, uint16_t end) {
    const uint8_t data[] = {
        (uint8_t)(start >> 8U), (uint8_t)start,
        (uint8_t)(end >> 8U), (uint8_t)end
    };
    p_ST7735S_WriteCommand(st7735s, command, data, sizeof(data));
}


void ST7735S_Init(struct ST7735S* st7735s) {
    st7735s->SPI.Init();
    st7735s->SPI.DelayMs(10U);
    st7735s->SPI.Reset(true);
    st7735s->SPI.DelayMs(10U);
    st7735s->SPI.Reset(false);
    st7735s->SPI.DelayMs(150U);

    st7735s->SPI.Select(true);
    p_ST7735S_WriteCommand(st7735s, CMD_SLPOUT, NULL, 0U);
    st7735s->SPI.Select(false);
    st7735s->SPI.DelayMs(150U);

    st7735s->SPI.Select(true);
    for (size_t i = 0U; i < sizeof(p_init_sequence);) {
        const uint8_t command = p_init_sequence[i++];
        const uint8_t size = p_init_sequence[i++];
        p_ST7735S_WriteCommand(st7735s, command, &p_init_sequence[i], size);
        i += size;
    }
    st7735s->SPI.Select(false);
    st7735s->SPI.DelayMs(10U);
}

void ST7735S_SetEnabled(const struct ST7735S* st7735s, const uint32_t enabled) {
    st7735s->SPI.Select(true);
    p_ST7735S_WriteCommand(st7735s, enabled ? CMD_DISPON : CMD_DISPOFF, NULL, 0U);
    st7735s->SPI.Select(false);
}

uint32_t ST7735S_BeginWrite(const struct ST7735S* st7735s) {
    if (st7735s->Draw.x >= ST7735S_WIDTH || st7735s->Draw.y >= ST7735S_HEIGHT
        || st7735s->Draw.width == 0U || st7735s->Draw.height == 0U
        || st7735s->Draw.width > ST7735S_WIDTH - st7735s->Draw.x || st7735s->Draw.height > ST7735S_HEIGHT - st7735s->Draw.y)
        return 0;

    const uint16_t x_start = (uint16_t)(st7735s->Draw.x + ST7735S_X_OFFSET);
    const uint16_t y_start = (uint16_t)(st7735s->Draw.y + ST7735S_Y_OFFSET);
    st7735s->SPI.Select(true);
    p_ST7735S_WriteRange(st7735s, CMD_CASET, x_start, (uint16_t)(x_start + st7735s->Draw.width - 1U));
    p_ST7735S_WriteRange(st7735s, CMD_RASET, y_start, (uint16_t)(y_start + st7735s->Draw.height - 1U));
    p_ST7735S_WriteCommand(st7735s, CMD_RAMWR, NULL, 0U);
    st7735s->SPI.DataMode(true);
    return 1;
}


void ST7735S_WriteData(const struct ST7735S* st7735s) {
    if (st7735s->Draw.data_size == 0U)
        return;

    st7735s->SPI.Write(st7735s->Draw.data, st7735s->Draw.data_size);
}


void ST7735S_EndWrite(const struct ST7735S* st7735s) {
    st7735s->SPI.Select(false);
}


void ST7735S_Write(const struct ST7735S* st7735s) {
    ST7735S_BeginWrite(st7735s);

    ST7735S_WriteData(st7735s);

    ST7735S_EndWrite(st7735s);
}
