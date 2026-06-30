#include <Arduino.h>
#include <esp32_smartdisplay.h>
#include <ui/ui.h>
#include <ui/screens.h>
#include "ui/images.h"
#include "eeprom_cfg.h"
#include "vars.h"
#include "internal_sensors.h"
#include "start_time_wifi.h"
#include "shared_i2c_lock.h"
#include "owm_ui_shared.h"
#include "ui_daynight_theme.h"
#include <FS.h>
#include <lvgl.h>

#define DEBUG_MEM 0

// 0 = обычный режим
// 1 = принудительно имитировать день
// 2 = принудительно имитировать ночь
#define DAYNIGHT_TEST_MODE 0

extern void update_weather_labels();

static void apply_daynight_test_mode()
{
#if DAYNIGHT_TEST_MODE != 0
    // В тесте подменяем только данные, влияющие на day/night.
    // Это позволяет проверить обе темы без правок в ui/ и без зависимости от реального времени.
    const bool force_night = (DAYNIGHT_TEST_MODE == 2);
    const uint32_t fake_now_utc = force_night ? 23UL * 3600UL : 12UL * 3600UL;

    gWeather.timezone = 0;
    gWeather.sunrise = 6UL * 3600UL;
    gWeather.sunset = 18UL * 3600UL;
    gWeather.dt = fake_now_utc;
    strlcpy(gWeather.icon, force_night ? "01n" : "01d", sizeof(gWeather.icon));

    // Меняем именно фон рабочего стола, который EEZ положил в main screen.
    if (objects.bask_img && lv_obj_is_valid(objects.bask_img)) {
        lv_image_set_src(objects.bask_img, force_night ? &img_bask_n : &img_bask);
        lv_obj_invalidate(objects.bask_img);
    }

    // Применяем тему сразу и повторяем каждый цикл, чтобы реальные обновления не перебили тест.
    if (objects.main && lv_obj_is_valid(objects.main)) {
        ui_apply_daynight_theme(gWeather.icon,
                                fake_now_utc,
                                gWeather.timezone,
                                gWeather.sunrise,
                                gWeather.sunset,
                                true);
    }
#endif
}

static uint16_t dropdown_index_from_provider(const char *ver)
{
    if (!ver)
        return 0;
    if (strcmp(ver, "3.0") == 0)
        return 1;
    if (strcmp(ver, "open_meteo") == 0 || strcmp(ver, "open-meteo") == 0 || strcmp(ver, "openmeteo") == 0)
        return 2;
    return 0;
}

void setup()
{
    Serial.begin(115200);
    Serial.println("start");
    Serial.setDebugOutput(true);
    log_i("Board: %s", BOARD_NAME);
    log_i("CPU: %s rev%d, CPU Freq: %d Mhz, %d core(s)", ESP.getChipModel(), ESP.getChipRevision(), getCpuFrequencyMhz(), ESP.getChipCores());
    log_i("Free heap: %d bytes", ESP.getFreeHeap());
    log_i("Free PSRAM: %d bytes", ESP.getPsramSize());
    log_i("SDK version: %s", ESP.getSdkVersion());
#if DEBUG_MEM
    logMem();
#endif

    shared_i2c_lock_init();
    smartdisplay_init();

    __attribute__((unused)) auto disp = lv_disp_get_default();

    eeprom_init();
    eeprom_load_and_apply();

    Serial.printf("var: %s\n", get_var_owm_api_version());

    ui_init();
    internal_sensors_begin();
    apply_daynight_test_mode();

    Serial.printf("LV_USE_STDLIB_MALLOC=%d\n", (int)LV_USE_STDLIB_MALLOC);
    Serial.printf("LV_MEM_SIZE=%u\n", (unsigned)LV_MEM_SIZE);

    lv_mem_monitor_t mon;
    lv_mem_monitor(&mon);
    Serial.printf("LVGL mem total=%u free=%u frag=%u%%\n",
                  (unsigned)mon.total_size,
                  (unsigned)mon.free_size,
                  (unsigned)mon.frag_pct);

    // start_time_init() будет вызван в loop() — не блокируем экран
    if (objects.screen_setting && lv_obj_is_valid(objects.screen_setting) &&
        objects.dropdown_versian && lv_obj_is_valid(objects.dropdown_versian))
    {
        lv_dropdown_set_selected(objects.dropdown_versian,
                                 dropdown_index_from_provider(get_var_owm_api_version()));
    }

    Serial.println("start");
}

void loop()
{
    auto const now = millis();
    static auto lv_last_tick = millis();
    lv_tick_inc(now - lv_last_tick);
    lv_last_tick = now;

    static uint32_t startup_time = 0;
    static bool init_done = false;
    
    // Первая инициализация: WiFi и время через 100ms после старта (экран уже видно)
    if (!init_done) {
        if (startup_time == 0) {
            startup_time = millis();
        }
        if ((millis() - startup_time) > 100) {
            start_time_init();  // WiFi подключение + NTP время
            init_done = true;
        }
    }
    
    // Загрузка прогноза через 2 секунды после старта
    static bool weather_loaded = false;
    if (!weather_loaded && (millis() - startup_time) > 2000 && init_done) {
        tryUpdateWeatherIfOnline();
        weather_loaded = true;
    }

    lv_timer_handler();
    if (internal_sensors_take_ui_refresh()) {
        update_weather_labels();
    }
    ui_tick();
    apply_daynight_test_mode();
}
