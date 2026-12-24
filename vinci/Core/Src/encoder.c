#include "encoder.h"
#include "stm32f1xx_hal_tim.h"
#include "blue.h"
#define pi 3.1416
extern work_state work;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern float measure_speed_l;
extern float measure_speed_r;
void encoder_start()
{
HAL_TIM_Encoder_Start(&htim2,TIM_CHANNEL_1);
HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_1);
}

void  montor_claude_l(float r,float tim)
{
int encoder_ccr=(int16_t)__HAL_TIM_GET_COUNTER (&htim2);
__HAL_TIM_SET_COUNTER(&htim2,0);
	float s=((float)encoder_ccr/(11*20*2))*2*pi*r;
	float speed=s/tim;
	measure_speed_l=speed;

}

void  montor_claude_r(float r,float tim)
{

int encoder_ccr=(int16_t)__HAL_TIM_GET_COUNTER (&htim3);
__HAL_TIM_SET_COUNTER(&htim3,0);
	float s=((float)encoder_ccr/(11*20*2))*2*pi*r;
	float speed=s/tim;
	measure_speed_r=speed;

}


