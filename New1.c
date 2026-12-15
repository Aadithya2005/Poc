uint8_t who_am_i = 0;
uint8_t found = 0;

HAL_StatusTypeDef result;

SSD1306_Init();

result = HAL_I2C_Mem_Read(&hi2c1, (0x68 << 1),
                          0x75, I2C_MEMADD_SIZE_8BIT,
                          &who_am_i, 1, 100);

if (result == HAL_OK && who_am_i == 0x68)
{
    found = 68;
}
else
{
    who_am_i = 0;

    result = HAL_I2C_Mem_Read(&hi2c1, (0x69 << 1),
                              0x75, I2C_MEMADD_SIZE_8BIT,
                              &who_am_i, 1, 100);

    if (result == HAL_OK && who_am_i == 0x68)
    {
        found = 69;
    }
}

SSD1306_Clear();

if (found == 68)
{
    SSD1306_WriteString(0, 0, "MPU FOUND");
    SSD1306_WriteString(0, 16, "ADDRESS 68");
}
else if (found == 69)
{
    SSD1306_WriteString(0, 0, "MPU FOUND");
    SSD1306_WriteString(0, 16, "ADDRESS 69");
}
else
{
    SSD1306_WriteString(0, 0, "MPU NOT FOUND");
    SSD1306_WriteString(0, 16, "CHECK WIRING");
}

SSD1306_UpdateScreen();
