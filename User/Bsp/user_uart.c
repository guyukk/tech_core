#include "user_uart.h"
#include "string.h"

//定义全局串口句柄
UART_HandleTypeDef_t uart1;

//UART初始化函数
void UART_Init(UART_HandleTypeDef_t *uart, UART_HandleTypeDef *huart)
{
    uart->huart = huart;
    uart->rxFlag = 0;
}

//UART发送函数
void UART_Send(UART_HandleTypeDef_t *uart, uint8_t *data, uint16_t size)
{
    HAL_UART_Transmit(uart->huart, data, size, HAL_MAX_DELAY);
}

//UART发送字符串函数
void UART_SendString(UART_HandleTypeDef_t *uart, char *str)
{
    UART_Send(uart, (uint8_t *)str, strlen(str));
}

//UART启用接收函数
void UART_Receive_NVIC(UART_HandleTypeDef_t *uart, uint16_t size)
{
    HAL_UART_Receive_IT(uart->huart, uart->rxBuf, size);
}

//UART清除接收标志
void UART_ClearRxFlag(UART_HandleTypeDef_t *uart)
{
    uart->rxFlag = 0;
}
