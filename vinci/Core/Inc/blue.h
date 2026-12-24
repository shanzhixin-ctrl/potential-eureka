#ifndef _BLUE_H
#define _BLUE_H

#include <stdbool.h>
#include "stm32f1xx_hal.h"

#define BIT_MAX 40

typedef struct {
    int side;
    int up_down;
    int goz_up_down;
    int goz_side;
} work_state;

typedef enum {
    MODE_MANUAL,    // 蓝牙摇杆遥控
    MODE_TRACK      // 四路循迹
} CarMode;

extern CarMode car_mode;

void bt_feed(uint8_t bit);
bool get_bit(work_state *work);

#endif
