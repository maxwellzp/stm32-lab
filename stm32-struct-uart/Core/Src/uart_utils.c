#include "uart_utils.h"
#include <string.h>

void UART2_SendString(const char *str)
{
    HAL_UART_Transmit(&huart2,
                      (uint8_t *)str,
                      strlen(str),
                      HAL_MAX_DELAY);
}
