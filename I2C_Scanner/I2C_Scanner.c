/*Function to scan for I2C devices on stm32 using HAL-library*/
/*Currently using i2c2 channel (&hi2c2)*/
void I2C_Scan(void)
{
    char buf[64];
    uint8_t found = 0;

    HAL_UART_Transmit(&huart2, (uint8_t*)"Scanning...\r\n", 13, HAL_MAX_DELAY);

    for (uint8_t addr = 1; addr < 127; addr++)
    {
        if (HAL_I2C_IsDeviceReady(&hi2c2, addr << 1, 1, 10) == HAL_OK)
        {
            sprintf(buf, "***************\r\n| FOUND: 0x%02X |\r\n***************\r\n", addr);
            HAL_UART_Transmit(&huart2, (uint8_t*)buf, strlen(buf), HAL_MAX_DELAY);
            found = 1;
        }
    }

    if (!found)
    {
        HAL_UART_Transmit(&huart2, (uint8_t*)"No I2C devices found\r\n", 22, HAL_MAX_DELAY);
    }
}