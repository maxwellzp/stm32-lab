#ifndef UART_UTILS_H
#define UART_UTILS_H

#include "main.h"

extern UART_HandleTypeDef huart2;

void UART2_SendString(const char *str);

#endif
