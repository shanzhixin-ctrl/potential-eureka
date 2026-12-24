#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_tim.h"
#include "tim.h"
#include "goz.h"
#include "encoder.h"
extern bool goz_up_down_flag;
extern TIM_HandleTypeDef htim4;
extern int16_t work_goz_up_down;

/* TIM1 每 10 ms 产生一次控制节拍，摇杆和循迹数据只在主循环中使用。 */
static volatile uint32_t work_ticks;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {   
        work_ticks++;
    }
}

bool take_work_tick(void)
{
    static uint32_t last_tick;
    uint32_t now = work_ticks;

    if (now == last_tick) return false;
    last_tick = now;
    return true;
}

static int16_t inv_goz_up_down;

void set_goz_up_down_ccr(void)
{   
    
    if (!goz_up_down_flag) return;

    inv_goz_up_down += work_goz_up_down;
    if (inv_goz_up_down < 0)
    {
        inv_goz_up_down = 0;
    }
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, inv_goz_up_down);
    goz_up_down_flag = false;
    
}
void get_speed()
{

montor_claude_l(0.03f, 0.01f);
montor_claude_r(0.03f, 0.01f);

}