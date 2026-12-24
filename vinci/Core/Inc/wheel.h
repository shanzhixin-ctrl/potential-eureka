#ifndef _WHEEL_H
#define _WHEEL_H
#include "blue.h"
void wheel_speed_set_l(float speed);
void wheel_speed_set_r(float speed);
float change_speed(int blue_data);
void wheel_update(work_state*work);
#endif 