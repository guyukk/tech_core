#ifndef __USER_UART_H
#define __USER_UART_H

#include "main.h"

//声明UART句柄
extern UART_HandleTypeDef huart1;

//定义UART缓冲区大小
#define UART_BUFFER_SIZE 128

//UART缓冲区结构体
typedef struct {
    UART_HandleTypeDef *huart;         // UART句柄
    uint8_t txBuf[UART_BUFFER_SIZE];   // 发送数据缓冲区
    uint8_t rxBuf[UART_BUFFER_SIZE];   // 接收数据缓冲区
    volatile uint8_t rxFlag;           // 接收标志
} UART_HandleTypeDef_t;

//全局串口句柄
extern UART_HandleTypeDef_t uart1;

//UART初始化函数
void UART_Init(UART_HandleTypeDef_t *uart, UART_HandleTypeDef *huart);
//UART发送函数
void UART_Send(UART_HandleTypeDef_t *uart, uint8_t *data, uint16_t size);
//UART发送字符串函数
void UART_SendString(UART_HandleTypeDef_t *uart, char *str);
//UART启用接收函数
void UART_Receive_NVIC(UART_HandleTypeDef_t *uart, uint16_t size);
//UART清除接收标志
void UART_ClearRxFlag(UART_HandleTypeDef_t *uart);

#endif
