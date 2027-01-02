#ifndef OLED_H
#define OLED_H

#include "main.h"

#define OLED_ADDR (0x3C << 1)

HAL_StatusTypeDef OLED_Init(I2C_HandleTypeDef *hi2c);
void OLED_Clear(void);                 // blank the framebuffer
void OLED_Fill(void);                  // set every pixel
void OLED_DrawString(uint8_t x, uint8_t page, const char *s);
HAL_StatusTypeDef OLED_Update(void);   // send framebuffer to screen

#endif
