#pragma once                               // защита от повторного включения

#include "lvgl.h"                          // нужен тип lv_event_t
#ifdef __cplusplus
extern "C" {                               // интерфейс совместим с EEZ Studio и LVGL callback'ами

// ===== Список всех действий (экшенов) =====



// --- 3. Сохранение настроек ---
extern void action_save_settings(lv_event_t * e);   // сохранить текущие параметры (Wi-Fi, город, API и т.д.)

// --- 4. Сброс к значениям по умолчанию ---
extern void action_reset_defaults(lv_event_t * e);  // вернуть все переменные в значения по умолчанию

// --- 5. Событие выбора версии OWM API ---
extern void action_dropdown_owm_version_event_cb(lv_event_t * e); // обработчик выбора версии API (2.5 или 3.0)

extern void action_run_setting(lv_event_t *e);
extern void action_sample_ssid(lv_event_t *e);


void action_screen_forecast(lv_event_t *e);
void action_print_big_chrt_temperature(lv_event_t *e);
void action_print_big_chrt_pressure(lv_event_t *e);
void action_print_big_chrt_humidity(lv_event_t *e);
void action_print_big_chrt_rain(lv_event_t *e);
void action_print_big_chrt_rain(lv_event_t *e);
} // extern "C"
#endif // __cplusplus
