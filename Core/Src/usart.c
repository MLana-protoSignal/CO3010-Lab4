
#include "usart.h"
#include "main.h"
#include <stdio.h>

UART_HandleTypeDef huart2;

/*
 * USART2 configuration
 * PA2 = TX
 * PA3 = RX
 * Baud rate = 115200
 */
void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;

    huart2.Init.BaudRate = 19200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        Error_Handler();
    }
}

/* Redirect printf to USART2 */
int __io_putchar(int ch)
{
    uint8_t data = (uint8_t)ch;

    if (HAL_UART_Transmit(&huart2,
                          &data,
                          1,
                          100) != HAL_OK)
    {
        return EOF;
    }

    return ch;
}
