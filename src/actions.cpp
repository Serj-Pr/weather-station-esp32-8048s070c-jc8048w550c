#include "actions.h" // наш заголовок с декларациями
#include "vars.h"    // доступ к переменным
#include "lvgl.h"    // для LVGL API
#include <Arduino.h> // для Serial, delay и т.д.
#include <WiFi.h>    // для Wi-Fi API (если используется ESP32)
#include "eeprom_cfg.h"
#include <ui/ui.h>
#include <ui/screens.h>
#include "ui/images.h"
#include "charts_owm_5days.h" 
#include "forecast_screen_5days.h"   

// ============================================================
// ===== РЕАЛИЗАЦИЯ ЭКШЕНОВ (обработчиков событий LVGL) =======
// ============================================================

static const char *provider_from_dropdown_index(uint16_t sel)
{
    switch (sel)
    {
    case 1:
        return "3.0";
    case 2:
        return "open_meteo";
    default:
        return "2.5";
    }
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

// --- 1. Сканирование Wi-Fi сетей ---
/* void action_scan_wifi(lv_event_t * e) {
    Serial.println("[ACTION] Scan Wi-Fi started");   // вывод в консоль для отладки


    int n = WiFi.scanNetworks();
    Serial.printf("Found %d networks\n", n);
} */

/* // --- 2. Выход из окна настроек ---
void action_exit_setting(lv_event_t * e) {
    Serial.println("[ACTION] Exit settings window");
    // Здесь можно вызвать смену экрана или скрытие окна:
    // lv_scr_load(objects.main);
} */

// --- 3. Сохранение настроек ---
void action_save_settings(lv_event_t *e)
{
    Serial.println("[ACTION] Save settings");

    // Определяем, какую строку SSID/пароля редактируем
    uint16_t slot = 0;
    if (objects.s_sample_ssid && lv_obj_is_valid(objects.s_sample_ssid)) {
        slot = lv_dropdown_get_selected(objects.s_sample_ssid);
    }

    const char *ssid_text = "";
    const char *password_text = "";
    if (objects.wifi_ssid && lv_obj_is_valid(objects.wifi_ssid)) {
        ssid_text = lv_textarea_get_text(objects.wifi_ssid);
    }
    if (objects.wifi_password && lv_obj_is_valid(objects.wifi_password)) {
        password_text = lv_textarea_get_text(objects.wifi_password);
    }

    if (slot == 1) {
        set_var_ssid2(ssid_text);
        set_var_password2(password_text);
    } else {
        set_var_ssid(ssid_text);
        set_var_password(password_text);
    }

    eeprom_save_current();

    Serial.printf("[ACTION] Save settings slot=%u ssid=%s password=%s\n",
                  (unsigned)slot,
                  ssid_text ? ssid_text : "(null)",
                  password_text ? password_text : "(null)");
}

// --- 4. Смена редактируемого Wi-Fi слота ---
void action_sample_ssid(lv_event_t *e)
{
    if (!e)
        return;
    if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED)
        return;

    uint16_t slot = 0;
    if (objects.s_sample_ssid && lv_obj_is_valid(objects.s_sample_ssid)) {
        slot = lv_dropdown_get_selected(objects.s_sample_ssid);
    }

    const char *ssid_text = (slot == 1) ? get_var_ssid_second() : get_var_ssid_first();
    const char *password_text = (slot == 1) ? get_var_password_second() : get_var_password_first();

    if (objects.wifi_ssid && lv_obj_is_valid(objects.wifi_ssid)) {
        lv_textarea_set_text(objects.wifi_ssid, ssid_text ? ssid_text : "");
    }
    if (objects.wifi_password && lv_obj_is_valid(objects.wifi_password)) {
        lv_textarea_set_text(objects.wifi_password, password_text ? password_text : "");
    }

    Serial.printf("[ACTION] sample_ssid selected slot=%u ssid=%s password=%s\n",
                  (unsigned)slot,
                  ssid_text ? ssid_text : "(none)",
                  password_text ? password_text : "(none)");
}

