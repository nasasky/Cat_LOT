#include "ssd1306.h"
#include <string.h>

static uint8_t SSD1306_Buffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];
static SSD1306_t SSD1306;

static void ssd1306_WriteCommand(I2C_HandleTypeDef *hi2c, uint8_t command)
{
    uint8_t data[2] = {0x00, command};
    HAL_I2C_Master_Transmit(hi2c, 0x78, data, 2, HAL_MAX_DELAY);
}

void ssd1306_Init(I2C_HandleTypeDef *hi2c)
{
    HAL_Delay(100);

    ssd1306_WriteCommand(hi2c, 0xAE);
    ssd1306_WriteCommand(hi2c, 0x20);
    ssd1306_WriteCommand(hi2c, 0x00);
    ssd1306_WriteCommand(hi2c, 0xB0);
    ssd1306_WriteCommand(hi2c, 0xC8);
    ssd1306_WriteCommand(hi2c, 0x00);
    ssd1306_WriteCommand(hi2c, 0x10);
    ssd1306_WriteCommand(hi2c, 0x40);
    ssd1306_WriteCommand(hi2c, 0x81);
    ssd1306_WriteCommand(hi2c, 0xFF);
    ssd1306_WriteCommand(hi2c, 0xA1);
    ssd1306_WriteCommand(hi2c, 0xA6);
    ssd1306_WriteCommand(hi2c, 0xA8);
    ssd1306_WriteCommand(hi2c, 0x3F);
    ssd1306_WriteCommand(hi2c, 0xA4);
    ssd1306_WriteCommand(hi2c, 0xD3);
    ssd1306_WriteCommand(hi2c, 0x00);
    ssd1306_WriteCommand(hi2c, 0xD5);
    ssd1306_WriteCommand(hi2c, 0x80);
    ssd1306_WriteCommand(hi2c, 0xD9);
    ssd1306_WriteCommand(hi2c, 0xF1);
    ssd1306_WriteCommand(hi2c, 0xDA);
    ssd1306_WriteCommand(hi2c, 0x12);
    ssd1306_WriteCommand(hi2c, 0xDB);
    ssd1306_WriteCommand(hi2c, 0x40);
    ssd1306_WriteCommand(hi2c, 0x8D);
    ssd1306_WriteCommand(hi2c, 0x14);
    ssd1306_WriteCommand(hi2c, 0xAF);

    SSD1306.CurrentX = 0;
    SSD1306.CurrentY = 0;
    SSD1306.Initialized = 1;
}

void ssd1306_Fill(SSD1306_COLOR color)
{
    memset(SSD1306_Buffer, (color == Black) ? 0x00 : 0xFF, sizeof(SSD1306_Buffer));
}

void ssd1306_Clear(void)
{
    ssd1306_Fill(Black);
    ssd1306_SetCursor(0, 0);
}

void ssd1306_SetContrast(I2C_HandleTypeDef *hi2c, uint8_t contrast)
{
    ssd1306_WriteCommand(hi2c, 0x81);
    ssd1306_WriteCommand(hi2c, contrast);
}

void ssd1306_SetOrientation(I2C_HandleTypeDef *hi2c, uint8_t flip_180)
{
    if (flip_180)
    {
        ssd1306_WriteCommand(hi2c, 0xC0);
        ssd1306_WriteCommand(hi2c, 0xA0);
    }
    else
    {
        ssd1306_WriteCommand(hi2c, 0xC8);
        ssd1306_WriteCommand(hi2c, 0xA1);
    }
}

void ssd1306_UpdateScreen(I2C_HandleTypeDef *hi2c)
{
    uint8_t i;

    for(i = 0; i < 8; i++)
    {
        ssd1306_WriteCommand(hi2c, 0xB0 + i);
        ssd1306_WriteCommand(hi2c, 0x00);
        ssd1306_WriteCommand(hi2c, 0x10);

        uint8_t data[129];
        data[0] = 0x40;
        memcpy(&data[1], &SSD1306_Buffer[i * SSD1306_WIDTH], SSD1306_WIDTH);
        HAL_I2C_Master_Transmit(hi2c, 0x78, data, 129, HAL_MAX_DELAY);
    }
}

void ssd1306_SetCursor(uint8_t x, uint8_t y)
{
    SSD1306.CurrentX = x;
    SSD1306.CurrentY = y;
}

void ssd1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color)
{
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT)
        return;

    if (color == White)
        SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] |= 1 << (y % 8);
    else
        SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] &= ~(1 << (y % 8));
}

void ssd1306_DrawHLine(uint8_t x, uint8_t y, uint8_t w, SSD1306_COLOR color)
{
    uint8_t i;
    for (i = 0; i < w; i++)
    {
        ssd1306_DrawPixel(x + i, y, color);
    }
}

