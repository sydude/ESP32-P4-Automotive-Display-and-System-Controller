/* Real LVGL + compiled UI and firmware handler; I2C and NVS are mocked. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "brightness_control.h"
#include "brightness_subject.h"
#include "nvs.h"
#include "nvs_flash.h"

static const char *mode;
static int attempts;
static uint8_t writes[32][2];
static bool fail_writes;
static bool fail_apply;
_Alignas(64) static uint8_t framebuffer[1920 * 480 * 3];
static lv_point_t pointer;
static bool pointer_down, bad_touch_report;
static int flushes;

static int stored = -1;
static int pending = -1;
static int commit_attempts;
static bool fail_commit;

esp_err_t nvs_flash_init(void)
{
    return strcmp(mode, "nvs_unavailable") == 0 ? ESP_FAIL : ESP_OK;
}
esp_err_t nvs_open(const char *name, nvs_open_mode_t access, nvs_handle_t *handle)
{
    assert(strcmp(name, "display") == 0);
    if (strcmp(mode, "nvs_unavailable") == 0) return ESP_FAIL;
    if (access == NVS_READONLY && stored < 0) return ESP_ERR_NVS_NOT_FOUND;
    *handle = access == NVS_READONLY ? 1 : 2;
    return ESP_OK;
}
esp_err_t nvs_get_u8(nvs_handle_t handle, const char *key, uint8_t *value)
{
    assert(handle == 1 && strcmp(key, "brightness") == 0);
    *value = (uint8_t)stored;
    return ESP_OK;
}
esp_err_t nvs_set_u8(nvs_handle_t handle, const char *key, uint8_t value)
{
    assert(handle == 2 && strcmp(key, "brightness") == 0 && value >= 10 && value <= 100);
    pending = value;
    return ESP_OK;
}
esp_err_t nvs_commit(nvs_handle_t handle)
{
    assert(handle == 2 && pending >= 0);
    ++commit_attempts;
    if (fail_commit) return ESP_FAIL;
    stored = pending;
    return ESP_OK;
}
void nvs_close(nvs_handle_t handle)
{
    assert(handle == 1 || handle == 2);
    pending = -1;
}

esp_err_t i2c_master_probe(i2c_master_bus_handle_t bus, uint16_t address, int timeout)
{
    assert(bus == (void *)1 && address == 0x45 && timeout == 20);
    return strcmp(mode, "probe_failure") == 0 ? ESP_FAIL : ESP_OK;
}
esp_err_t i2c_master_bus_add_device(i2c_master_bus_handle_t bus, const i2c_device_config_t *cfg, i2c_master_dev_handle_t *out)
{
    assert(bus == (void *)1 && cfg->device_address == 0x45 && cfg->scl_speed_hz == 100000);
    *out = (void *)2;
    return ESP_OK;
}
esp_err_t i2c_master_transmit(i2c_master_dev_handle_t dev, const uint8_t *data, size_t size, int timeout)
{
    assert(dev == (void *)2 && size == 2 && timeout == 20);
    assert(attempts < (int)(sizeof(writes) / sizeof(writes[0])));
    memcpy(writes[attempts++], data, size);
    return fail_writes || (fail_apply && data[0] == 0xAA)
        || (strcmp(mode, "diagnostic_mid_failure") == 0 && attempts == 8) ? ESP_FAIL : ESP_OK;
}

static void expect_level(int start, uint8_t value)
{
    assert(start >= 0 && start + 1 < attempts);
    assert(writes[start][0] == 0xAB && writes[start][1] == value);
    assert(writes[start + 1][0] == 0xAA && writes[start + 1][1] == 0x01);
}

static void flush(lv_display_t *display, const lv_area_t *area, uint8_t *pixels)
{
    (void)area; (void)pixels;
    ++flushes;
    lv_display_flush_ready(display);
}
static void read_pointer(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;
    brightness_control_report_touch(data, pointer, pointer_down && !bad_touch_report,
                                    !pointer_down && !bad_touch_report);
}
static void run_ms(unsigned ms)
{
    for (unsigned i = 0; i < ms; i += 5) {
        lv_tick_inc(5);
        lv_timer_handler();
    }
}
#ifndef CONFIG_BACKLIGHT_DIAGNOSTIC
static void count_event(lv_event_t *event)
{
    int *count = lv_event_get_user_data(event);
    ++*count;
}

static void check_off_and_wake(lv_obj_t *screen, lv_obj_t *slider, lv_indev_t *input,
                               const lv_area_t *track, int wake_percent)
{
    int presses = 0, clicks = 0, hovers = 0;
    lv_obj_t *button = lv_button_create(screen);
    lv_obj_set_pos(button, 50, 50);
    lv_obj_set_size(button, 150, 80);
    lv_obj_add_event_cb(button, count_event, LV_EVENT_PRESSED, &presses);
    lv_obj_add_event_cb(button, count_event, LV_EVENT_CLICKED, &clicks);
    lv_obj_add_event_cb(button, count_event, LV_EVENT_HOVER_OVER, &hovers);
    lv_obj_update_layout(screen);
    lv_point_t left = {track->x1, (track->y1 + track->y2) / 2};

    /* A pending ordinary setting must not replace the saved wake level. */
    lv_subject_set_int(brightness_subject(), 31);
    lv_obj_send_event(slider, LV_EVENT_RELEASED, NULL);
    run_ms(9000);
    pointer = (lv_point_t){track->x1 + (track->x2 - track->x1) * 31 / 100, left.y};
    pointer_down = true;
    lv_indev_read(input);
    pointer = left;
    lv_indev_read(input);
    run_ms(11000);
    assert(lv_slider_get_value(slider) == 0 && commit_attempts == 0);
    pointer_down = false;
    lv_indev_read(input);
    expect_level(attempts - 2, 0xFF);
    int off_attempts = attempts;
    run_ms(15000);
    assert(commit_attempts == 0 && attempts == off_attempts);

    /* Wake over a real LVGL button. An I2C error cannot end that gesture. */
    pointer = (lv_point_t){100, 90};
    pointer_down = true;
    lv_indev_read(input);
    expect_level(attempts - 2, 255 - 255 * wake_percent / 100);
    assert(lv_slider_get_value(slider) == wake_percent);
    assert(presses == 0 && clicks == 0 && hovers == 0);
    bad_touch_report = true;
    lv_indev_read(input);
    bad_touch_report = false;
    run_ms(700);
    pointer = left;
    run_ms(100);
    pointer_down = false;
    lv_indev_read(input);
    assert(presses == 0 && clicks == 0 && hovers == 0 && lv_slider_get_value(slider) == wake_percent);

    pointer = (lv_point_t){100, 90};
    pointer_down = true;
    lv_indev_read(input);
    pointer_down = false;
    lv_indev_read(input);
    assert(presses == 1 && clicks == 1);

    /* A failed wake stays locked. Only a separate, fresh tap can retry. */
    lv_subject_set_int(brightness_subject(), 0);
    lv_obj_send_event(slider, LV_EVENT_RELEASED, NULL);
    fail_writes = true;
    pointer_down = true;
    lv_indev_read(input);
    int failed_attempts = attempts;
    run_ms(300);
    assert(attempts == failed_attempts && lv_slider_get_value(slider) == 0);
    fail_writes = false;
    pointer_down = false;
    lv_indev_read(input);
    pointer_down = true;
    lv_indev_read(input);
    assert(lv_slider_get_value(slider) == wake_percent);
    pointer_down = false;
    lv_indev_read(input);
    run_ms(11000);
    assert(presses == 1 && clicks == 1 && commit_attempts == 0);

    /* Power loss while Off restores the same preference at next reveal. */
    lv_subject_set_int(brightness_subject(), 0);
    lv_obj_send_event(slider, LV_EVENT_RELEASED, NULL);
    lv_screen_load(lv_obj_create(NULL));
    lv_obj_delete(screen);
    brightness_control_init((void *)1);
    brightness_control_restore();
    expect_level(attempts - 2, 255 - 255 * wake_percent / 100);
    assert(commit_attempts == 0);
    lv_indev_data_t first_touch = {0};
    brightness_control_report_touch(&first_touch, pointer, true, false);
    assert(first_touch.state == LV_INDEV_STATE_PRESSED);
}
#endif
#ifdef CONFIG_BACKLIGHT_DIAGNOSTIC
static void (*worker)(void *);
static int delays, deletes;
int xTaskCreate(void (*task)(void *), const char *name, unsigned stack, void *arg, unsigned priority, void *handle)
{
    (void)name; (void)stack; (void)arg; (void)priority; (void)handle;
    if (strcmp(mode, "task_failure") == 0) return 0;
    assert(!worker);
    worker = task;
    return 1;
}
void vTaskDelay(unsigned ms)
{
    assert(ms == 3000);
    ++delays;
    int before = attempts;
    lv_subject_set_int(brightness_subject(), 42);
    run_ms(ms);
    assert(attempts == before); /* Slider subject cannot introduce writes. */
}
void vTaskDelete(void *task) { assert(!task); ++deletes; }
#endif
int main(int argc, char **argv)
{
    assert(argc >= 2);
    mode = argv[1];
    fail_writes = strcmp(mode, "init_write_failure") == 0;
    if (strcmp(mode, "saved_bronco") == 0) stored = 38;
    if (strcmp(mode, "saved_min") == 0 || strcmp(mode, "off_min") == 0) stored = 10;
    if (strcmp(mode, "off_bronco") == 0) stored = 38;
    if (strcmp(mode, "saved_max") == 0) stored = 100;
    if (strcmp(mode, "invalid_low") == 0) stored = 0;
    if (strcmp(mode, "invalid_high") == 0) stored = 101;
    const bool bronco = strcmp(mode, "success_bronco") == 0 || strcmp(mode, "saved_bronco") == 0
                        || strcmp(mode, "off_bronco") == 0;
    int boot_percent = stored >= 10 && stored <= 100 ? stored : 75;

    brightness_control_init((void *)1);
#ifndef CONFIG_BACKLIGHT_DIAGNOSTIC
    if (attempts == 2) expect_level(0, 0xFF);
    brightness_control_restore();
#endif
    lv_init();
    lv_display_t *display = lv_display_create(1920, 480);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB888);
    lv_display_set_buffers(display, framebuffer, NULL, sizeof(framebuffer), LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(display, flush);
    basicrace1920x480v1_init(NULL);
    lv_obj_t *screen = bronco ? screen_bronco_create() : screen_main_create();
    brightness_control_attach(screen);
    lv_screen_load(screen);
    lv_indev_t *input = lv_indev_create();
    lv_indev_set_type(input, LV_INDEV_TYPE_POINTER);
    lv_indev_set_display(input, display);
    lv_indev_set_read_cb(input, read_pointer);
    lv_obj_update_layout(screen);
    lv_refr_now(display);
    run_ms(100);
    lv_obj_t *slider = lv_obj_find_by_name(screen, "brightness_slider");
    lv_obj_t *percent = lv_obj_find_by_name(screen, "brightness_percent");
    lv_obj_t *status = lv_obj_find_by_name(screen, "brightness_status");
    assert(slider && percent && status);
    assert(flushes > 0);
    assert(lv_obj_get_width(slider) > 0 && lv_obj_get_height(slider) > 0);
    lv_area_t coords, card;
    lv_obj_get_coords(slider, &coords);
    lv_obj_get_coords(lv_obj_get_parent(slider), &card);
    assert(card.x1 >= 0 && card.x2 < 1920);
    assert(card.y1 >= 0 && card.y2 < 480);
    assert(coords.x1 >= card.x1 && coords.x2 <= card.x2);
    assert(lv_slider_get_max_value(slider) == 100);
#ifdef CONFIG_BACKLIGHT_DIAGNOSTIC
    assert(lv_slider_get_min_value(slider) == 10);
    assert(lv_obj_has_state(slider, LV_STATE_DISABLED));
    assert(attempts == 0);
    if (strcmp(mode, "probe_failure") == 0 || strcmp(mode, "task_failure") == 0) {
        assert(!worker);
        return 0;
    }
    assert(worker);
    fail_writes = strcmp(mode, "diagnostic_failure") == 0;
    worker(NULL);
    assert(deletes == 1);
    if (fail_writes) {
        assert(attempts == 2 && delays == 0);
        assert(writes[0][0] == 0xAB && writes[0][1] == 0x00);
        assert(writes[1][0] == 0xAB && writes[1][1] == 0x40);
    } else {
        const bool aborted = strcmp(mode, "diagnostic_mid_failure") == 0;
        const int cycle_levels = aborted ? 4 : 6;
        assert(attempts == 2 * (cycle_levels + 1));
        assert(delays == (aborted ? 3 : 6));
        for (int step = 0; step < cycle_levels; ++step) {
            expect_level(2 * step, step % 2 == 0 ? 0x00 : 0xE6);
        }
        expect_level(2 * cycle_levels, 0x40);
    }
    int diagnostic_before = attempts;
    run_ms(10000);
    brightness_control_attach(screen);
    run_ms(10000);
    assert(attempts == diagnostic_before && deletes == 1);
    puts("Diagnostic payloads, holds, bounded failure, slider isolation and single run passed");
    return 0;
#endif
    if (strcmp(mode, "probe_failure") == 0 || fail_writes) {
        assert(lv_obj_has_state(slider, LV_STATE_DISABLED));
        assert(strcmp(lv_label_get_text(percent), "Unavailable") == 0);
        assert(attempts == (fail_writes ? 1 : 0));
        puts("Startup failure safely disables brightness UI");
        return 0;
    }
    assert(attempts == 4 && commit_attempts == 0);
    expect_level(2, 255 - 255 * boot_percent / 100);
    assert(lv_subject_get_int(brightness_subject()) == boot_percent);
    assert(lv_slider_get_value(slider) == boot_percent);
    char expected_label[8];
    snprintf(expected_label, sizeof(expected_label), "%d%%", boot_percent);
    assert(strcmp(lv_label_get_text(percent), expected_label) == 0);
#ifndef CONFIG_BACKLIGHT_DIAGNOSTIC
    assert(lv_slider_get_min_value(slider) == 0);
    if (strncmp(mode, "off_", 4) == 0) {
        check_off_and_wake(screen, slider, input, &coords, boot_percent);
        return 0;
    }
#endif
    if (strcmp(mode, "success") != 0 && strcmp(mode, "success_bronco") != 0 &&
        strcmp(mode, "update_failure") != 0) {
        /* Release before the next timer tick, then retry a failed commit. */
        lv_subject_set_int(brightness_subject(), 31);
        fail_commit = strcmp(mode, "commit_failure") == 0;
        lv_obj_send_event(slider, LV_EVENT_RELEASED, NULL);
        assert(attempts == 6 && !lv_obj_has_state(slider, LV_STATE_DISABLED));
        expect_level(4, 255 - 255 * 31 / 100);
        run_ms(9995);
        assert(commit_attempts == 0);
        run_ms(5);
        if (strcmp(mode, "nvs_unavailable") == 0) {
            assert(stored == -1 && commit_attempts == 0);
            return 0;
        }
        if (fail_commit) {
            assert(stored == -1 && commit_attempts == 1);
            fail_commit = false;
            lv_obj_send_event(slider, LV_EVENT_RELEASED, NULL);
            run_ms(10000);
        }
        assert(stored == 31 && commit_attempts == (strcmp(mode, "commit_failure") == 0 ? 2 : 1));
        return 0;
    }
    if (strcmp(mode, "update_failure") == 0) {
        fail_apply = true;
        lv_subject_set_int(brightness_subject(), 50);
        run_ms(100);
        assert(attempts == 6 && lv_obj_has_state(slider, LV_STATE_DISABLED));
        expect_level(4, 0x80);
        assert(lv_subject_get_int(brightness_subject()) == 75);
        assert(strstr(lv_label_get_text(status), "Write failed"));
        run_ms(500);
        lv_obj_send_event(slider, LV_EVENT_RELEASED, NULL);
        assert(attempts == 6 && stored == -1 && commit_attempts == 0);
        puts("Failed update restores last sent value and stops retries");
        return 0;
    }
    /* A real LVGL pointer press and drag drives the compiled slider binding. */
    pointer = (lv_point_t){480, (coords.y1 + coords.y2) / 2};
    pointer_down = true;
    run_ms(100);
    pointer_down = false;
    run_ms(100);
    assert(attempts == 4 && lv_subject_get_int(brightness_subject()) == 75);
    pointer = (lv_point_t){coords.x1 + (coords.x2 - coords.x1) * 65 / 90, (coords.y1 + coords.y2) / 2};
    pointer_down = true;
    run_ms(100);
    pointer.x = coords.x1 + (coords.x2 - coords.x1) * 4 / 100;
    run_ms(100);
    assert(lv_subject_get_int(brightness_subject()) == 10);
    expect_level(attempts - 2, 0xE6);
    pointer.x = coords.x2;
    run_ms(100);
    assert(commit_attempts == 0);
    pointer_down = false;
    run_ms(100);
    assert(commit_attempts == 0);
    run_ms(10000);
    assert(commit_attempts == 1 && stored == 100);
    lv_obj_send_event(slider, LV_EVENT_RELEASED, NULL);
    run_ms(10000);
    assert(commit_attempts == 1);
    assert(lv_subject_get_int(brightness_subject()) == 100);
    expect_level(attempts - 2, 0x00);
    assert(strcmp(lv_label_get_text(percent), "100%") == 0);
    pointer.x = coords.x1 + (coords.x2 - coords.x1) / 2;
    pointer_down = true;
    run_ms(100);
    pointer_down = false;
    run_ms(100);
    assert(lv_subject_get_int(brightness_subject()) >= 49 && lv_subject_get_int(brightness_subject()) <= 51);
    int last_touch = lv_subject_get_int(brightness_subject());
    run_ms(10000);
    assert(commit_attempts == 2 && stored == last_touch);
    int before = attempts;
    run_ms(250);
    assert(attempts == before); /* No redundant writes. */
    lv_subject_set_int(brightness_subject(), -100);
    run_ms(100);
    assert(lv_subject_get_int(brightness_subject()) == 10);
    expect_level(attempts - 2, 0xE6);
    lv_subject_set_int(brightness_subject(), 1000);
    run_ms(100);
    assert(lv_subject_get_int(brightness_subject()) == 100);
    expect_level(attempts - 2, 0x00);
    /* Latest value wins within a timer period. */
    before = attempts;
    lv_subject_set_int(brightness_subject(), 20);
    lv_subject_set_int(brightness_subject(), 40);
    lv_subject_set_int(brightness_subject(), 75);
    run_ms(100);
    assert(attempts == before + 2);
    expect_level(before, 0x40);
    if (argc > 2) {
        lv_obj_invalidate(screen);
        lv_refr_now(display);
        assert(flushes > 0);
        FILE *image = fopen(argv[2], "wb");
        assert(image);
        fprintf(image, "P6\n1920 480\n255\n");
        /* LVGL RGB888 stores B,G,R bytes; PPM expects R,G,B. */
        for (size_t i = 0; i < sizeof(framebuffer); i += 3) {
            fputc(framebuffer[i + 2], image);
            fputc(framebuffer[i + 1], image);
            fputc(framebuffer[i], image);
        }
        fclose(image);
    }
    lv_obj_t *empty = lv_obj_create(NULL);
    lv_screen_load(empty);
    lv_obj_delete(screen);
    before = attempts;
    lv_subject_set_int(brightness_subject(), 50);
    run_ms(100);
    assert(attempts == before); /* Timer is gone with its screen. */
    brightness_control_init((void *)1);
    expect_level(before, 0xFF);
    brightness_control_restore();
    expect_level(before + 2, 255 - 255 * last_touch / 100);
    assert(stored == last_touch && commit_attempts == 2);
    puts("Pointer drag, bounds, label binding, coalescing, and lifecycle passed");
    return 0;
}
