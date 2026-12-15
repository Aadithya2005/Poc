
#ifndef SSD1306_H
#define SSD1306_H

#include "main.h"

void SSD1306_Init(void);
void SSD1306_Clear(void);
void SSD1306_WriteString(uint8_t x, uint8_t y, const char *str);
void SSD1306_UpdateScreen(void);

#endif