void ssd1306_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, SSD1306_COLOR color)
{
    int16_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int16_t sx = (x0 < x1) ? 1 : -1;
    int16_t dy = -((y1 > y0) ? (y1 - y0) : (y0 - y1));
    int16_t sy = (y0 < y1) ? 1 : -1;
    int16_t err = dx + dy;

    while (1)
    {
        ssd1306_DrawPixel((uint8_t)x0, (uint8_t)y0, color);
        if (x0 == x1 && y0 == y1)
            break;
        int16_t e2 = 2 * err;
        if (e2 >= dy)
        {
            err += dy;
            x0 = (uint8_t)((int16_t)x0 + sx);
        }
        if (e2 <= dx)
        {
            err += dx;
            y0 = (uint8_t)((int16_t)y0 + sy);
        }
    }
}

void ssd1306_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_COLOR color)
{
    uint8_t i;
    if (w == 0 || h == 0)
        return;

    ssd1306_DrawHLine(x, y, w, color);
    ssd1306_DrawHLine(x, y + h - 1, w, color);
    for (i = 0; i < h; i++)
    {
        ssd1306_DrawPixel(x, y + i, color);
        ssd1306_DrawPixel(x + w - 1, y + i, color);
    }
}

void ssd1306_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_COLOR color)
{
    uint8_t j;
    for (j = 0; j < h; j++)
    {
        ssd1306_DrawHLine(x, y + j, w, color);
    }
}

void ssd1306_DrawBitmap(uint8_t x, uint8_t y, const uint8_t *bitmap, uint8_t w, uint8_t h, SSD1306_COLOR color)
{
    uint8_t byte_width = (w + 7) / 8;
    uint8_t i, j;

    for (j = 0; j < h; j++)
    {
        for (i = 0; i < w; i++)
        {
            uint8_t b = bitmap[j * byte_width + (i / 8)];
            if (b & (0x80 >> (i % 8)))
                ssd1306_DrawPixel(x + i, y + j, color);
            else
                ssd1306_DrawPixel(x + i, y + j, (SSD1306_COLOR)!color);
        }
    }
}

char ssd1306_WriteChar(char ch, FontDef Font, SSD1306_COLOR color)
{
    uint32_t i, b, j;

    if (ch < 32 || ch > 'Z')
        ch = ' ';

    if (SSD1306.CurrentX + Font.width > SSD1306_WIDTH ||
        SSD1306.CurrentY + Font.height > SSD1306_HEIGHT)
    {
        return 0;
    }

    for (i = 0; i < Font.height; i++)
    {
        b = Font.data[(ch - 32) * Font.height + i];

        for (j = 0; j < Font.width; j++)
        {
            if (b & (1 << (Font.width - 1 - j)))
                ssd1306_DrawPixel(SSD1306.CurrentX + j,
                                  SSD1306.CurrentY + i, color);
            else
                ssd1306_DrawPixel(SSD1306.CurrentX + j,
                                  SSD1306.CurrentY + i,
                                  (SSD1306_COLOR)!color);
        }
    }

    SSD1306.CurrentX += Font.width;
    return ch;
}

char ssd1306_WriteString(const char* str, FontDef Font, SSD1306_COLOR color)
{
    while (*str)
    {
        if (ssd1306_WriteChar(*str, Font, color) == 0)
            return *str;
        str++;
    }
    return *str;
}

uint8_t ssd1306_WriteChinese16(const char *utf8_char, SSD1306_COLOR color)
{
    uint16_t i;

    if (SSD1306.CurrentX + 16 > SSD1306_WIDTH ||
        SSD1306.CurrentY + 16 > SSD1306_HEIGHT)
    {
        return 0;
    }

    for (i = 0; i < Font_CN_16x16_Count; i++)
    {
        if (strncmp(utf8_char, Font_CN_16x16[i].utf8, 3) == 0)
        {
            ssd1306_DrawBitmap((uint8_t)SSD1306.CurrentX,
                               (uint8_t)SSD1306.CurrentY,
                               Font_CN_16x16[i].data,
                               16, 16, color);
            SSD1306.CurrentX += 16;
            return 1;
        }
    }

    // 未找到字模时绘制占位方框，方便排查缺失汉字
    ssd1306_DrawRect((uint8_t)SSD1306.CurrentX, (uint8_t)SSD1306.CurrentY, 15, 16, color);
    SSD1306.CurrentX += 16;
    return 0;
}

void ssd1306_WriteText(const char *utf8_str, SSD1306_COLOR color)
{
    while (*utf8_str)
    {
        uint8_t c = (uint8_t)*utf8_str;
        if ((c & 0x80) == 0)
        {
            // ASCII 字符（与 16px 中文垂直居中对齐）
            uint16_t saved_y = SSD1306.CurrentY;
            SSD1306.CurrentY = saved_y + 3;
            ssd1306_WriteChar((char)c, Font_7x10, color);
            SSD1306.CurrentY = saved_y;
            utf8_str++;
        }
        else if ((c & 0xF0) == 0xE0)
        {
            // 3 字节 UTF-8 汉字
            ssd1306_WriteChinese16(utf8_str, color);
            if (utf8_str[1] == '\0' || utf8_str[2] == '\0')
                break;
            utf8_str += 3;
        }
        else
        {
            utf8_str++;
        }
    }
}
