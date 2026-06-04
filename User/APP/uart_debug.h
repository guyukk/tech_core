#ifndef __USER_DEBUG_H
#define __USER_DEBUG_H

#include "main.h"
#include "user_uart.h"

extern uint8_t debugBuffer[];
               
#define UART_Debug_SendString(str)            UART_Send(&uart1, (uint8_t *)str, strlen(str))       	//发送调试字符串
#define UART_Debug_Send(data, size)       	  UART_Send(&uart1, data, size)                            //发送调试HEX数据 
void UART_Debug_Init(void);  			 //初始化调试串口
void UART_Debug_Receive(void);           //接收调试数据函数，处理接收到的数据

#endif
