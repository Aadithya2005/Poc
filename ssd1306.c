
#include "ssd1306.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

static uint8_t buffer[1024];

static const uint8_t font[26][5] =
{
    {0x7E,0x11,0x11,0x11,0x7E},
    {0x7F,0x49,0x49,0x49,0x36},
    {0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C},
    {0x7F,0x49,0x49,0x49,0x41},
    {0x7F,0x09,0x09,0x09,0x01},
    {0x3E,0x41,0x49,0x49,0x7A},
    {0x7F,0x08,0x08,0x08,0x7F},
    {0x00,0x41,0x7F,0x41,0x00},
    {0x20,0x40,0x41,0x3F,0x01},
    {0x7F,0x08,0x14,0x22,0x41},
    {0x7F,0x40,0x40,0x40,0x40},
    {0x7F,0x02,0x0C,0x02,0x7F},
    {0x7F,0x04,0x08,0x10,0x7F},
    {0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06},
    {0x3E,0x41,0x51,0x21,0x5E},
    {0x7F,0x09,0x19,0x29,0x46},
    {0x46,0x49,0x49,0x49,0x31},
    {0x01,0x01,0x7F,0x01,0x01},
    {0x3F,0x40,0x40,0x40,0x3F},
    {0x1F,0x20,0x40,0x20,0x1F},
    {0x3F,0x40,0x38,0x40,0x3F},
    {0x63,0x14,0x08,0x14,0x63},
    {0x07,0x08,0x70,0x08,0x07},
    {0x61,0x51,0x49,0x45,0x43}
};

static void WriteCommand(uint8_t cmd)
{
    uint8_t data[2] = {0x00, cmd};
    HAL_I2C_Master_Transmit(&hi2c1, 0x3C << 1, data, 2, 100);
}

static void WriteData(uint8_t *data, uint16_t size)
{
    uint8_t packet[17];

    packet[0] = 0x40;

    while (size > 0)
    {
        uint16_t count = size > 16 ? 16 : size;
        memcpy(&packet[1], data, count);

        HAL_I2C_Master_Transmit(&hi2c1, 0x3C << 1,
                                packet, count + 1, 100);

        data += count;
        size -= count;
    }
}

void SSD1306_Init(void)
{
    HAL_Delay(100);

    WriteCommand(0xAE);
    WriteCommand(0x20);
    WriteCommand(0x00);
    WriteCommand(0x40);
    WriteCommand(0xA1);
    WriteCommand(0xA8);
    WriteCommand(0x3F);
    WriteCommand(0xC8);
    WriteCommand(0xD3);
    WriteCommand(0x00);
    WriteCommand(0xDA);
    WriteCommand(0x12);
    WriteCommand(0xD5);
    WriteCommand(0x80);
    WriteCommand(0xD9);
    WriteCommand(0xF1);
    WriteCommand(0xDB);
    WriteCommand(0x30);
    WriteCommand(0x81);
    WriteCommand(0x7F);
    WriteCommand(0xA4);
    WriteCommand(0xA6);
    WriteCommand(0x8D);
    WriteCommand(0x14);
    WriteCommand(0xAF);

    SSD1306_Clear();
}

void SSD1306_Clear(void)
{
    memset(buffer, 0, sizeof(buffer));
}

void SSD1306_WriteString(uint8_t x, uint8_t y, const char *str)
{
    while (*str && x <= 122)
    {
        char c = *str++;

        if (c >= 'a' && c <= 'z')
            c -= 32;

        if (c >= 'A' && c <= 'Z')
        {
            uint8_t index = c - 'A';

            for (uint8_t col = 0; col < 5; col++)
            {
                for (uint8_t row = 0; row < 7; row++)
                {
                    if (font[index][col] & (1 << row))
                    {
                        uint8_t px = x + col;
                        uint8_t py = y + row;

                        if (px < 128 && py < 64)
                            buffer[px + (py / 8) * 128] |=
                                (1 << (py % 8));
                    }
                }
            }
        }

        x += 6;
    }
}

void SSD1306_UpdateScreen(void)
{
    for (uint8_t page = 0; page < 8; page++)
    {
        WriteCommand(0xB0 + page);
        WriteCommand(0x00);
        WriteCommand(0x10);

        WriteData(&buffer[page * 128], 128);
    }
}
