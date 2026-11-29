#include "lvgl.h"
#include "ui/basicrace1920x480v1.h"
#include "esp_lvgl_port.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static void knob_rotation_cb(lv_observer_t *observer, lv_subject_t *subject)
{
    lv_obj_t *knob = lv_observer_get_target_obj(observer);
    int32_t angle = lv_subject_get_int(subject);

    lv_image_set_rotation(knob, (angle % 360) * 10);
}

void rotary_switches_init(lv_obj_t *screen)
{
    lv_obj_t *yellow = lv_obj_find_by_name(screen, "yellow_haltech_knob_widget");
    lv_obj_t *black = lv_obj_find_by_name(screen, "black_haltech_knob_widget");
    lv_obj_t *red = lv_obj_find_by_name(screen, "red_haltech_knob_widget");

    if (yellow)
        lv_subject_add_observer_obj(haltech_rotary_1_angle, knob_rotation_cb, yellow, NULL);
    if (black)
        lv_subject_add_observer_obj(haltech_rotary_2_angle, knob_rotation_cb, black, NULL);
    if (red)
        lv_subject_add_observer_obj(haltech_rotary_3_angle, knob_rotation_cb, red, NULL);
}

// void rotary_switch_set_position(int position);
void rotary_switch_set_position(int position)
{
    if (position < 1 || position > 12)
        return;

    if (lvgl_port_lock(0)) {
        lv_subject_set_int(haltech_rotary_1_angle, (position * 30) % 360);
        lvgl_port_unlock();
    }
}

static void rotary_test_task(void *arg)
{
    int position = 1;

    while (true) {
        rotary_switch_set_position(position);
        vTaskDelay(pdMS_TO_TICKS(5000));
        position = (position % 12) + 1;
    }
}

void rotary_switches_start_test(void)
{
    xTaskCreate(rotary_test_task, "rotary_test", 4096, NULL, 2, NULL);
}