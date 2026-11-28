#pragma once
#include "lvgl.h"

void rotary_switches_init(lv_obj_t *screen);
void rotary_switch_set_position(int position);
void rotary_switches_start_test(void);