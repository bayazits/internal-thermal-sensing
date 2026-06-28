#ifndef UART_H
#define UART_H

#include "main.h"

void UART_SendString(const char *str);
void UART_StartReceive(void);
void UART_Process(void);

#endif