/**
 * @file screen_bronco_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_bronco_gen.h"
#include "../../basicrace1920x480v1.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_bronco_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if BASICRACE1920X480V1_CHECK_COMPILE_TARGET(BASICRACE1920X480V1_TARGET_ALL)
    if (basicrace1920x480v1_check_target(BASICRACE1920X480V1_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_bronco_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_t * screen_1_bg_widget_1 = lv_image_create(lv_obj_0);
        lv_obj_set_name(screen_1_bg_widget_1, "screen_1_bg_widget_1");
        lv_image_set_src(screen_1_bg_widget_1, screen_1_bg);
        lv_obj_set_align(screen_1_bg_widget_1, LV_ALIGN_TOP_MID);
        lv_obj_set_x(screen_1_bg_widget_1, 0);
        lv_obj_set_y(screen_1_bg_widget_1, 0);
        lv_obj_set_clickable(screen_1_bg_widget_1, false);

        lv_obj_t * background_graphics_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(background_graphics_2, "background_graphics_2");
        lv_obj_set_width(background_graphics_2, lv_pct(100));
        lv_obj_set_height(background_graphics_2, lv_pct(100));
        lv_obj_set_style_bg_opa(background_graphics_2, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(background_graphics_2, 0, 0);
        lv_obj_set_style_pad_all(background_graphics_2, 0, 0);
        lv_obj_set_scrollable(background_graphics_2, false);
        lv_obj_set_clickable(background_graphics_2, false);
        lv_obj_t * dashboard_notch_overlay_2 = lv_image_create(background_graphics_2);
        lv_obj_set_name(dashboard_notch_overlay_2, "dashboard_notch_overlay_2");
        lv_image_set_src(dashboard_notch_overlay_2, notch);
        lv_obj_set_align(dashboard_notch_overlay_2, LV_ALIGN_TOP_MID);

        lv_obj_t * haltech_rotary_switches = lv_obj_create(lv_obj_0);
        lv_obj_set_name(haltech_rotary_switches, "haltech_rotary_switches");
        lv_obj_set_align(haltech_rotary_switches, LV_ALIGN_CENTER);
        lv_obj_set_x(haltech_rotary_switches, 0);
        lv_obj_set_y(haltech_rotary_switches, 0);
        lv_obj_set_width(haltech_rotary_switches, 612);
        lv_obj_set_height(haltech_rotary_switches, 180);
        lv_obj_set_style_pad_all(haltech_rotary_switches, 0, 0);
        lv_obj_set_style_bg_opa(haltech_rotary_switches, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(haltech_rotary_switches, 0, 0);
        lv_obj_set_scrollable(haltech_rotary_switches, false);
        lv_obj_set_clickable(haltech_rotary_switches, false);
        lv_obj_t * haltech_switchplate = lv_image_create(haltech_rotary_switches);
        lv_obj_set_name(haltech_switchplate, "haltech_switchplate");
        lv_image_set_src(haltech_switchplate, rotary_plate);
        lv_obj_set_x(haltech_switchplate, 0);
        lv_obj_set_y(haltech_switchplate, 0);
        lv_obj_set_width(haltech_switchplate, 607);
        lv_obj_set_height(haltech_switchplate, 179);
        lv_obj_set_scrollable(haltech_switchplate, false);
        lv_obj_set_clickable(haltech_switchplate, false);

        lv_obj_t * yellow_haltech_knob_widget = lv_image_create(haltech_rotary_switches);
        lv_obj_set_name(yellow_haltech_knob_widget, "yellow_haltech_knob_widget");
        lv_image_set_src(yellow_haltech_knob_widget, yellow_haltech_knob);
        lv_obj_set_x(yellow_haltech_knob_widget, 58);
        lv_obj_set_y(yellow_haltech_knob_widget, 28);
        lv_image_set_pivot_x(yellow_haltech_knob_widget, lv_pct(50));
        lv_image_set_pivot_y(yellow_haltech_knob_widget, lv_pct(50));
        lv_image_set_rotation(yellow_haltech_knob_widget, 0);
        lv_obj_set_scrollable(yellow_haltech_knob_widget, false);
        lv_obj_set_clickable(yellow_haltech_knob_widget, false);

        lv_obj_t * black_haltech_knob_widget = lv_image_create(haltech_rotary_switches);
        lv_obj_set_name(black_haltech_knob_widget, "black_haltech_knob_widget");
        lv_image_set_src(black_haltech_knob_widget, black_haltech_knob);
        lv_obj_set_x(black_haltech_knob_widget, 260);
        lv_obj_set_y(black_haltech_knob_widget, 28);
        lv_image_set_pivot_x(black_haltech_knob_widget, lv_pct(50));
        lv_image_set_pivot_y(black_haltech_knob_widget, lv_pct(50));
        lv_image_set_rotation(black_haltech_knob_widget, 0);
        lv_obj_set_scrollable(black_haltech_knob_widget, false);
        lv_obj_set_clickable(black_haltech_knob_widget, false);

        lv_obj_t * red_haltech_knob_widget = lv_image_create(haltech_rotary_switches);
        lv_obj_set_name(red_haltech_knob_widget, "red_haltech_knob_widget");
        lv_image_set_src(red_haltech_knob_widget, red_haltech_knob);
        lv_obj_set_x(red_haltech_knob_widget, 460);
        lv_obj_set_y(red_haltech_knob_widget, 28);
        lv_image_set_pivot_x(red_haltech_knob_widget, lv_pct(50));
        lv_image_set_pivot_y(red_haltech_knob_widget, lv_pct(50));
        lv_image_set_rotation(red_haltech_knob_widget, 0);
        lv_obj_set_scrollable(red_haltech_knob_widget, false);
        lv_obj_set_clickable(red_haltech_knob_widget, false);

        lv_obj_t * gauges = lv_obj_create(lv_obj_0);
        lv_obj_set_name(gauges, "gauges");
        lv_obj_set_height(gauges, lv_pct(100));
        lv_obj_set_style_bg_opa(gauges, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(gauges, 0, 0);
        lv_obj_set_style_pad_all(gauges, 0, 0);
        lv_obj_set_scrollable(gauges, false);
        lv_obj_set_clickable(gauges, false);
        lv_obj_set_x(gauges, 0);
        lv_obj_set_y(gauges, 2);
        lv_obj_set_width(gauges, 100);

        lv_obj_t * brightness_container = lv_obj_create(lv_obj_0);
        lv_obj_set_name(brightness_container, "brightness_container");
        lv_obj_set_width(brightness_container, 240);
        lv_obj_set_height(brightness_container, 30);
        lv_obj_set_align(brightness_container, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_x(brightness_container, -30);
        lv_obj_set_y(brightness_container, -20);
        lv_obj_set_scrollable(brightness_container, false);
        lv_obj_set_style_bg_opa(brightness_container, (255 * 0 / 100), 0);
        lv_obj_set_style_border_width(brightness_container, 0, 0);
        lv_obj_set_style_pad_all(brightness_container, 0, 0);
        lv_obj_t * brightness_slider = lv_slider_create(brightness_container);
        lv_obj_set_name(brightness_slider, "brightness_slider");
        lv_obj_set_width(brightness_slider, 240);
        lv_obj_set_height(brightness_slider, 24);
        lv_obj_set_align(brightness_slider, LV_ALIGN_CENTER);
        lv_slider_set_min_value(brightness_slider, 10);
        lv_slider_set_max_value(brightness_slider, 100);
        lv_slider_bind_value(brightness_slider, subject_brightness);

        lv_obj_t * brightness_percent = lv_label_create(brightness_container);
        lv_obj_set_name(brightness_percent, "brightness_percent");
        lv_label_bind_text(brightness_percent, subject_brightness, "%d%%");
        lv_obj_set_align(brightness_percent, LV_ALIGN_LEFT_MID);
        lv_obj_set_style_text_font(brightness_percent, font_bold_20, 0);
        lv_obj_set_style_text_color(brightness_percent, lv_color_hex(0x4c4c4c), 0);
        lv_obj_set_x(brightness_percent, 12);

        lv_obj_t * brightness_status = lv_label_create(brightness_container);
        lv_obj_set_name(brightness_status, "brightness_status");
        lv_label_set_text(brightness_status, "10-100% | Drag to adjust");
        lv_obj_set_hidden(brightness_status, true);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

