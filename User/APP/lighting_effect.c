#include "lighting_effect.h"
#include "WS2812B.h"
#include "string.h"
#include "typedef.h"

state_t state = grade_0;

//初始化灯效
void Lighting_Effect_Init(void)
{
    WS2812_Init();
    state = grade_0;
}

#ifdef DEBUG_MODE
#include "uart_debug.h"
//更新灯效状态
void Lighting_Effect_State_Update(void)
{
	UART_Debug_Receive();
	if(debugBuffer[4] == 1&&debugBuffer[1] == 'L')
	{
		int num = debugBuffer[2];
		if(num >= '0'&&num <= '4')
		{
			state = (state_t)(num - '0');
			UART_Debug_SendString("Successfully change LED!\r\n");
		}
		else
		{
			UART_Debug_SendString("Unsuccessfully change LED!\r\n");
		}
	}
	memset(debugBuffer,0,5);
}
#else
//更新灯效状态
void Lighting_Effect_State_Update(void)
{
    if () 
    {
        state = grade_1;
    } else if () 
    {
        state = grade_2;
    } else if ()
    {
        state = grade_3;
    } else if ()
     {
        state = grade_4;
    } else {
        state = grade_0;
    }
}
#endif

//更新灯效
void Lighting_Effect_Update(void)
{
    switch (state)
    {
        case grade_0:
            WS2812_Multiset(0, 59, black,100);
            break;
        case grade_1:
			WS2812_Multiset(0, 59, black,100);
            WS2812_Multiset(0, 14, red, 100);
            break;
        case grade_2:
			WS2812_Multiset(0, 59, black,100);
            WS2812_Multiset(0, 29, red, 100);
            break;
        case grade_3:
			WS2812_Multiset(0, 59, black,100);
            WS2812_Multiset(0, 44, red, 100);
            break;
        case grade_4:
			WS2812_Multiset(0, 59, black,100);
            WS2812_Multiset(0, 59, red, 100);
            break;
        default:
            break;
    }
    WS2812_Send();
}
