#pragma once                           // гарантирует однократное подключение заголовка

#include <stdint.h>                    // uint8_t, uint16_t, uint32_t
#include <time.h>                      // time_t

#ifdef __cplusplus                     // если компилируем C++-компилятором
extern "C" {                           // открываем C-интерфейс (нужен EEZ Studio / C-код)


// ============================================================
// ===== БАЗОВЫЕ ПЕРЕМЕННЫЕ (СТРОКИ) И ГЕТТЕРЫ/СЕТТЕРЫ =====
// ============================================================

// Wi-Fi
const char *get_var_ssid(void);
void set_var_ssid(const char *value);

const char *get_var_ssid_first(void);
const char *get_var_ssid_second(void);
const char *get_var_ssid2(void);
void set_var_ssid2(const char *value);

const char *get_var_password(void);
void set_var_password(const char *value);

const char *get_var_password_first(void);
const char *get_var_password_second(void);
const char *get_var_password2(void);
void set_var_password2(const char *value);

// Гео / API
const char *get_var_lat(void);
void set_var_lat(const char *value);

const char *get_var_lon(void);
void set_var_lon(const char *value);

const char *get_var_apikey(void);
void set_var_apikey(const char *value);

const char *get_var_server(void);
void set_var_server(const char *value);

// Время / Локация
const char *get_var_ntp_server(void);
void set_var_ntp_server(const char *value);

const char *get_var_city(void);
void set_var_city(const char *value);

const char *get_var_country(void);
void set_var_country(const char *value);

const char *get_var_timezone(void);
void set_var_timezone(const char *value);

// Версия API OWM
const char *get_var_owm_api_version(void);
void set_var_owm_api_version(const char *value);

// Временный принудительный ночной режим темы
const char *get_var_force_night_theme(void);
void set_var_force_night_theme(const char *value);

// Яркость экрана в ночном режиме в процентах (0..100)
const char *get_var_night_backlight(void);
void set_var_night_backlight(const char *value);


// ===================================================================
// =============== ГЛОБАЛЬНЫЕ МАССИВЫ ПРОГНОЗА OWM (EXTERN) ==========
// ===================================================================
//
// НИ ОДИН ТВОЙ КОММЕНТАРИЙ НЕ УДАЛЁН.
// Типы полностью совпадают с waveshare.cpp.
//

// количество точек прогноза (0..40)
extern int gFcCount;

// UNIX timestamp (точно uint32_t в waveshare.cpp)
extern uint32_t gFc_dt[];

// Температура
extern float gFc_temp[];
extern float gFc_tempMin[];
extern float gFc_tempMax[];

// Давление (hPa)
extern uint16_t gFc_pressure[];

// Влажность (%)
extern uint8_t gFc_humidity[];

// Облачность (%)
extern uint8_t gFc_clouds[];

// Осадки
extern float gFc_rainMM[];
extern float gFc_snowMM[];

// Ветер
extern float    gFc_windSpd[];
extern float    gFc_windGst[];
extern uint16_t gFc_windDeg[];

// Видимость
extern uint16_t gFc_visib[];

// POP
extern float gFc_pop[];

// Коды погоды
extern int   gFc_wid[];
extern char  gFc_main[][24];
extern char  gFc_desc[][48];
extern char  gFc_icon[][8];


// Лимит точек для малых графиков
static const uint8_t CHART_POINTS_MAX = 24;

// Коэффициент перевода давления hPa → мм рт. ст.
static constexpr double HPA_TO_MMHG_LOCAL = 0.7500637554;


} // extern "C"


bool tryUpdateWeatherIfOnline();
void charts_layout_and_fill_big_full();

#endif // __cplusplus
