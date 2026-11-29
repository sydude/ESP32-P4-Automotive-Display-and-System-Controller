/**
 * @file basicrace1920x480v1_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "basicrace1920x480v1.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t basicrace1920x480v1_target = BASICRACE1920X480V1_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", NULL};
    static const char * translation_tags[] = {"dog", "cat", "house", NULL};
    static const char * translation_texts[] = {
        "This is a dog", "Das ist ein Hund", /* dog */
        "A curious little cat", "Eine neugierige kleine Katze", /* cat */
        "The house is cozy and warm", "Das Haus ist gemütlich und warm", /* house */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_default;
extern lv_font_t font_default_target1_data;
lv_font_t * font_bold_20;
extern lv_font_t font_bold_20_target1_data;
lv_font_t * font_bold_36;
extern lv_font_t font_bold_36_target1_data;
lv_font_t * font_body_symbols;
extern lv_font_t font_body_symbols_target1_data;
lv_font_t * font_body;
extern lv_font_t font_body_target1_data;
lv_font_t * font_dash_category_18;
extern lv_font_t font_dash_category_18_target1_data;
lv_font_t * font_dash_category_14;
extern lv_font_t font_dash_category_14_target1_data;
lv_font_t * font_dash_item_14;
extern lv_font_t font_dash_item_14_target1_data;

/*----------------
 * Images
 *----------------*/

/* Targets: target1 */
const void * screen_1_bg = NULL;
extern const void * screen_1_bg_target1_data;
const void * notch = NULL;
extern const void * notch_target1_data;
const void * startup_svt_logo = NULL;
extern const void * startup_svt_logo_target1_data;
const void * screen_1_logo = NULL;
extern const void * screen_1_logo_target1_data;
const void * raptor_front = NULL;
extern const void * raptor_front_target1_data;
const void * raptor_rear = NULL;
extern const void * raptor_rear_target1_data;
const void * rear_lights = NULL;
extern const void * rear_lights_target1_data;
const void * wide_lights = NULL;
extern const void * wide_lights_target1_data;
const void * amber_lights = NULL;
extern const void * amber_lights_target1_data;
const void * svt_switches = NULL;
extern const void * svt_switches_target1_data;
const void * svt_switch_1_on = NULL;
extern const void * svt_switch_1_on_target1_data;
const void * svt_switch_2_on = NULL;
extern const void * svt_switch_2_on_target1_data;
const void * svt_switch_3_on = NULL;
extern const void * svt_switch_3_on_target1_data;
const void * svt_switch_4_on = NULL;
extern const void * svt_switch_4_on_target1_data;
const void * svt_switch_1_off = NULL;
extern const void * svt_switch_1_off_target1_data;
const void * svt_switch_2_off = NULL;
extern const void * svt_switch_2_off_target1_data;
const void * svt_switch_3_off = NULL;
extern const void * svt_switch_3_off_target1_data;
const void * svt_switch_4_off = NULL;
extern const void * svt_switch_4_off_target1_data;
const void * rotary_plate = NULL;
extern const void * rotary_plate_target1_data;
const void * yellow_haltech_knob = NULL;
extern const void * yellow_haltech_knob_target1_data;
const void * red_haltech_knob = NULL;
extern const void * red_haltech_knob_target1_data;
const void * black_haltech_knob = NULL;
extern const void * black_haltech_knob_target1_data;

/*----------------
 * Global styles
 *----------------*/

