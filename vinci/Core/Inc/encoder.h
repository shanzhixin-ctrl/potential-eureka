#ifndef _ENCODER_H
#define _ENCODER_H
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_tim.h"
void encoder_start();
void  montor_claude_l(float r,float tim);
void  montor_claude_r(float r,float tim);
#endif 