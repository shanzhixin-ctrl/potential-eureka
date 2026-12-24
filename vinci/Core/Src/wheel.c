#include "wheel.h"
#include "blue.h"
#include "pid.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_tim.h"
#define pi 3.142f
#define r 3.0f

extern TIM_HandleTypeDef htim4;
PID update_l;
PID update_r;
float right;
float legt;

extern float measure_speed_l;
extern float measure_speed_r;
/*
@当蓝牙数据为100时，对应的速度为2m/s
*/
void wheel_speed_set_l(float speed)
{
update_l.set=speed;
float ccr=pid_update_l(&update_l,measure_speed_l,0.01);
__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, (uint16_t)(ccr>0?ccr:-ccr));
if(ccr>0)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}
else if(ccr<0){
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
}

}
void wheel_speed_set_r(float speed)
{
update_r.set=speed;
float ccr=pid_update_r(&update_r,measure_speed_r,0.01);
__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, (uint16_t)(ccr>0?ccr:-ccr));
if(ccr>0)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);
}
else if(ccr<0){
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);
}

}
float change_speed(int blue_data)
{
if(blue_data<5.0f&&blue_data>-5.0f)
{
    return 0;
}
if(blue_data>100||
    blue_data<-100)
{
    return 0;
}
float speed =((float)blue_data/100)*2;
return speed;
}
void wheel_update(work_state*work)
{
float forward=change_speed(work->up_down);
float turn=change_speed(work->side);

right=forward-turn;
legt=forward+turn;
wheel_speed_set_l(legt);
wheel_speed_set_r(right);

}
