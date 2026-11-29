#pragma once

#include "driver/i2c_master.h"
#include "lvgl.h"

/* Call after the Waveshare DSI driver has initialized I2C_NUM_1 and the panel. */
void brightness_control_init(i2c_master_bus_handle_t bus);
/* Call once with the compiled LVGL Pro screen, while holding the LVGL lock. */
void brightness_control_attach(lv_obj_t *screen);

/* Reveal at the last user setting, or 75% on first boot. */
void brightness_control_restore(void);
esp_err_t brightness_control_set(int percent);

/* Filter the physical touch before LVGL dispatch. Only a confirmed zero-contact
 * report ends a wake gesture, including when GT9271 reads fail mid-touch. */
void brightness_control_report_touch(lv_indev_data_t *data, lv_point_t point, bool pressed, bool all_fingers_released);
