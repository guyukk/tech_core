#ifndef __WS2812B_H
#define __WS2812B_H

#include "main.h"

// 灯的数量
#define MAX_LED 60
//颜色定义
#define black	0x000000	//黑色(不亮)
#define white	0xFFFFFF	//白色
#define red 	0xFF0000	//红色
#define green	0x00FF00	//绿色
#define blue	0x0000FF	//蓝色
#define yellow	0xFFFF00	//黄色
#define cyan	0x00FFFF	//青色
#define purple	0xFF00FF	//紫色
 
void WS2812_Init(void);    //初始化LED
void WS2812_Set(uint8_t LEDnum, uint32_t color, uint8_t brightness);    //设置单个LED颜色和亮度
void WS2812_Multiset(uint8_t LEDnum_start, uint8_t LEDnum_end, uint32_t color, uint8_t brightness);    //设置多个LED颜色和亮度
void WS2812_Send(void);     //发送数据

#endif
