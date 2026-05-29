#ifndef __LIGHTING_EFFECT_H
#define __LIGHTING_EFFECT_H

#include "main.h"

typedef enum {
    grade_0 = 0,    //未完成任何难度
    grade_1,        //完成一级难度
    grade_2,        //完成二级难度
    grade_3,        //完成三级难度
    grade_4,        //完成四级难度
} state_t;

extern state_t state;

void Lighting_Effect_Init(void);                //初始化灯效
void Lighting_Effect_State_Update(void);        //更新灯效状态
void Lighting_Effect_Update(void);              //更新灯效           

#endif
