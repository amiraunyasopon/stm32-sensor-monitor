#include "oled.h"

static I2C_HandleTypeDef *bus;   // set later by OLED_Init

static HAL_StatusTypeDef oled_cmd(uint8_t cmd)
{
    return HAL_I2C_Mem_Write(bus, OLED_ADDR,
                             0x00, I2C_MEMADD_SIZE_8BIT,  // 0x00 = "command follows"
                             &cmd, 1,                     // send one byte
                             10);                         // give up after 10 ms
}

HAL_StatusTypeDef OLED_Init(I2C_HandleTypeDef *hi2c)
{
    static const uint8_t setup[] = {
        0xAE,        // display off while configuring
        0xD5, 0x80,  // display clock
        0xA8, 0x3F,  // 64 rows
        0xD3, 0x00,  // no vertical offset
        0x40,        // start at line 0
        0x8D, 0x14,  // charge pump on (powers the pixels)
        0x20, 0x00,  // horizontal addressing mode
        0xA1,        // flip left-right
        0xC8,        // flip top-bottom
        0xDA, 0x12,  // row wiring for 128x64
        0x81, 0xCF,  // contrast
        0xD9, 0xF1,  // pre-charge timing
        0xDB, 0x40,  // voltage level for "off" rows
        0xA4,        // show what's in screen memory
        0xA6,        // normal, not inverted
        0xAF         // display on
    };

    bus = hi2c;
    HAL_Delay(100);  // let the screen power up

    for (uint32_t i = 0; i < sizeof setup; i++)
    {
        HAL_StatusTypeDef status = oled_cmd(setup[i]);
        if (status != HAL_OK)
            return status;   // stop at the first failure
    }
    return HAL_OK;
}
