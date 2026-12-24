#include "goz.h"
#include "blue.h"
#include <stdint.h>
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_tim.h"
#include "stdbool.h"
bool goz_up_down_flag=false;
extern TIM_HandleTypeDef htim4;
extern work_state work;
int16_t work_goz_up_down;
/*
@懒得改了，就当int16_t work_goz_side 是升降台吧
*/
int16_t work_goz_side ;
/*
夹爪：
蓝牙摇杆输入不同数字影响转动速度的变化（设置输出上限2300，超过设置为2300），同时通过定时器中断回调发送
速度输出对应关系 ：
@蓝牙摇杆解析每次增加1，ccr变化速度即为10
*/
void  set_goz_speed_up_down(work_state*work)
{
int16_t up_down=work->goz_up_down;
/*
定时器1 10ms算一次-->一秒钟算100次
*/
int16_t out_speed=up_down*0.1*10;
int16_t ccr=__HAL_TIM_GET_COMPARE(&htim4, TIM_CHANNEL_1);
work_goz_up_down=out_speed;
if(ccr>=2300)
{
    if(work_goz_up_down>0)
    {
        work_goz_up_down=0;   
    }
}
 if(ccr<=0)
{
    if(work_goz_up_down<0)
    {
        work_goz_up_down=0;
        
    }
}
  goz_up_down_flag=true;
}

/*
升降台
(区别夹爪的舵机，这个是用电机控制升降台)：
参考夹爪角度随蓝牙摇杆解析变化
但是解析到的蓝牙数据对应一个确切的占空比
限幅：最大是40%，或者等到实际测试时候再去改，还有pid！！！
==================================================
ARR为20000，40占空比CCR应为8000，100对应8000，1对应80
对于夹爪和升降台对应摇杆可能会反，丢给ai让他在blue.c中修改一下就行了
（这个接收逻辑ai写的实在是太麻烦了，干脆让他自己解决吧）
定时器不够了，全用 TIM1
*/
// void  set_goz_speed_side(work_state*work)
// {
// int16_t side =work->goz_side;

// /*
// ！！需要规定正负方向
// 实际测试的时候如果方向不对就改一下引脚的顺序吧
// */
// if(side>0)
// {
//     HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
//     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
// }
// else if(side<0)
// {
//      HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);
//     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
// }
// else {

//        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
//     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
// }
// uint16_t set=(side>0?side:-side)* 80;
// __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2,set);

// }
/*
@PB0控制转动方向
*/

void GPIO_TOGGLE(uint8_t speed)
{

    static uint8_t last_tim;
    uint8_t tim=HAL_GetTick();
if((uint8_t)(tim-last_tim)>=speed)
{
HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
last_tim=tim;
}



}
void set_42_work(work_state*work)
{
int16_t side =work->goz_side ;
if(side >= -10 && side <= 10)
{
HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);
    return ;
}

if(side>=100)side=100;
if(side<=-100)side=-100;

uint8_t value = side > 0 ? side : -side;

uint8_t speed = 11 - (value - 10) / 9;
if(side>0)
{
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);
}
else {

     HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
}
GPIO_TOGGLE(speed);


}




