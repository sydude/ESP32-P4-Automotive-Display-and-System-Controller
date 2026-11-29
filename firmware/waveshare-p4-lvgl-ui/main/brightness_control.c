#include "brightness_control.h"
#include "brightness_subject.h"
#include "esp_log.h"
#ifdef ESP_PLATFORM
#include "sdkconfig.h"
#endif
#ifdef CONFIG_BACKLIGHT_DIAGNOSTIC
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#else
#include "nvs.h"
#include "nvs_flash.h"
#endif

/* 8.8inch DSI LCD backlight protocol, verified on the panel.
 * The DSI driver owns bus creation and the C0/C2/AC/AB/AA/AD init sequence.
 * Never replay that sequence here: it also affects the shared touch hardware.
 */
#define BACKLIGHT_ADDRESS 0x45
#define BACKLIGHT_LEVEL_REGISTER 0xAB
#define BACKLIGHT_APPLY_REGISTER 0xAA
#define BACKLIGHT_TIMEOUT_MS 20
#define BRIGHTNESS_UPDATE_MS 50
#define BRIGHTNESS_SAVE_DELAY_MS 10000
#define BRIGHTNESS_DEFAULT 75
#define BRIGHTNESS_MIN 10
#define BRIGHTNESS_MAX 100
#define NVS_NAMESPACE "display"
#define NVS_KEY "brightness"

static const char *TAG = "brightness";
static i2c_master_dev_handle_t backlight;
static esp_err_t backlight_error = ESP_ERR_INVALID_STATE;
static int applied_percent = -1; /* Last successful transmit, not readback. */
static int saved_percent = -1; /* No valid NVS value yet. */
static lv_obj_t *slider;
static lv_obj_t *percent_label;
static lv_obj_t *status_label;
static lv_timer_t *update_timer;

#ifndef CONFIG_BACKLIGHT_DIAGNOSTIC
static lv_timer_t *save_timer;
static int pending_percent;

static void load_preference(void)
{
    saved_percent = -1;
    nvs_handle_t handle;
    esp_err_t err = nvs_flash_init();
    if (err == ESP_OK) {
        err = nvs_open(NVS_NAMESPACE, NVS_READONLY, &handle);
    }
    uint8_t percent;
    if (err == ESP_OK) {
        err = nvs_get_u8(handle, NVS_KEY, &percent);
        nvs_close(handle);
    }
    if (err == ESP_OK) {
        if (percent >= BRIGHTNESS_MIN && percent <= BRIGHTNESS_MAX) {
            saved_percent = percent;
        } else {
            ESP_LOGW(TAG, "Ignoring invalid stored brightness %u%%", (unsigned)percent);
        }
    } else if (err != ESP_ERR_NVS_NOT_FOUND) {
        ESP_LOGW(TAG, "Cannot load brightness: %s", esp_err_to_name(err));
    }
}

static void save_preference(int percent)
{
    if (percent == saved_percent) {
        return;
    }
    nvs_handle_t handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err == ESP_OK) {
        err = nvs_set_u8(handle, NVS_KEY, (uint8_t)percent);
        if (err == ESP_OK) {
            err = nvs_commit(handle);
        }
        nvs_close(handle);
    }
    if (err == ESP_OK) {
        saved_percent = percent;
    } else {
        saved_percent = -1;
        ESP_LOGW(TAG, "Cannot save brightness %d%%: %s", percent, esp_err_to_name(err));
    }
}
#endif

static int clamp_percent(int value)
{
    return value < 0 ? 0 : value > BRIGHTNESS_MAX ? BRIGHTNESS_MAX : value;
}

static esp_err_t write_percent(int percent)
{
    percent = clamp_percent(percent);
    /* The LCD takes an inverted level followed by a separate apply write. */
    const uint8_t level[] = {BACKLIGHT_LEVEL_REGISTER, (uint8_t)(255U - 255U * (unsigned)percent / 100U)};
    const uint8_t apply[] = {BACKLIGHT_APPLY_REGISTER, 0x01};
    esp_err_t err = i2c_master_transmit(backlight, level, sizeof(level), BACKLIGHT_TIMEOUT_MS);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Backlight level write failed at %d%%: %s", percent, esp_err_to_name(err));
        return err;
    }
    err = i2c_master_transmit(backlight, apply, sizeof(apply), BACKLIGHT_TIMEOUT_MS);
    if (err == ESP_OK) {
        applied_percent = percent;
        ESP_LOGI(TAG, "Backlight I2C OK: %d%%, 0x%02X: AB %02X then AA 01",
                 percent, BACKLIGHT_ADDRESS, (unsigned)level[1]);
    } else {
        ESP_LOGE(TAG, "Backlight apply write failed at %d%%: %s", percent, esp_err_to_name(err));
    }
    return err;
}

