#ifndef _SSD1306_H
#define _SSD1306_H

#include "stm32f1xx_hal.h"
#include "fonts.h"

#define SSD1306_WIDTH 128
#define SSD1306_HEIGHT 64

typedef enum {
    Black = 0x00,
    White = 0x01
} SSD1306_COLOR;

typedef struct {
    uint16_t CurrentX;
    uint16_t CurrentY;
    uint8_t Inverted;
    uint8_t Initialized;
} SSD1306_t;

void ssd1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color);
void ssd1306_Init(I2C_HandleTypeDef *hi2c);
void ssd1306_Fill(SSD1306_COLOR color);
void ssd1306_Clear(void);
void ssd1306_UpdateScreen(I2C_HandleTypeDef *hi2c);
void ssd1306_SetCursor(uint8_t x, uint8_t y);
void ssd1306_SetContrast(I2C_HandleTypeDef *hi2c, uint8_t contrast);
void ssd1306_SetOrientation(I2C_HandleTypeDef *hi2c, uint8_t flip_180);

void ssd1306_DrawHLine(uint8_t x, uint8_t y, uint8_t w, SSD1306_COLOR color);
void ssd1306_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, SSD1306_COLOR color);
void ssd1306_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_COLOR color);
void ssd1306_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, SSD1306_COLOR color);
void ssd1306_DrawBitmap(uint8_t x, uint8_t y, const uint8_t *bitmap, uint8_t w, uint8_t h, SSD1306_COLOR color);

char ssd1306_WriteChar(char ch, FontDef Font, SSD1306_COLOR color);
char ssd1306_WriteString(const char* str, FontDef Font, SSD1306_COLOR color);
uint8_t ssd1306_WriteChinese16(const char *utf8_char, SSD1306_COLOR color);
void ssd1306_WriteText(const char *utf8_str, SSD1306_COLOR color);

#endif
