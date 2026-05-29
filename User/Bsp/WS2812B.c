#include "WS2812B.h"
#include "tim.h"

// LED数据数组，存储GRB值
uint32_t LED_Data[MAX_LED]={0};
//PWM数据数组
uint16_t pwmData[(24 * MAX_LED) + 50];

//初始化LED
void WS2812_Init(void)
{
    for (uint8_t i = 0; i < MAX_LED; i++) 
    {
        LED_Data[i] = 0;
    }

    HAL_TIM_PWM_Stop_DMA(&htim3,TIM_CHANNEL_1);
}

//设置单个LED颜色和亮度
void WS2812_Set(uint8_t LEDnum, uint32_t colorValue, uint8_t brightness)
{
    if (LEDnum < MAX_LED)
    {
        brightness = (brightness > 100) ? 100 : brightness;

        uint32_t r = ((colorValue >> 16) & 0xFF) * brightness / 100;
        uint32_t g = ((colorValue >> 8) & 0xFF) * brightness / 100;
        uint32_t b = (colorValue & 0xFF) * brightness / 100;

        LED_Data[LEDnum] = (g << 16) | (r << 8) | b;
    }
}

//设置多个LED颜色和亮度
void WS2812_Multiset(uint8_t LEDnum_start, uint8_t LEDnum_end, uint32_t colorValue, uint8_t brightness)
{
    if (LEDnum_start < MAX_LED && LEDnum_end < MAX_LED && LEDnum_start <= LEDnum_end)
    {
        brightness = (brightness > 100) ? 100 : brightness;

        uint32_t r = ((colorValue >> 16) & 0xFF) * brightness / 100;
        uint32_t g = ((colorValue >> 8) & 0xFF) * brightness / 100;
        uint32_t b = (colorValue & 0xFF) * brightness / 100;

        uint32_t ledColor = (g << 16) | (r << 8) | b;

        for (uint8_t i = LEDnum_start; i <= LEDnum_end; i++) 
        {
            LED_Data[i] = ledColor;
        }
    }
}

// 发送数据
void WS2812_Send(void) 
{
    uint32_t indx = 0;

    for (int i = 0; i < MAX_LED; i++)
    {
        for (int8_t j = 23; j >= 0; j--) 
        {
            if (LED_Data[i] & (1 << j)) 
            {
                pwmData[indx] = 50;   // T1H,高电平持续时间0.70us -> 0.70us*72MHHZ=50
            } 
            else 
            {
                pwmData[indx] = 25;   // T0H,低电平持续时间0.35us -> 0.35us*72MHHZ=25
            }
            indx++;
        }
     }
 
    for (int i = 0; i < 50; i++) {
        pwmData[indx++] = 0;		  //RES持续时间
    }
 
    HAL_TIM_PWM_Start_DMA(&htim3, TIM_CHANNEL_1, (uint32_t *)pwmData, indx);
}

//  DMA 传输完成回调函数
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    HAL_TIM_PWM_Stop_DMA(&htim3,TIM_CHANNEL_1);
}