lv_style_t style_screen_1_bg;
lv_style_t style_text_default;
lv_style_t style_startup_bg;
lv_style_t light_button_off;
lv_style_t light_button_amber_on;
lv_style_t light_button_wide_on;
lv_style_t light_button_rear_on;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_brightness;
lv_subject_t * amber_lights_on;
lv_subject_t * wide_lights_on;
lv_subject_t * rear_lights_on;
lv_subject_t * seat_eject_true;
lv_subject_t * haltech_rotary_1_angle;
lv_subject_t * haltech_rotary_2_angle;
lv_subject_t * haltech_rotary_3_angle;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void basicrace1920x480v1_init_gen(const char * asset_path)
{
    /* When running from the editor the theme set from the XML should overwrite this */
#if !defined(LV_EDITOR_PREVIEW)
#if LV_USE_THEME_SIMPLE
    lv_display_t * disp = lv_display_get_default();
    lv_theme_t * th = lv_theme_simple_init(disp);
    lv_display_set_theme(disp, th);
#else
    LV_LOG_WARN("Simple theme is selected in project.xml but LV_USE_THEME_SIMPLE is disabled");
#endif
#endif /*LV_EDITOR_PREVIEW*/


    /*----------------
     * Fonts
     *----------------*/

    /* Targets: target1 */

    #if BASICRACE1920X480V1_CHECK_COMPILE_TARGET(BASICRACE1920X480V1_TARGET_TARGET1)
    if (basicrace1920x480v1_check_target(BASICRACE1920X480V1_TARGET_TARGET1)) {
        if (!font_default) {
            /* font_default */
            /* get font 'font_default' from a C array */
            font_default = &font_default_target1_data;

        }
        if (!font_bold_20) {
            /* font_bold_20 */
            /* get font 'font_bold_20' from a C array */
            font_bold_20 = &font_bold_20_target1_data;

        }
        if (!font_bold_36) {
            /* font_bold_36 */
            /* get font 'font_bold_36' from a C array */
            font_bold_36 = &font_bold_36_target1_data;

        }
        if (!font_body_symbols) {
            /* font_body_symbols */
            /* get font 'font_body_symbols' from a C array */
            font_body_symbols = &font_body_symbols_target1_data;

        }
        if (!font_body) {
            /* font_body */
            /* get font 'font_body' from a C array */
            font_body = &font_body_target1_data;

        }
        if (!font_dash_category_18) {
            /* font_dash_category_18 */
            /* get font 'font_dash_category_18' from a C array */
            font_dash_category_18 = &font_dash_category_18_target1_data;

        }
        if (!font_dash_category_14) {
            /* font_dash_category_14 */
            /* get font 'font_dash_category_14' from a C array */
            font_dash_category_14 = &font_dash_category_14_target1_data;

        }
        if (!font_dash_item_14) {
            /* font_dash_item_14 */
            /* get font 'font_dash_item_14' from a C array */
            font_dash_item_14 = &font_dash_item_14_target1_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: target1 */
    #if BASICRACE1920X480V1_CHECK_COMPILE_TARGET(BASICRACE1920X480V1_TARGET_TARGET1)
    if (basicrace1920x480v1_check_target(BASICRACE1920X480V1_TARGET_TARGET1)) {
        /* screen_1_bg */
        if (!screen_1_bg) {
            screen_1_bg = &screen_1_bg_target1_data;
        }
        /* notch */
        if (!notch) {
            notch = &notch_target1_data;
        }
        /* startup_svt_logo */
        if (!startup_svt_logo) {
            startup_svt_logo = &startup_svt_logo_target1_data;
        }
        /* screen_1_logo */
        if (!screen_1_logo) {
            screen_1_logo = &screen_1_logo_target1_data;
        }
        /* raptor_front */
        if (!raptor_front) {
            raptor_front = &raptor_front_target1_data;
        }
        /* raptor_rear */
        if (!raptor_rear) {
            raptor_rear = &raptor_rear_target1_data;
        }
        /* rear_lights */
        if (!rear_lights) {
            rear_lights = &rear_lights_target1_data;
        }
        /* wide_lights */
        if (!wide_lights) {
            wide_lights = &wide_lights_target1_data;
        }
        /* amber_lights */
        if (!amber_lights) {
            amber_lights = &amber_lights_target1_data;
        }
        /* svt_switches */
        if (!svt_switches) {
            svt_switches = &svt_switches_target1_data;
        }
        /* svt_switch_1_on */
        if (!svt_switch_1_on) {
            svt_switch_1_on = &svt_switch_1_on_target1_data;
        }
        /* svt_switch_2_on */
        if (!svt_switch_2_on) {
            svt_switch_2_on = &svt_switch_2_on_target1_data;
        }
        /* svt_switch_3_on */
        if (!svt_switch_3_on) {
            svt_switch_3_on = &svt_switch_3_on_target1_data;
        }
        /* svt_switch_4_on */
        if (!svt_switch_4_on) {
            svt_switch_4_on = &svt_switch_4_on_target1_data;
        }
        /* svt_switch_1_off */
        if (!svt_switch_1_off) {
            svt_switch_1_off = &svt_switch_1_off_target1_data;
        }
        /* svt_switch_2_off */
        if (!svt_switch_2_off) {
            svt_switch_2_off = &svt_switch_2_off_target1_data;
        }
        /* svt_switch_3_off */
        if (!svt_switch_3_off) {
            svt_switch_3_off = &svt_switch_3_off_target1_data;
        }
        /* svt_switch_4_off */
        if (!svt_switch_4_off) {
            svt_switch_4_off = &svt_switch_4_off_target1_data;
        }
        /* rotary_plate */
        if (!rotary_plate) {
            rotary_plate = &rotary_plate_target1_data;
        }
        /* yellow_haltech_knob */
        if (!yellow_haltech_knob) {
            yellow_haltech_knob = &yellow_haltech_knob_target1_data;
        }
        /* red_haltech_knob */
        if (!red_haltech_knob) {
            red_haltech_knob = &red_haltech_knob_target1_data;
        }
        /* black_haltech_knob */
        if (!black_haltech_knob) {
            black_haltech_knob = &black_haltech_knob_target1_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_screen_1_bg);
        lv_style_init(&style_text_default);
        lv_style_init(&style_startup_bg);
        lv_style_init(&light_button_off);
        lv_style_init(&light_button_amber_on);
        lv_style_init(&light_button_wide_on);
        lv_style_init(&light_button_rear_on);

        lv_style_set_bg_image_src(&style_screen_1_bg, screen_1_bg);
        lv_style_set_text_color(&style_text_default, lv_color_hex(0xFFFFFF));
        lv_style_set_text_font(&style_text_default, font_default);
        lv_style_set_text_letter_space(&style_text_default, 0);
        lv_style_set_text_line_space(&style_text_default, 2);

        lv_style_set_bg_image_src(&style_startup_bg, screen_1_bg);
        lv_style_set_text_color(&style_text_default, lv_color_hex(0xFFFFFF));
        lv_style_set_text_font(&style_text_default, font_default);
        lv_style_set_text_letter_space(&style_text_default, 0);
        lv_style_set_text_line_space(&style_text_default, 2);

        lv_style_set_bg_color(&light_button_off, lv_color_hex(0x353A42));
        lv_style_set_radius(&light_button_off, 12);
        lv_style_set_bg_color(&light_button_amber_on, lv_color_hex(0xC77B0A));
        lv_style_set_bg_color(&light_button_wide_on, lv_color_hex(0xe3e3e3));
        lv_style_set_bg_color(&light_button_rear_on, lv_color_hex(0xe3e3e3));

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    subject_brightness = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_brightness, 75);
    amber_lights_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(amber_lights_on, 0);
    wide_lights_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(wide_lights_on, 0);
    rear_lights_on = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(rear_lights_on, 0);
    seat_eject_true = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(seat_eject_true, 0);
    haltech_rotary_1_angle = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(haltech_rotary_1_angle, 0);
    haltech_rotary_2_angle = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(haltech_rotary_2_angle, 0);
    haltech_rotary_3_angle = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(haltech_rotary_3_angle, 0);

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_default, "font_default");
    check_font(&font_bold_20, "font_bold_20");
    check_font(&font_bold_36, "font_bold_36");
    check_font(&font_body_symbols, "font_body_symbols");
    check_font(&font_body, "font_body");
    check_font(&font_dash_category_18, "font_dash_category_18");
    check_font(&font_dash_category_14, "font_dash_category_14");
    check_font(&font_dash_item_14, "font_dash_item_14");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_default", font_default);
    lv_xml_register_font(NULL, "font_bold_20", font_bold_20);
    lv_xml_register_font(NULL, "font_bold_36", font_bold_36);
    lv_xml_register_font(NULL, "font_body_symbols", font_body_symbols);
    lv_xml_register_font(NULL, "font_body", font_body);
    lv_xml_register_font(NULL, "font_dash_category_18", font_dash_category_18);
    lv_xml_register_font(NULL, "font_dash_category_14", font_dash_category_14);
    lv_xml_register_font(NULL, "font_dash_item_14", font_dash_item_14);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_brightness", subject_brightness);
    lv_xml_register_subject(NULL, "amber_lights_on", amber_lights_on);
    lv_xml_register_subject(NULL, "wide_lights_on", wide_lights_on);
    lv_xml_register_subject(NULL, "rear_lights_on", rear_lights_on);
    lv_xml_register_subject(NULL, "seat_eject_true", seat_eject_true);
    lv_xml_register_subject(NULL, "haltech_rotary_1_angle", haltech_rotary_1_angle);
    lv_xml_register_subject(NULL, "haltech_rotary_2_angle", haltech_rotary_2_angle);
    lv_xml_register_subject(NULL, "haltech_rotary_3_angle", haltech_rotary_3_angle);

    /* Register callbacks */

    /* Register easing callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if defined(LV_USE_XML) && LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "screen_1_bg", screen_1_bg);
    lv_xml_register_image(NULL, "notch", notch);
    lv_xml_register_image(NULL, "startup_svt_logo", startup_svt_logo);
    lv_xml_register_image(NULL, "screen_1_logo", screen_1_logo);
    lv_xml_register_image(NULL, "raptor_front", raptor_front);
    lv_xml_register_image(NULL, "raptor_rear", raptor_rear);
    lv_xml_register_image(NULL, "rear_lights", rear_lights);
    lv_xml_register_image(NULL, "wide_lights", wide_lights);
    lv_xml_register_image(NULL, "amber_lights", amber_lights);
    lv_xml_register_image(NULL, "svt_switches", svt_switches);
    lv_xml_register_image(NULL, "svt_switch_1_on", svt_switch_1_on);
    lv_xml_register_image(NULL, "svt_switch_2_on", svt_switch_2_on);
    lv_xml_register_image(NULL, "svt_switch_3_on", svt_switch_3_on);
    lv_xml_register_image(NULL, "svt_switch_4_on", svt_switch_4_on);
    lv_xml_register_image(NULL, "svt_switch_1_off", svt_switch_1_off);
    lv_xml_register_image(NULL, "svt_switch_2_off", svt_switch_2_off);
    lv_xml_register_image(NULL, "svt_switch_3_off", svt_switch_3_off);
    lv_xml_register_image(NULL, "svt_switch_4_off", svt_switch_4_off);
    lv_xml_register_image(NULL, "rotary_plate", rotary_plate);
    lv_xml_register_image(NULL, "yellow_haltech_knob", yellow_haltech_knob);
    lv_xml_register_image(NULL, "red_haltech_knob", red_haltech_knob);
    lv_xml_register_image(NULL, "black_haltech_knob", black_haltech_knob);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
#endif
}

void basicrace1920x480v1_set_target(uint32_t target)
{
    basicrace1920x480v1_target = target;
}

uint32_t basicrace1920x480v1_get_target(void)
{
    return basicrace1920x480v1_target;
}

bool basicrace1920x480v1_check_target(uint32_t target)
{
    return (basicrace1920x480v1_target & target) ? true : false;
}

/* Callbacks */

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}