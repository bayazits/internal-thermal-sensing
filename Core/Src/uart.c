#include "uart.h"
#include "ring_buffer.h"
#include "temperature.h"
#include <string.h>
#include <stdio.h>

extern UART_HandleTypeDef huart2;

/* RX */
static uint8_t rx_char;
static RingBuffer rx_rb;

/* command buffer belongs to application layer */
static char cmd_buffer[32];
static uint8_t cmd_index = 0;

void UART_SendString(const char *str)
{
    HAL_UART_Transmit(
        &huart2,
        (uint8_t*)str,
        strlen(str),
        HAL_MAX_DELAY);
}


void UART_StartReceive(void)
{
    RB_Init(&rx_rb);

    HAL_UART_Receive_IT(&huart2, &rx_char, 1);
}

void UART_Process(void)
{
    uint8_t c;

    while (RB_Pop(&rx_rb, &c))
    {
        if (c == '\r' || c == '\n')
        {
            cmd_buffer[cmd_index] = '\0';

            if (strcmp(cmd_buffer, "temperature") == 0)
            {
                int32_t my_cpu_temp = Temperature_Read();       
                char msg[50];
                snprintf(msg, sizeof(msg), "[Nucleo]:Temperature is %d.00 C\r\n", my_cpu_temp);
                UART_SendString(msg);
            }
            else
            {
                UART_SendString("[Nucleo]: UNKNOWN CMD\r\n");
            }

            cmd_index = 0;
        }
        else
        {
            if (cmd_index < sizeof(cmd_buffer) - 1)
            {
                cmd_buffer[cmd_index++] = c;
            }
        }
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        RB_Push(&rx_rb, rx_char);

        HAL_UART_Receive_IT(&huart2, &rx_char, 1);
    }
}