esp_err_t brightness_control_set(int percent)
{
    if (backlight == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    return write_percent(percent);
}

void brightness_control_restore(void)
{
    if (backlight_error == ESP_OK) {
        backlight_error = brightness_control_set(saved_percent >= 0 ? saved_percent : BRIGHTNESS_DEFAULT);
    }
}

#ifdef CONFIG_BACKLIGHT_DIAGNOSTIC
/* No LVGL access in this worker. The diagnostic build never creates the
 * slider timer; the I2C master driver serializes transactions with touch.
 * A brightness transaction may occur between touch transactions, but never
 * writes any touch register or replays panel initialization.
 */
static bool diagnostic_started;
static void backlight_diagnostic(void *arg)
{
    (void)arg;
    ESP_LOGW(TAG, "DIAG begin: 3 cycles, 100%%/10%%, 3000 ms each; slider writes disabled");
    bool failed = false;
    for (unsigned step = 0; step < 6; ++step) {
        const int percent = step % 2 == 0 ? 100 : 10;
        ESP_LOGI(TAG, "DIAG cycle %u/3: command %d%%, hold 3000 ms", step / 2 + 1, percent);
        if (write_percent(percent) != ESP_OK) {
            failed = true;
            ESP_LOGE(TAG, "DIAG aborted after write failure; no further cycle commands");
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
    /* One bounded recovery attempt even after failure, never a retry loop. */
    ESP_LOGI(TAG, "DIAG restore: command 75%%");
    esp_err_t restore = write_percent(BRIGHTNESS_DEFAULT);
    ESP_LOGW(TAG, "DIAG end: cycles=%s, restore=%s; slider stays disabled; ACK is not optical feedback",
             failed ? "aborted" : "complete", esp_err_to_name(restore));
    vTaskDelete(NULL);
}
#endif

void brightness_control_init(i2c_master_bus_handle_t bus)
{
    /* Reuse the vendor's existing bus; GT9271 is a separate 0x14 device. */
    backlight_error = i2c_master_probe(bus, BACKLIGHT_ADDRESS, BACKLIGHT_TIMEOUT_MS);
    if (backlight_error == ESP_OK) {
        const i2c_device_config_t config = {
            .dev_addr_length = I2C_ADDR_BIT_LEN_7,
            .device_address = BACKLIGHT_ADDRESS,
            .scl_speed_hz = 100000,
        };
        backlight_error = i2c_master_bus_add_device(bus, &config, &backlight);
    }
#ifndef CONFIG_BACKLIGHT_DIAGNOSTIC
    if (backlight_error == ESP_OK) {
        /* Keep the panel dark until the first screen is ready. */
        backlight_error = write_percent(0);
        load_preference();
    }
#endif
    if (backlight_error != ESP_OK) {
        ESP_LOGW(TAG, "Backlight unavailable: %s; display and touch continue", esp_err_to_name(backlight_error));
    } else {
#ifdef CONFIG_BACKLIGHT_DIAGNOSTIC
        ESP_LOGW(TAG, "DIAG ready: backlight registered; test starts when UI attaches");
#else
        ESP_LOGI(TAG, "Backlight initialized at %d%%", applied_percent);
#endif
    }
}

static void show_failure(void)
{
    lv_obj_add_state(slider, LV_STATE_DISABLED);
    if (applied_percent >= BRIGHTNESS_MIN) {
        lv_subject_set_int(brightness_subject(), applied_percent);
        lv_label_set_text(status_label, "Write failed | Last sent value shown | Reboot to retry");
    } else {
        lv_label_set_text(percent_label, "Unavailable");
        lv_label_set_text(status_label, "Backlight unavailable | Display and touch still active");
    }
}

#ifndef CONFIG_BACKLIGHT_DIAGNOSTIC
static void apply_slider_value(void)
{
    /* This timer and read_touch run in the same LVGL task. No competing worker
     * can interrupt GT9271's status/point/clear transaction sequence.
     * The synchronous I2C master API also serializes bus transactions.
     */
    int requested = lv_subject_get_int(brightness_subject());
    if (requested < BRIGHTNESS_MIN || requested > BRIGHTNESS_MAX) {
        requested = requested < BRIGHTNESS_MIN ? BRIGHTNESS_MIN : BRIGHTNESS_MAX;
        lv_subject_set_int(brightness_subject(), requested);
    }
    if (requested == applied_percent) {
        return;
    }
    backlight_error = write_percent(requested);
    if (backlight_error != ESP_OK) {
        show_failure();
        lv_timer_pause(update_timer); /* No retry storm on a shared bus. */
    }
}

static void update_brightness(lv_timer_t *timer)
{
    (void)timer;
    apply_slider_value();
}

static void save_timer_expired(lv_timer_t *timer)
{
    lv_timer_pause(timer);
    save_preference(pending_percent);
}

static void slider_pressed(lv_event_t *event)
{
    (void)event;
    lv_timer_pause(save_timer);
}

static void slider_released(lv_event_t *event)
{
    (void)event;
    if (backlight_error != ESP_OK) {
        return;
    }
    /* A short tap can finish before the 50 ms update timer runs. */
    apply_slider_value();
    if (backlight_error == ESP_OK) {
        pending_percent = applied_percent;  // Remember the value at release
        lv_timer_reset(save_timer);         // Start counting 10 seconds from now
        lv_timer_resume(save_timer);        // Let the timer run
    }
}
#endif

static void screen_deleted(lv_event_t *event)
{
    (void)event;
    if (update_timer) {
        lv_timer_delete(update_timer);
        update_timer = NULL;
    }
#ifndef CONFIG_BACKLIGHT_DIAGNOSTIC
    if (save_timer) {
        lv_timer_delete(save_timer);
        save_timer = NULL;
    }
#endif
    slider = percent_label = status_label = NULL;
}

void brightness_control_attach(lv_obj_t *screen)
{
    slider = lv_obj_find_by_name(screen, "brightness_slider");
    percent_label = lv_obj_find_by_name(screen, "brightness_percent");
    status_label = lv_obj_find_by_name(screen, "brightness_status");
    if (!slider || !percent_label || !status_label) {
        /* A stale export must never result in writes from an invisible control. */
        ESP_LOGE(TAG, "Missing brightness widgets; regenerate and sync the LVGL Pro project");
        return;
    }
    /* The Raptor layout keeps its display and sound controls on the right. */
    lv_obj_add_event_cb(screen, screen_deleted, LV_EVENT_DELETE, NULL);
    if (backlight_error != ESP_OK) {
        show_failure();
        return;
    }
#ifdef CONFIG_BACKLIGHT_DIAGNOSTIC
    lv_obj_add_state(slider, LV_STATE_DISABLED);
    lv_label_set_text(percent_label, "Diagnostic");
    lv_label_set_text(status_label, "Backlight test | See serial log");
    if (!diagnostic_started) {
        diagnostic_started = true; /* Run once per boot, even if screen is recreated. */
        if (xTaskCreate(backlight_diagnostic, "backlight_diag", 4096, NULL, 2, NULL) != pdPASS) {
            lv_label_set_text(status_label, "Backlight test could not start");
            ESP_LOGE(TAG, "DIAG task creation failed; no brightness commands sent");
        }
    }
#else
    lv_subject_set_int(brightness_subject(), applied_percent);
    update_timer = lv_timer_create(update_brightness, BRIGHTNESS_UPDATE_MS, NULL);
    if (!update_timer) {
        lv_obj_add_state(slider, LV_STATE_DISABLED);
        lv_label_set_text(status_label, "Brightness updates unavailable | Reboot to retry");
        ESP_LOGE(TAG, "Could not allocate brightness timer");
        return;
    }
    save_timer = lv_timer_create(save_timer_expired, BRIGHTNESS_SAVE_DELAY_MS, NULL);
    if (!save_timer) {
        ESP_LOGE(TAG, "Could not allocate brightness save timer");
        return;
    }
    lv_timer_pause(save_timer);
    lv_obj_add_event_cb(slider, slider_pressed, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(slider, slider_released, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(slider, slider_released, LV_EVENT_PRESS_LOST, NULL);
#endif
}
