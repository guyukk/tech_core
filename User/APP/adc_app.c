#include <stdint.h>
#include "adc_app.h"
#include "typedef.h"

#define ADC_APP_MAX_RAW_VALUE  4095U
#define ADC_APP_REFERENCE_MV   3300U        //3.3v（3300mv）量程
#define ADC_APP_PERCENT_MAX    100U

static uint16_t ADC_APP_Limit_Raw_Value(uint16_t adc_raw)
{
    if (adc_raw > ADC_APP_MAX_RAW_VALUE)
    {
        return ADC_APP_MAX_RAW_VALUE;
    }

    return adc_raw;
}

uint32_t ADC_APP_Convert_Raw_To_Mv(uint16_t adc_raw)
{
    uint32_t limitedRaw = ADC_APP_Limit_Raw_Value(adc_raw);

    return (limitedRaw * ADC_APP_REFERENCE_MV + (ADC_APP_MAX_RAW_VALUE / 2U)) / ADC_APP_MAX_RAW_VALUE;
}

uint8_t ADC_APP_Convert_Pot_Raw_To_Percent(uint16_t adc_raw)
{
    uint32_t limitedRaw = ADC_APP_Limit_Raw_Value(adc_raw);
    uint32_t percent = (limitedRaw * ADC_APP_PERCENT_MAX + (ADC_APP_MAX_RAW_VALUE / 2U)) / ADC_APP_MAX_RAW_VALUE;

    if (percent > ADC_APP_PERCENT_MAX)
    {
        percent = ADC_APP_PERCENT_MAX;
    }

    return (uint8_t)percent;
}


//static uint16_t dmaDataBuffer[3];  /* ADC数据存放数组 */
uint16_t dmaDataBuffer[3];  /* ADC数据存放数组 */

void ADC_APP_Start(void)
{
    HAL_ADCEx_Calibration_Start(&hadc1);
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)dmaDataBuffer, 3);
}

//读取霍尔传感器数据
uint16_t ADC_APP_Get_Hall_Raw(void)
{
    return dmaDataBuffer[0];
}

uint32_t ADC_APP_Get_Hall_Mv(void)
{
    return ADC_APP_Convert_Raw_To_Mv(dmaDataBuffer[0]);
}

uint8_t ADC_APP_Get_Hall_Level(void)
{
    return ADC_APP_Convert_Pot_Raw_To_Percent(dmaDataBuffer[0]);
}

//读取滑动电位器数据
uint16_t ADC_APP_Get_Slide_Pot_Raw(void)
{
    return dmaDataBuffer[1];
}

uint32_t ADC_APP_Get_Slide_Pot_Mv(void)
{
    return ADC_APP_Convert_Raw_To_Mv(dmaDataBuffer[1]);
}

uint8_t ADC_APP_Get_Slide_Pot_Percent(void)
{
    return ADC_APP_Convert_Pot_Raw_To_Percent(dmaDataBuffer[1]);
}

//读取旋转电位器数据
uint16_t ADC_APP_Get_Spin_Pot_Raw(void)
{
    return dmaDataBuffer[2];
}

uint32_t ADC_APP_Get_Spin_Pot_Mv(void)
{
    return ADC_APP_Convert_Raw_To_Mv(dmaDataBuffer[2]);
}

uint8_t ADC_APP_Get_Spin_Pot_Percent(void)
{
    return ADC_APP_Convert_Pot_Raw_To_Percent(dmaDataBuffer[2]);
}
