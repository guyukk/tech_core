/*
    串口调试模块，使用UART1进行数据收发，接收数据格式为'S' + 2字节数据 + 'E'，当接收到有效数据时会通过串口发送回应信息，并设置数据有效标志。
    例如：发送 "S12E" 到UART1，调试模块会回应 "Received: 12" 并将debugBuffer[4]设置为1表示数据有效。
*/

#include "uart_debug.h"
#include "user_uart.h"
#include "string.h"

uint8_t debugBuffer[4+1]; //调试数据缓冲区  [0:3]存储接收数据 [4]数据有效标志

void UART_Debug_Init(void)
{
	UART_Init(&uart1, &huart1);
	UART_Receive_NVIC(&uart1, 4);
}

void UART_Debug_Receive(void)
{
    if (uart1.rxFlag) //检查接收标志
    {
        memcpy(debugBuffer, uart1.rxBuf, 4); //将接收到的数据复制到调试缓冲区
		if(debugBuffer[0] == 'S'&&debugBuffer[3] == 'E')    //检查数据是否有效
		{
			UART_Debug_SendString("Received: ");            //回应接收到的数据
			UART_Debug_Send(debugBuffer+1, 2);
			UART_Debug_SendString("\r\n");
			debugBuffer[4] = 1;                             //设置数据有效标志
		}
        //清除接收标志
        UART_ClearRxFlag(&uart1);
    }   
}

//UART1接收完成回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == uart1.huart->Instance)
    {
        uart1.rxFlag = 1; //设置接收标志
    }
    //重新启动UART接收中断
    UART_Receive_NVIC(&uart1, 4);
}