// --- 5. Сброс к значениям по умолчанию ---
void action_reset_defaults(lv_event_t *e)
{
    Serial.println("[ACTION] Reset defaults");
    eeprom_invalidate_and_restart();
}

// --- 5. Выпадающий список выбора версии OWM API ---
extern "C" void action_dropdown_owm_version_event_cb(lv_event_t *e)
{
    if (!e)
        return;
    if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED)
        return;

    // В 9.3 нужно ЯВНО привести тип
    lv_obj_t *dropdown = (lv_obj_t *)lv_event_get_target(e);

    // Определяем выбранный пункт (0, 1 или 2)
    uint16_t sel = lv_dropdown_get_selected(dropdown);

    // Маппинг индекса на строку
    const char *ver = provider_from_dropdown_index(sel);

    // Обновляем переменную EEZ
    set_var_owm_api_version(ver);

    // При необходимости — сразу сохраняем:
    // eeprom_save_current();

    Serial.printf("[OWM] dropdown changed -> %s (sel=%u)\n", ver, (unsigned)sel);
}



void action_run_setting(lv_event_t *e)
{
    const char *ver = get_var_owm_api_version();

    if (objects.screen_setting &&
        lv_obj_is_valid(objects.screen_setting) &&
        objects.dropdown_versian &&
        lv_obj_is_valid(objects.dropdown_versian))
    {
        lv_dropdown_set_selected(objects.dropdown_versian,
                                 dropdown_index_from_provider(ver));
    }
    else
    {
        Serial.println("[WARN] screen_setting not active, skip dropdown update");
    }
}





void action_print_big_chrt_temperature(lv_event_t *e) {
   (void)e;  // параметр события не используем
    lv_timer_t *timer = lv_timer_create(
        [](lv_timer_t *t) {
            chart_temperature();
        },
        300,       // задержка 300 мс
        nullptr    // пользовательские данные не нужны
    );
    lv_timer_set_repeat_count(timer, 1);
}


void action_print_big_chrt_pressure(lv_event_t *e) {
    (void)e;                                               // событие не используем

    lv_timer_t *timer = lv_timer_create(
        [](lv_timer_t *t) {
            (void)t;                                       // таймер не используем
            chart_pressure();                              // рисуем давление (мм рт. ст.)
        },
        300,                                               // задержка 300 мс
        nullptr
    );

    lv_timer_set_repeat_count(timer, 1);                   // один раз и удалить
}

void action_print_big_chrt_humidity(lv_event_t *e) {
    (void)e;  // параметр события не используем (нам не нужен объект события)

    lv_timer_t *timer = lv_timer_create( // создаём одноразовый таймер LVGL
        [](lv_timer_t *t) {              // лямбда-функция, которую вызовет таймер
            chart_humidity();            // рисуем большой график влажности на 5 дней
        },
        300,                             // задержка 300 мс, чтобы экран успел переключиться
        nullptr                          // дополнительных пользовательских данных нет
    );

    lv_timer_set_repeat_count(timer, 1); // таймер срабатывает один раз и сам удаляется
}

void action_print_big_chrt_rain(lv_event_t *e) {
    (void)e;                                               // параметр события не используем

    lv_timer_t *timer = lv_timer_create(
        [](lv_timer_t *t) {
            (void)t;                                       // таймер не используем
            chart_rain();                                  // рисуем большой график осадков
        },
        300,                                               // задержка 300 мс (как у остальных)
        nullptr
    );

    lv_timer_set_repeat_count(timer, 1);                   // одно срабатывание и удалить таймер
}


void action_screen_forecast(lv_event_t *e) {
//forecast5d40_fill_all();                                                    // заполнить 40 слотов
(void)e;                                               // параметр события не используем

    lv_timer_t *timer = lv_timer_create(
        [](lv_timer_t *t) {
            (void)t;                                       // таймер не используем
         action_open_forecast_screen_5days();
        },
        300,                                               // задержка 300 мс (как у остальных)
        nullptr
    );

    lv_timer_set_repeat_count(timer, 1);                   // одно срабатывание и удалить таймер

}
