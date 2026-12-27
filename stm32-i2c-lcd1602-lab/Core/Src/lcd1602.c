#include "lcd1602.h"

extern I2C_HandleTypeDef hi2c1;

HAL_StatusTypeDef LCD_SendByte(uint8_t data)
{
    return HAL_I2C_Master_Transmit(
        &hi2c1,
        LCD_I2C_ADDR,
        &data,
        1,
        HAL_MAX_DELAY
    );
}

void LCD_EnablePulse(uint8_t data)
{
    uint8_t value = data | LCD_EN;

    LCD_SendByte(value);
    HAL_Delay(1);

    value &= ~LCD_EN;

    LCD_SendByte(value);
    HAL_Delay(1);
}


//nibble = 1010 1111
//       & 1111 0000
//       -----------
//         1010 0000
void LCD_Write4Bits(uint8_t nibble)
{
    uint8_t data = (nibble & 0xF0) | LCD_BACKLIGHT;

    LCD_SendByte(data);
    LCD_EnablePulse(data);
}

void LCD_SendCommand(uint8_t command)
{
    uint8_t high_nibble = command & 0xF0;
    uint8_t low_nibble = (command << 4) & 0xF0;

    LCD_Write4Bits(high_nibble);
    LCD_Write4Bits(low_nibble);
}

void LCD_Init(void)
{
    HAL_Delay(50);

    // Configure LCD to 4-bit mode
    LCD_Write4Bits(0x30);
    HAL_Delay(5);

    LCD_Write4Bits(0x30);
    HAL_Delay(1);

    LCD_Write4Bits(0x30);
    HAL_Delay(1);

    LCD_Write4Bits(0x20);
    HAL_Delay(1);

    // Configure display
    LCD_SendCommand(0x28);  // 4-bit, 2 lines, 5x8 font
    LCD_SendCommand(0x0C);  // Display ON, cursor OFF
    LCD_SendCommand(0x06);  // Entry mode: increment
    LCD_SendCommand(0x01);  // Clear display

    HAL_Delay(2);
}

void LCD_SendData(uint8_t data)
{
    uint8_t high_nibble = data & 0xF0;
    uint8_t low_nibble = (data << 4) & 0xF0;

    uint8_t high_data = high_nibble | LCD_RS | LCD_BACKLIGHT;
    uint8_t low_data = low_nibble | LCD_RS | LCD_BACKLIGHT;

    LCD_SendByte(high_data);
    LCD_EnablePulse(high_data);

    LCD_SendByte(low_data);
    LCD_EnablePulse(low_data);
}

void LCD_SendString(const char *str)
{
    while (*str)
    {
        LCD_SendData((uint8_t)*str);
        str++;
    }
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address;

    if (row > 1 || col > 15)
    {
        return;
    }

    if (row == 0)
    {
        address = 0x00 + col;
    }
    else
    {
        address = 0x40 + col;
    }

    LCD_SendCommand(0x80 | address);
}

