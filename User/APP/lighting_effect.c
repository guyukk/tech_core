#include "lighting_effect.h"
#include "WS2812B.h"
#include "adc_app.h"
#include "gpio.h"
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
    //判断指令是否为改变LED状态的指令，格式为：L num，其中num为0-4的数字，分别对应grade_0到grade_4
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
    if (ADC_APP_Get_Hall_Level() <= 50)
    {
        if (ADC_APP_Get_Slide_Pot_Percent() >= 90)
        {
            if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_RESET)
            {
                if (ADC_APP_Get_Spin_Pot_Percent() >= 90)
                {
                    state = grade_4;
                    return;
                }
                state = grade_3;
                return;
            }
            state = grade_2;
            return;
        }
        state = grade_1;
        return;
    } 
    state = grade_0;
    return;
}
#endif

//更新灯效
void Lighting_Effect_Update(void)
{
    switch (state)
    {
        case grade_0:
            //关闭4个指示灯
            HAL_GPIO_WritePin(GPIOB, LED_1, GPIO_PIN_RESET); 
            HAL_GPIO_WritePin(GPIOB, LED_2, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, LED_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, LED_4, GPIO_PIN_RESET);
            WS2812_Multiset(0, MAX_LED-1, black, 0); //关闭所有LED
            break;
        case grade_1:
            HAL_GPIO_WritePin(GPIOB, LED_1, GPIO_PIN_SET); 
            HAL_GPIO_WritePin(GPIOB, LED_2, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, LED_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, LED_4, GPIO_PIN_RESET);
            WS2812_Multiset(0, MAX_LED-1, black, 0); //关闭所有LED
            break;
        case grade_2:
            HAL_GPIO_WritePin(GPIOB, LED_1, GPIO_PIN_SET); 
            HAL_GPIO_WritePin(GPIOB, LED_2, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, LED_3, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, LED_4, GPIO_PIN_RESET);
            WS2812_Multiset(0, MAX_LED-1, black, 0); //关闭所有LED
            break;
        case grade_3:
            HAL_GPIO_WritePin(GPIOB, LED_1, GPIO_PIN_SET); 
            HAL_GPIO_WritePin(GPIOB, LED_2, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, LED_3, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, LED_4, GPIO_PIN_RESET);
			WS2812_Multiset(0, MAX_LED-1, black, 0); //关闭所有LED
            WS2812_Multiset(0,ADC_APP_Get_Spin_Pot_Percent()*MAX_LED/100-1 , white, 255); //全白色，最大亮度
            break;
        case grade_4:
            HAL_GPIO_WritePin(GPIOB, LED_1, GPIO_PIN_SET); 
            HAL_GPIO_WritePin(GPIOB, LED_2, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, LED_3, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, LED_4, GPIO_PIN_SET);
            WS2812_Multiset(0,MAX_LED-1 , white, 255);          //全白色，最大亮度
            break;
        default:
            break;
    }
    WS2812_Send();
}
