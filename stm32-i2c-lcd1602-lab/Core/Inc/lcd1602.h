#ifndef LCD1602_H
#define LCD1602_H

#include "main.h"

#define LCD_I2C_ADDR (0x27 << 1)

#define LCD_RS         (1U << 0)
#define LCD_RW         (1U << 1)
#define LCD_EN         (1U << 2)
#define LCD_BACKLIGHT  (1U << 3)

void LCD_Init(void);
HAL_StatusTypeDef LCD_SendByte(uint8_t data);
void LCD_EnablePulse(uint8_t data);
void LCD_Write4Bits(uint8_t nibble);
void LCD_SendCommand(uint8_t command);
void LCD_SendData(uint8_t data);
void LCD_SendString(const char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);


#endif
