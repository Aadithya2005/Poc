uint8_t who_am_i = 0;
uint8_t wake_up = 0;

HAL_StatusTypeDef result;

result = HAL_I2C_Mem_Read(&hi2c1,
                          (0x68 << 1),
                          0x75,
                          I2C_MEMADD_SIZE_8BIT,
                          &who_am_i,
                          1,
                          100);

SSD1306_Clear();

if (result == HAL_OK && who_am_i == 0x68)
{
    HAL_I2C_Mem_Write(&hi2c1,
                      (0x68 << 1),
                      0x6B,
                      I2C_MEMADD_SIZE_8BIT,
                      &wake_up,
                      1,
                      100);

    SSD1306_WriteString(0, 0, "MPU6050");
    SSD1306_WriteString(0, 16, "SENSOR FOUND");
}
else
{
    SSD1306_WriteString(0, 0, "MPU6050");
    SSD1306_WriteString(0, 16, "NOT DETECTED");
}

SSD1306_UpdateScreen();
