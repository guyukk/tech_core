#ifndef __ADC_APP_H
#define __ADC_APP_H

#include "main.h"

extern ADC_HandleTypeDef hadc1;  //外部声明ADC句柄

void ADC_APP_Start(void);                    //启用ADC

uint16_t ADC_APP_Get_Hall_Raw(void);                //获取霍尔原始值
uint32_t ADC_APP_Get_Hall_Mv(void);                 //获取霍尔电压值（mV）
uint8_t ADC_APP_Get_Hall_Level(void);               //获取霍尔等级（0-100%）

uint16_t ADC_APP_Get_Slide_Pot_Raw(void);           //获取滑动电位器原始值  
uint32_t ADC_APP_Get_Slide_Pot_Mv(void);            //获取滑动电位器电压值（mV）
uint8_t ADC_APP_Get_Slide_Pot_Percent(void);        //获取滑动电位器百分比值（0-100%）

uint16_t ADC_APP_Get_Spin_Pot_Raw(void);            //获取旋转电位器原始值  
uint32_t ADC_APP_Get_Spin_Pot_Mv(void);             //获取旋转电位器电压值（mV）
uint8_t ADC_APP_Get_Spin_Pot_Percent(void);         //获取旋转电位器百分比值（0-100%）

#endif
