#pragma once                                                          // защита от повторного включения

#include <stdint.h>                                                   // uint32_t, int32_t, uint16_t, uint8_t
#include <lvgl.h>                                                     // lv_obj_t, lv_img_dsc_t

#ifndef OWM_MAX_FORECAST                                               // если ещё не задан
#define OWM_MAX_FORECAST 40                                            // у тебя так и есть
#endif                                                                 // конец

#ifndef OWM_MAX_FORECAST_DAYS
#define OWM_MAX_FORECAST_DAYS 5                                        // 5 дней для дневных sunrise/sunset
#endif

struct WeatherData {                                                  // ТАКОЕ ЖЕ определение, как у тебя в .cpp
  uint32_t dt;                                                        // UTC dt
  int32_t  timezone;                                                  // tz sec
  uint32_t sunrise;                                                   // sunrise UTC
  uint32_t sunset;                                                    // sunset UTC
  char     city[40];                                                  // city
  char     country[8];                                                // country
  float    temp;                                                      // temp
  float    feels_like;                                                // feels_like
  float    temp_min;                                                  // temp_min
  float    temp_max;                                                  // temp_max
  uint16_t pressure;                                                  // pressure hPa
  uint8_t  humidity;                                                  // humidity %
  uint16_t visibility;                                                // visibility m
  uint8_t  clouds;                                                    // clouds %
  float    rain1h;                                                    // rain 1h
  float    snow1h;                                                    // snow 1h
  float    wind_speed;                                                // wind speed
  float    wind_gust;                                                 // wind gust
  uint16_t wind_deg;                                                  // wind deg
  int      weather_id;                                                // weather id
  char     weather_main[24];                                          // main
  char     description[48];                                           // description
  char     icon[8];                                                   // icon code
};

#define OWM_UI_SHARED_WEATHERDATA_DEFINED 1

#ifdef __cplusplus
extern "C" {
#endif

extern WeatherData gWeather;                                          // уже определён в твоём .cpp

extern int      gFcCount;                                             // уже определён в твоём .cpp
extern uint32_t gFc_dt      [OWM_MAX_FORECAST];                       // already
extern float    gFc_tempMin [OWM_MAX_FORECAST];                       // already
extern float    gFc_tempMax [OWM_MAX_FORECAST];                       // already
extern uint16_t gFc_pressure[OWM_MAX_FORECAST];                       // already
extern char     gFc_icon    [OWM_MAX_FORECAST][8];                    // already

extern uint32_t gFc_day_key    [OWM_MAX_FORECAST_DAYS];               // YYYYMMDD для daily прогноза
extern uint32_t gFc_day_sunrise[OWM_MAX_FORECAST_DAYS];               // sunrise UTC для daily
extern uint32_t gFc_day_sunset [OWM_MAX_FORECAST_DAYS];               // sunset UTC для daily
extern uint8_t  gFc_day_count;                                        // сколько daily-слотов заполнено

// Функции, которые ты уже реализовал в .cpp (после снятия static)      // комментарий
const lv_img_dsc_t* icon_ptr_from_code(const char* code, bool large);  // объявление
void image_set_and_fit_square(lv_obj_t *img, const lv_img_dsc_t *src, uint16_t target_px); // объявление
void fmt_DD_HHMM(char* out, size_t outSize, uint32_t utc, int32_t tzSec); // объявление
void get_slot_objs(uint8_t slot, lv_obj_t** out_time, lv_obj_t** out_temp, lv_obj_t** out_press, lv_obj_t** out_img); // объявление

#ifdef __cplusplus
} // extern "C"
#endif
