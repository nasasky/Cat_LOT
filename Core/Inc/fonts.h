#ifndef _FONTS_H
#define _FONTS_H

#include <stdint.h>

typedef struct {
    const uint8_t *data;
    uint16_t width;
    uint16_t height;
} FontDef;

typedef struct {
    const char utf8[4];      // UTF-8 编码（最多 3 字节 + '\0'）
    const uint8_t data[32];  // 16x16 点阵，逐行式、高位在左（每行 2 字节）
} ChineseFont16;

extern FontDef Font_7x10;
extern const ChineseFont16 Font_CN_16x16[];
extern const uint16_t Font_CN_16x16_Count;

#endif
