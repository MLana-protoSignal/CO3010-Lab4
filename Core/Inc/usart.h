/*
 * usart.h
 *
 *  Created on: Nov 13, 2026
 *      Author: Lenovo
 */

#ifndef USART_H
#define USART_H

#include "main.h"

extern UART_HandleTypeDef huart2;

void MX_USART2_UART_Init(void);

int __io_putchar(int ch);

#endif /* USART_H */

