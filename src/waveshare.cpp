
#include <ui/screens.h>
#include "ui/images.h"
#include "eeprom_cfg.h"
#include "vars.h"
#include "internal_sensors.h"
#include "start_time_wifi.h"
#include "open_meteo.h"
#include "ui/ui.h"
#include "ui/screens.h" 
#include <stdlib.h>
#include <string.h>
#include "charts_owm_3days.h"


// #define OWM_TLS_STRICT 1  // раскомментируй для строгой проверки TLS (нужно прошить CA)


static constexpr double HPA_TO_MMHG = 0.7500637554192; // коэффициент гПа → мм рт. ст.
/*******************************************************
 *  ESP32 + OpenWeatherMap (как у G6EJD)
 *  Порядок запросов:
 *    1) /data/2.5/weather   → gWeather (текущая погода)
 *    2) /data/2.5/forecast  → 3-часовые точки (сырые массивы, до 40)
 *    3) [опц.] /data/3.0/onecall (daily[0]) → gMoon (фаза/восход/заход Луны)
 *
 *  Что важно:
 *  - НЕТ никаких моих “агрегатов”: прогноз — это именно те точки, что пришли от OWM.
 *  - Все ключевые поля присутствуют: температура, давление, влажность, облачность,
 *    ветер (speed/deg/gust), видимость, вероятность осадков (pop), дождь/снег и т.д.
 *  - Для экономии RAM парсинг потоковый + строгие JSON-фильтры + фиксированные буферы.
 *  - Хост берём из get_var_server() (например, "api.openweathermap.org").
 *  - Язык/единицы: "ru" + "metric" — задаём в fromVars() по умолчанию.
 *******************************************************/
#include "ui/images.h"
#include "ui_daynight_theme.h"
#include <WiFi.h>                 // Wi-Fi для ESP32
#include <WiFiClientSecure.h>     // TLS-клиент для HTTPS
#include <HTTPClient.h>           // HTTP-обёртка
#include <ArduinoJson.h>          // ArduinoJson v7.4.2 (важно для фильтров)
#include <time.h>                 // формат локального времени из UTC
#include <stdio.h>

// ===================== НАСТРОЙКИ МОДУЛЯ ===============================

// Включить запрос Луны (One Call 3.0: daily[0]).
// Если луна не нужна — поставь 0, и третий запрос выполняться не будет.
#define OWM_FETCH_MOON 0

// Максимум точек прогноза, которые храним (OWM даёт до 40 точек по 3 часа ≈5 суток)
static const int MAX_FORECAST = 40;



/////////////////////////////////////



//////////////////////////////////
//extern const char units = "metric"
//extern const char lang  = "ru"
const char units[] = "metric" ;
const char lang[]  = "ru";

////////////////////////////////


#ifndef TARGET_FORECAST_ICON_PX
#define TARGET_FORECAST_ICON_PX 32   // целевой размер мини-иконки
#endif

//static inline void image_set_and_fit_square(lv_obj_t *img,
//                                            const lv_img_dsc_t *src,
//                                            uint16_t target_px)
//{                                                                    //////////////////////////////////////////////////////////////////////////////////////////////

void image_set_and_fit_square(lv_obj_t *img,
                                            const lv_img_dsc_t *src,
                                            uint16_t target_px)
{




  if (!img || !src) return;

  // 1) Источник
  lv_image_set_src(img, src);

  // 2) Рамка по содержимому (важно: не задаём 32x32, иначе можно «обрезать»)
  lv_obj_set_size(img, LV_SIZE_CONTENT, LV_SIZE_CONTENT);

  // 3) Считаем scale: 256 = 100 %
  uint16_t w = src->header.w;
  uint16_t h = src->header.h;
  if (w == 0 || h == 0) { lv_image_set_scale(img, 256); return; }

  uint32_t sW = ((uint32_t)target_px * 256u) / (uint32_t)w;
  uint32_t sH = ((uint32_t)target_px * 256u) / (uint32_t)h;
  uint32_t s  = (sW < sH ? sW : sH);
  if (s == 0) s = 1;

  lv_image_set_scale(img, (int32_t)s);

  // 4) Обновить отрисовку
  lv_obj_invalidate(img);
}







/////////////////////////////////

// ===================== СТРУКТУРЫ ДАННЫХ ===============================

#ifndef OWM_UI_SHARED_WEATHERDATA_DEFINED
// Текущая погода из /data/2.5/weather
struct WeatherData {
  // Время/место
  uint32_t dt;            // Временная метка (UTC, сек)
  int32_t  timezone;      // Сдвиг по поясу (сек), напр. +18000 для GMT+5
  uint32_t sunrise;       // Восход (UTC)
  uint32_t sunset;        // Закат  (UTC)
  char     city[40];      // Имя города (если OWM вернул)
  char     country[8];    // Код страны (если вернули)

  // Атмосфера/температуры
  float    temp;          // Текущая температура (°C при units=metric)
  float    feels_like;    // Ощущается (°C)
  float    temp_min;      // Мин. за окно провайдера
  float    temp_max;      // Макс. за окно провайдера
  uint16_t pressure;      // Давление (гПа)
  uint8_t  humidity;      // Влажность (%)
  uint16_t visibility;    // Видимость (м)
  uint8_t  clouds;        // Облачность (%)

  // Осадки “за 1 час”
  float    rain1h;        // мм
  float    snow1h;        // мм

  // Ветер
  float    wind_speed;    // м/с (metric)
  float    wind_gust;     // м/с (порывы; может отсутствовать)
  uint16_t wind_deg;      // направление (градусы 0..360)

  // Состояние (погодный код и подписи)
  int      weather_id;         // OWM code (например, 800 — Clear)
  char     weather_main[24];   // Короткое имя (“Clear”, “Rain”, …)
  char     description[48];    // Локализованное описание
  char     icon[8];            // Код иконки (“01d”, …)
};
#endif

// Лунные данные (берутся из One Call 3.0, daily[0])
struct MoonData {
  uint32_t moonrise;      // Восход Луны (UTC)
  uint32_t moonset;       // Заход Луны (UTC)
  float    moon_phase;    // Фаза (0..1; 0/1 — новолуние, 0.5 — полнолуние)
  int32_t  timezone;      // timezone_offset из One Call (сек)
};


// ===================== ГЛОБАЛЫ ДЛЯ ЧТЕНИЯ СНАРУЖИ ====================

// “Текущая погода”, которую заполняем из /weather
WeatherData gWeather;

// “Сырые” 3-часовые точки из /forecast (ровно как у G6EJD):
int      gFcCount = 0;                            // фактическое кол-во считанных точек (0..40)
uint32_t gFc_dt      [MAX_FORECAST];              // UTC-метка точки
float    gFc_temp    [MAX_FORECAST];              // Температура, °C
float    gFc_tempMin [MAX_FORECAST];              // Минимум в этой точке (из JSON)
float    gFc_tempMax [MAX_FORECAST];              // Максимум в этой точке (из JSON)
uint16_t gFc_pressure[MAX_FORECAST];              // Давление, гПа
uint8_t  gFc_humidity[MAX_FORECAST];              // Влажность, %
uint8_t  gFc_clouds  [MAX_FORECAST];              // Облачность, %
float    gFc_rainMM  [MAX_FORECAST];              // Дождь за 3 часа, мм
float    gFc_snowMM  [MAX_FORECAST];              // Снег за 3 часа, мм

// Доп. поля, полезные для графиков/индикаторов:
float    gFc_windSpd [MAX_FORECAST];              // Скорость ветра, м/с
float    gFc_windGst [MAX_FORECAST];              // Порыв, м/с
uint16_t gFc_windDeg [MAX_FORECAST];              // Направление, °
float    gFc_pop     [MAX_FORECAST];              // Вероятность осадков, 0..1
uint16_t gFc_visib   [MAX_FORECAST];              // Видимость, м

int      gFc_wid     [MAX_FORECAST];              // weather id
char     gFc_main    [MAX_FORECAST][24];          // краткое (“Rain”)
char     gFc_desc    [MAX_FORECAST][48];          // описание (“небольшой дождь”)
char     gFc_icon    [MAX_FORECAST][8];           // иконка (“10d”)

uint32_t gFc_day_key    [OWM_MAX_FORECAST_DAYS];   // YYYYMMDD для daily прогноза
uint32_t gFc_day_sunrise[OWM_MAX_FORECAST_DAYS];   // sunrise UTC для daily
uint32_t gFc_day_sunset [OWM_MAX_FORECAST_DAYS];   // sunset UTC для daily
uint8_t  gFc_day_count = 0;                       // число заполненных daily-слотов

#if OWM_FETCH_MOON
MoonData gMoon;                                   // Луна (если включено)
#endif


// ===================== ВСПОМОГАТЕЛЬНЫЕ ШТУКИ ========================

// Безопасное копирование C-строки в фиксированный буфер (с терминацией)
static inline void safeCopy(char* dst, const char* src, size_t n) {
  if (!dst || n == 0) return;
  if (!src) { dst[0] = 0; return; }
  strncpy(dst, src, n - 1);
  dst[n - 1] = 0;
}

// Создание TLS-клиента. setInsecure() — простой путь для DIY,
// если хочешь строгую проверку — прошивай корневой CA и используй setCACert().
static WiFiClientSecure makeTlsClient() {                                                           // фабрика TLS-клиента (опция строгой проверки)
  WiFiClientSecure c;                                                                               // создаём объект защищённого клиента
  c.setTimeout(12000);                                                                              // таймаут сетевых операций
#if OWM_TLS_STRICT                                                                                   // если включили строгий режим проверки TLS
  extern const char OWM_ROOT_CA_PEM[];                                                              // корневой сертификат (PEM), объявление
  c.setCACert(OWM_ROOT_CA_PEM);                                                                     // включаем проверку цепочки сертификатов
#else                                                                                                // иначе оставляем быстрый небезопасный режим
  c.setInsecure();                                                                                  // БЫСТРО: без проверки сертификатов (как было)
#endif
  return c;                                                                                         // возвращаем готовый экземпляр
}

// Красивое локальное время из UTC с учётом сдвига (tzSec)
// Формат: "YYYY-MM-DD HH:MM"
static void fmtLocalFromUTC(char* out, size_t outSize, uint32_t utc, int32_t tzSec) {
  if (!out || outSize == 0) return;
  time_t t = (time_t)utc + (time_t)tzSec;
  struct tm tmv;
  gmtime_r(&t, &tmv); // работаем в “UTC+tz”, т.к. уже прибавили tz
  snprintf(out, outSize, "%04d-%02d-%02d %02d:%02d",
           tmv.tm_year + 1900, tmv.tm_mon + 1, tmv.tm_mday, tmv.tm_hour, tmv.tm_min);
}


// ===================== ЗАПРОС ТЕКУЩЕЙ /weather ======================
// Поля соответствуют тому, что реально отдаёт OWM в /data/2.5/weather
static bool fetchCurrent_25(const char* apiKey, double lat, double lon,
                            const char* units, const char* lang) {
  // Собираем URL руками (хост берём из переменной, чтобы было единообразно)
  String url; url.reserve(200);
  url  = "https://"; url += get_var_server(); url += "/data/2.5/weather?lat=";
  url += String(lat, 6);
  url += "&lon=";   url += String(lon, 6);
  url += "&units="; url += units;
  url += "&lang=";  url += lang;
  url += "&appid="; url += apiKey;

  // Открываем HTTPS и тянем ответ
  WiFiClientSecure client = makeTlsClient();
  HTTPClient http;
  if (!http.begin(client, url)) return false;
  int code = http.GET();                                                                             // выполняем GET-запрос
if (code != HTTP_CODE_OK) {                                                                        // если ответ не 200 OK
  Serial.printf("HTTP %d for %s", code, url.c_str());                                          // логируем код и URL для отладки
// логируем код и URL для отладки
  http.end();                                                                                      // закрываем клиент
  return false;                                                                                    // выходим с неуспехом
}

  // Жёсткий фильтр: берём только нужные поля → меньше RAM/CPU у JSON-парсера
  JsonDocument filter;
  // Время/место
  filter["dt"] = true;
  filter["timezone"] = true;
  filter["name"] = true;
  filter["sys"]["country"] = true;
  filter["sys"]["sunrise"] = true;
  filter["sys"]["sunset"]  = true;
  // Атмосфера
  filter["main"]["temp"]       = true;
  filter["main"]["feels_like"] = true;
  filter["main"]["temp_min"]   = true;
  filter["main"]["temp_max"]   = true;
  filter["main"]["pressure"]   = true;
  filter["main"]["humidity"]   = true;
  filter["visibility"]         = true;
  filter["clouds"]["all"]      = true;
  // Осадки
  filter["rain"]["1h"] = true;
  filter["snow"]["1h"] = true;
  // Ветер
  filter["wind"]["speed"] = true;
  filter["wind"]["deg"]   = true;
  filter["wind"]["gust"]  = true;
  // Состояние
  filter["weather"][0]["id"]          = true;
  filter["weather"][0]["main"]        = true;
  filter["weather"][0]["description"] = true;
  filter["weather"][0]["icon"]        = true;

  // Парсим поток с фильтром
  JsonDocument doc;
  DeserializationError err = deserializeJson(
      doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();
  if (err) {                                                                                         // ошибка парсинга JSON
    Serial.printf("JSON error: %s", err.c_str());                                                // печатаем текст ошибки
// печатаем текст ошибки
    return false;                                                                                  // выходим с неуспехом
}

  // Перекладка в gWeather (везде с безопасными значениями)
  gWeather.dt       = doc["dt"] | 0;
  gWeather.timezone = doc["timezone"] | 0;
  gWeather.sunrise  = doc["sys"]["sunrise"] | 0;
  gWeather.sunset   = doc["sys"]["sunset"]  | 0;

  safeCopy(gWeather.city,    doc["name"]           | "", sizeof(gWeather.city));
  safeCopy(gWeather.country, doc["sys"]["country"] | "", sizeof(gWeather.country));

  gWeather.temp       = doc["main"]["temp"]       | NAN;
  gWeather.feels_like = doc["main"]["feels_like"] | NAN;
  gWeather.temp_min   = doc["main"]["temp_min"]   | NAN;
  gWeather.temp_max   = doc["main"]["temp_max"]   | NAN;
  gWeather.pressure   = (uint16_t)(doc["main"]["pressure"] | 0);
  gWeather.humidity   = (uint8_t )(doc["main"]["humidity"] | 0);

  gWeather.visibility = (uint16_t)(doc["visibility"]    | 0);
  gWeather.clouds     = (uint8_t )(doc["clouds"]["all"] | 0);

  gWeather.rain1h     = (float   )(doc["rain"]["1h"] | 0.0f);
  gWeather.snow1h     = (float   )(doc["snow"]["1h"] | 0.0f);

  gWeather.wind_speed = (float   )(doc["wind"]["speed"] | NAN);
  gWeather.wind_gust  = (float   )(doc["wind"]["gust"]  | NAN);
  gWeather.wind_deg   = (uint16_t)(doc["wind"]["deg"]   | 0);

  gWeather.weather_id = doc["weather"][0]["id"] | 0;
  safeCopy(gWeather.weather_main, doc["weather"][0]["main"]        | "", sizeof(gWeather.weather_main));
  safeCopy(gWeather.description,  doc["weather"][0]["description"] | "", sizeof(gWeather.description));
  safeCopy(gWeather.icon,         doc["weather"][0]["icon"]        | "", sizeof(gWeather.icon));

  return true;
}

///////////////////////////////////////
// ===================== ЗАПРОС CURRENT (One Call 3.0) ==================
// Берём только current.* из /data/3.0/onecall → перекладываем в gWeather.
// city/country One Call не отдаёт — оставим как есть (пустыми), как у тебя и задумано.
static bool fetchCurrent_30(const char* apiKey, double lat, double lon,
                            const char* units, const char* lang)
{
  String url; url.reserve(240);
  url  = "https://"; url += get_var_server(); url += "/data/3.0/onecall?lat=";
  url += String(lat, 6);
  url += "&lon=";   url += String(lon, 6);
  url += "&units="; url += units;
  url += "&lang=";  url += lang;
  url += "&exclude=minutely,hourly,daily,alerts";   // берём только current
  url += "&appid="; url += apiKey;

  WiFiClientSecure client = makeTlsClient();
  HTTPClient http;
  if (!http.begin(client, url)) return false;
  int code = http.GET();                                                                             // выполняем GET-запрос
if (code != HTTP_CODE_OK) {                                                                        // если ответ не 200 OK
  Serial.printf("HTTP %d for %s", code, url.c_str());                                          // логируем код и URL для отладки
// логируем код и URL для отладки
  http.end();                                                                                      // закрываем клиент
  return false;                                                                                    // выходим с неуспехом
}

  JsonDocument filter;
  filter["timezone_offset"]                   = true;
  filter["current"]["dt"]                    = true;
  filter["current"]["sunrise"]               = true;
  filter["current"]["sunset"]                = true;
  filter["current"]["temp"]                  = true;
  filter["current"]["feels_like"]            = true;
  filter["current"]["pressure"]              = true;
  filter["current"]["humidity"]              = true;
  filter["current"]["visibility"]            = true;
  filter["current"]["clouds"]                = true;
  filter["current"]["rain"]["1h"]            = true;
  filter["current"]["snow"]["1h"]            = true;
  filter["current"]["wind_speed"]            = true;
  filter["current"]["wind_deg"]              = true;
  filter["current"]["wind_gust"]             = true;
  filter["current"]["weather"][0]["id"]      = true;
  filter["current"]["weather"][0]["main"]    = true;
  filter["current"]["weather"][0]["description"] = true;
  filter["current"]["weather"][0]["icon"]    = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(
      doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();
  if (err) {                                                                                         // ошибка парсинга JSON
    Serial.printf("JSON error: %s", err.c_str());                                                // печатаем текст ошибки
// печатаем текст ошибки
    return false;                                                                                  // выходим с неуспехом
}

  gWeather.timezone   = (int32_t)(doc["timezone_offset"] | 0);
  gWeather.dt         = (uint32_t)(doc["current"]["dt"] | 0);
  gWeather.sunrise    = (uint32_t)(doc["current"]["sunrise"] | 0);
  gWeather.sunset     = (uint32_t)(doc["current"]["sunset"]  | 0);

  gWeather.temp       = (float)(doc["current"]["temp"]       | NAN);
  gWeather.feels_like = (float)(doc["current"]["feels_like"] | NAN);
  gWeather.temp_min   = NAN;  // в current 3.0 нет min/max
  gWeather.temp_max   = NAN;
  gWeather.pressure   = (uint16_t)(doc["current"]["pressure"]   | 0);
  gWeather.humidity   = (uint8_t )(doc["current"]["humidity"]   | 0);
  gWeather.visibility = (uint16_t)(doc["current"]["visibility"] | 0);
  gWeather.clouds     = (uint8_t )(doc["current"]["clouds"]     | 0);

  gWeather.rain1h     = (float)(doc["current"]["rain"]["1h"] | 0.0f);
  gWeather.snow1h     = (float)(doc["current"]["snow"]["1h"] | 0.0f);

  gWeather.wind_speed = (float   )(doc["current"]["wind_speed"] | NAN);
  gWeather.wind_gust  = (float   )(doc["current"]["wind_gust"]  | NAN);
  gWeather.wind_deg   = (uint16_t)(doc["current"]["wind_deg"]   | 0);

  gWeather.weather_id = (int)(doc["current"]["weather"][0]["id"] | 0);
  safeCopy(gWeather.weather_main, doc["current"]["weather"][0]["main"]        | "", sizeof(gWeather.weather_main));
  safeCopy(gWeather.description,  doc["current"]["weather"][0]["description"] | "", sizeof(gWeather.description));
  safeCopy(gWeather.icon,         doc["current"]["weather"][0]["icon"]        | "", sizeof(gWeather.icon));

  // city/country из One Call нет — оставляем как было (пустые строки)
  gWeather.city[0] = 0;
  gWeather.country[0] = 0;

  return true;
}




//////////////////////////////////////




// ===================== ЗАПРОС 3-Ч ПРЕДИКТА /forecast =================
// Результат — неструктурированный набор параллельных массивов (как в G6EJD),
// по одному элементу на 3 часа. Никакого “сворачивания в сутки”.
static bool fetchForecast_25(const char* apiKey, double lat, double lon,
                             const char* units, const char* lang) {
  // Обнуляем счётчик: далее будем пушить по мере чтения JSON
  gFcCount = 0;

  // Собираем URL. cnt=40 — просим максимум точек (≈ 5 суток)
  String url; url.reserve(224);
  url  = "https://"; url += get_var_server(); url += "/data/2.5/forecast?lat=";
  url += String(lat, 6);
  url += "&lon=";   url += String(lon, 6);
  url += "&units="; url += units;
  url += "&lang=";  url += lang;
  url += "&cnt=40";
  url += "&appid="; url += apiKey;

  // Тянем ответ
  WiFiClientSecure client = makeTlsClient();
  HTTPClient http;
  if (!http.begin(client, url)) return false;
  int code = http.GET();                                                                             // выполняем GET-запрос
if (code != HTTP_CODE_OK) {                                                                        // если ответ не 200 OK
  Serial.printf("HTTP %d for %s", code, url.c_str());                                          // логируем код и URL для отладки
// логируем код и URL для отладки
  http.end();                                                                                      // закрываем клиент
  return false;                                                                                    // выходим с неуспехом
}

  // Готовим фильтр JSON, но только для тех полей, что реально используем.
  // ВАЖНО: используем add<JsonObject>() вместо deprecated createNestedObject().
  JsonDocument filter;
  filter["city"]["timezone"] = true; // может пригодиться для конвертации времени

  JsonObject list = filter["list"].add<JsonObject>();
  list["dt"] = true;

  // Блок main
  list["main"]["temp"]     = true;
  list["main"]["temp_min"] = true;
  list["main"]["temp_max"] = true;
  list["main"]["pressure"] = true;
  list["main"]["humidity"] = true;

  // Облачность
  list["clouds"]["all"]    = true;

  // Осадки за 3 часа
  list["rain"]["3h"]       = true;
  list["snow"]["3h"]       = true;

  // Ветер
  list["wind"]["speed"]    = true;
  list["wind"]["deg"]      = true;
  list["wind"]["gust"]     = true;

  // Прочее
  list["visibility"]       = true;
  list["pop"]              = true;  // вероятность осадков (0..1)

  // Состояние
  list["weather"][0]["id"]          = true;
  list["weather"][0]["main"]        = true;
  list["weather"][0]["description"] = true;
  list["weather"][0]["icon"]        = true;

  // Парсим поток
  JsonDocument doc;
  DeserializationError err = deserializeJson(
      doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();
  if (err) {                                                                                         // ошибка парсинга JSON
    Serial.printf("JSON error: %s", err.c_str());                                                // печатаем текст ошибки
// печатаем текст ошибки
    return false;                                                                                  // выходим с неуспехом
}

  // Пробегаем по массиву list[] и перекладываем поля в наши параллельные массивы
  for (JsonObject it : doc["list"].as<JsonArray>()) {
    if (gFcCount >= MAX_FORECAST) break; // безопасность на случай, если cnt > MAX_FORECAST

    // Время точки
    gFc_dt      [gFcCount] = (uint32_t)(it["dt"] | 0);

    // Температуры/атмосфера
    gFc_temp    [gFcCount] = (float   )(it["main"]["temp"]     | NAN);
    gFc_tempMin [gFcCount] = (float   )(it["main"]["temp_min"] | NAN);
    gFc_tempMax [gFcCount] = (float   )(it["main"]["temp_max"] | NAN);
    gFc_pressure[gFcCount] = (uint16_t)(it["main"]["pressure"] | 0);
    gFc_humidity[gFcCount] = (uint8_t )(it["main"]["humidity"] | 0);
    gFc_clouds  [gFcCount] = (uint8_t )(it["clouds"]["all"]    | 0);

    // Осадки за 3ч
    gFc_rainMM  [gFcCount] = (float   )(it["rain"]["3h"] | 0.0f);
    gFc_snowMM  [gFcCount] = (float   )(it["snow"]["3h"] | 0.0f);

    // Ветер/видимость/вероятность осадков
    gFc_windSpd [gFcCount] = (float   )(it["wind"]["speed"] | NAN);
    gFc_windGst [gFcCount] = (float   )(it["wind"]["gust"]  | NAN);
    gFc_windDeg [gFcCount] = (uint16_t)(it["wind"]["deg"]   | 0);
    gFc_visib   [gFcCount] = (uint16_t)(it["visibility"]    | 0);
    gFc_pop     [gFcCount] = (float   )(it["pop"]           | 0.0f);

    // Состояние
    gFc_wid     [gFcCount] =           (it["weather"][0]["id"] | 0);
    safeCopy(gFc_main[gFcCount], it["weather"][0]["main"]        | "", sizeof(gFc_main[0]));
    safeCopy(gFc_desc[gFcCount], it["weather"][0]["description"] | "", sizeof(gFc_desc[0]));
    safeCopy(gFc_icon[gFcCount], it["weather"][0]["icon"]        | "", sizeof(gFc_icon[0]));

    gFcCount++; // увеличиваем счётчик только после успешной записи всех полей
  }

  return true;
}




////////////////////////////////////////////////////




// ===================== ЗАПРОС HOURLY (One Call 3.0) ===================
// Заполняем тот же набор параллельных массивов gFc_*.
// В hourly нет temp_min/max → кладём temp и в min, и в max (чтобы формат не ломать).
static bool fetchForecast_HOURLY_30(const char* apiKey, double lat, double lon,
                                    const char* units, const char* lang)
{
  gFcCount = 0;

  String url; url.reserve(240);
  url  = "https://"; url += get_var_server(); url += "/data/3.0/onecall?lat=";
  url += String(lat, 6);
  url += "&lon=";   url += String(lon, 6);
  url += "&units="; url += units;
  url += "&lang=";  url += lang;
  url += "&exclude=current,minutely,daily,alerts"; // берём только hourly
  url += "&appid="; url += apiKey;

  WiFiClientSecure client = makeTlsClient();
  HTTPClient http;
  if (!http.begin(client, url)) return false;
  int code = http.GET();                                                                             // выполняем GET-запрос
if (code != HTTP_CODE_OK) {                                                                        // если ответ не 200 OK
  Serial.printf("HTTP %d for %s", code, url.c_str());                                          // логируем код и URL для отладки
// логируем код и URL для отладки
  http.end();                                                                                      // закрываем клиент
  return false;                                                                                    // выходим с неуспехом
}

  JsonDocument filter;
  // timezone_offset можно не брать — используем gWeather.timezone.
  JsonObject hour = filter["hourly"].add<JsonObject>();
  hour["dt"]                   = true;
  hour["temp"]                 = true;
  hour["pressure"]             = true;
  hour["humidity"]             = true;
  hour["clouds"]               = true;
  hour["visibility"]           = true;
  hour["wind_speed"]           = true;
  hour["wind_deg"]             = true;
  hour["wind_gust"]            = true;
  hour["pop"]                  = true;
  hour["rain"]["1h"]           = true;
  hour["snow"]["1h"]           = true;
  hour["weather"][0]["id"]     = true;
  hour["weather"][0]["main"]   = true;
  hour["weather"][0]["description"] = true;
  hour["weather"][0]["icon"]   = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(
      doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();
  if (err) {                                                                                         // ошибка парсинга JSON
    Serial.printf("JSON error: %s", err.c_str());                                                // печатаем текст ошибки
// печатаем текст ошибки
    return false;                                                                                  // выходим с неуспехом
}

  for (JsonObject it : doc["hourly"].as<JsonArray>()) {
    if (gFcCount >= MAX_FORECAST) break;

    float t = (float)(it["temp"] | NAN);

    gFc_dt      [gFcCount] = (uint32_t)(it["dt"] | 0);
    gFc_temp    [gFcCount] = t;
    gFc_tempMin [gFcCount] = t; // hourly не даёт min/max → ставим t
    gFc_tempMax [gFcCount] = t;

    gFc_pressure[gFcCount] = (uint16_t)(it["pressure"] | 0);
    gFc_humidity[gFcCount] = (uint8_t )(it["humidity"] | 0);
    gFc_clouds  [gFcCount] = (uint8_t )(it["clouds"]   | 0);

    gFc_rainMM  [gFcCount] = (float)(it["rain"]["1h"] | 0.0f);
    gFc_snowMM  [gFcCount] = (float)(it["snow"]["1h"] | 0.0f);

    gFc_windSpd [gFcCount] = (float   )(it["wind_speed"] | NAN);
    gFc_windGst [gFcCount] = (float   )(it["wind_gust"]  | NAN);
    gFc_windDeg [gFcCount] = (uint16_t)(it["wind_deg"]   | 0);
    gFc_visib   [gFcCount] = (uint16_t)(it["visibility"] | 0);
    gFc_pop     [gFcCount] = (float   )(it["pop"]        | 0.0f);

    gFc_wid     [gFcCount] = (int)(it["weather"][0]["id"] | 0);
    safeCopy(gFc_main[gFcCount], it["weather"][0]["main"]        | "", sizeof(gFc_main[0]));
    safeCopy(gFc_desc[gFcCount], it["weather"][0]["description"] | "", sizeof(gFc_desc[0]));
    safeCopy(gFc_icon[gFcCount], it["weather"][0]["icon"]        | "", sizeof(gFc_icon[0]));

    gFcCount++;
  }
  return true;
}

///////////////////////////////////////////////////

// ===================== ЗАПРОС ЛУНЫ (One Call 3.0) ===================
// Берём только timezone_offset и daily[0].moonrise/.moonset/.moon_phase
#if OWM_FETCH_MOON
static bool fetchMoon_OneCall_30(const char* apiKey, double lat, double lon) {
  // Собираем URL One Call с исключением ненужных разделов
  String url; url.reserve(240);
  url  = "https://"; url += get_var_server(); url += "/data/3.0/onecall?lat=";
  url += String(lat, 6);
  url += "&lon=";   url += String(lon, 6);
  url += "&exclude=current,minutely,hourly,alerts";
  url += "&appid="; url += apiKey;

  WiFiClientSecure client = makeTlsClient();
  HTTPClient http;
  if (!http.begin(client, url)) return false;
  int code = http.GET();                                                                             // выполняем GET-запрос
if (code != HTTP_CODE_OK) {                                                                        // если ответ не 200 OK
  Serial.printf("HTTP %d for %s", code, url.c_str());                                          // логируем код и URL для отладки
// логируем код и URL для отладки
  http.end();                                                                                      // закрываем клиент
  return false;                                                                                    // выходим с неуспехом
}

  // Минимальный фильтр — только то, что нам реально нужно
  JsonDocument filter;
  filter["timezone_offset"] = true;
  filter["daily"][0]["moonrise"]   = true;
  filter["daily"][0]["moonset"]    = true;
  filter["daily"][0]["moon_phase"] = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(
      doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();
  if (err) {                                                                                         // ошибка парсинга JSON
    Serial.printf("JSON error: %s", err.c_str());                                                // печатаем текст ошибки
// печатаем текст ошибки
    return false;                                                                                  // выходим с неуспехом
}

  // Перекладываем в gMoon
  gMoon.timezone   = (int32_t)(doc["timezone_offset"]        | 0);
  gMoon.moonrise   = (uint32_t)(doc["daily"][0]["moonrise"]  | 0);
  gMoon.moonset    = (uint32_t)(doc["daily"][0]["moonset"]   | 0);
  gMoon.moon_phase = (float   )(doc["daily"][0]["moon_phase"]| 0.0f);
  return true;
}
#endif

// ===================== ЕДИНАЯ “ОБНОВИТЬ” (как у G6EJD) ===============              // описание функции — как и было
// 1) current (/weather), 2) forecast (/forecast), 3) опц. луна (One Call)           // порядок запросов не меняем
bool updateWeatherAnd4DayForecast_OWM(const char* apiKey,                             // ключ API OWM
                                      double lat, double lon,                         // координаты
                                      const char* units,                              // единицы измерения ("metric")
                                      const char* lang)                               // язык ("ru")
{
  // --- Рантайм-выбор версии API по переменной из EEZ/vars ------------------------  // теперь не используем глобальную versian
  // Ничего не агрегируем: ВСЕГДА сырые точки → в gFc_* (как у G6EJD).               // логика данных не меняется
  // 2.5: current=/weather, forecast=/forecast (3h точки)                             // краткая памятка по API 2.5
  // 3.x: current=OneCall.current, forecast=OneCall.hourly (часовые точки)           // краткая памятка по API 3.x (One Call)

  bool ok = false;                                                                    // общий флаг успеха последовательных шагов

  memset(gFc_day_key,     0, sizeof(gFc_day_key));
  memset(gFc_day_sunrise, 0, sizeof(gFc_day_sunrise));
  memset(gFc_day_sunset,   0, sizeof(gFc_day_sunset));
  gFc_day_count = 0;

  const char *verStr = get_var_owm_api_version();                                     // читаем строковую версию из твоей переменной (например "2.5" или "3.0" или "3")
  double ver = 2.5;                                                                   // значение по умолчанию — 2.5, если строка пуста/нечислова
  if (verStr && *verStr) {                                                            // если строка существует и не пустая
    char *endp = nullptr;                                                             // указатель конца парсинга для strtod
    double parsed = strtod(verStr, &endp);                                            // пробуем распарсить число из строки ("2.5", "3.0" и т.п.)
    if (endp != verStr) {                                                             // если парсинг сдвинулся (то есть число действительно прочитано)
      ver = parsed;                                                                   // принимаем распарсенное значение как версию
    } else {                                                                          // иначе строка нечисловая (например "3")
      if (strcmp(verStr, "3") == 0) ver = 3.0;                                        // частый случай: "3" → трактуем как 3.0
      // при любых других некорректных значениях оставляем ver = 2.5                  // дефолт на 2.5, чтобы не ломать поведение
    }
  }

  if (verStr && (*verStr))
  {
    if (strcmp(verStr, "open_meteo") == 0 ||
        strcmp(verStr, "open-meteo") == 0 ||
        strcmp(verStr, "openmeteo") == 0)
    {
      // Open-Meteo работает без ключа API, поэтому уходим в отдельный модуль
      ok = updateOpenMeteoWeatherAndForecast(lat, lon);
      return ok;
    }
  }

  const bool useV3 = (ver >= 3.0);                                                    // булев переключатель: всё, что >=3.0, считаем One Call 3.x

  if (useV3) {                                                                        // если выбран режим API 3.x (One Call)
    ok = fetchCurrent_30(apiKey, lat, lon, units, lang);                              // тянем текущую погоду из One Call 3.x → заполняем gWeather
    if (!ok) return false;                                                            // при ошибке сразу выходим — дальше смысла нет

    ok = fetchForecast_HOURLY_30(apiKey, lat, lon, units, lang);                      // тянем почасовой прогноз (hourly) из One Call 3.x → заполняем gFc_*
    if (!ok) return false;                                                            // если hourly не пришёл — тоже выходим (чтобы не мешать старые/новые данные)

    #if OWM_FETCH_MOON                                                                // опционально подтягиваем луну (если флаг включён)
    (void)fetchMoon_OneCall_30(apiKey, lat, lon);                                     // мягкий вызов без требований к успешности (UI переживёт отсутствие луны)
    #endif                                                                            // конец опционального блока луны

    return true;                                                                      // обе ключевые части (current + hourly) успешно обновлены
  }

  // --- Классическая ветка API 2.5 ------------------------------------------------- // если выбрана/получилась версия < 3.0
  ok = fetchCurrent_25(apiKey, lat, lon, units, lang);                                // тянем текущую погоду через /data/2.5/weather
  if (!ok) return false;                                                              // при ошибке — выход

  ok = fetchForecast_25(apiKey, lat, lon, units, lang);                               // тянем 3-часовой прогноз через /data/2.5/forecast (до 40 точек)
  if (!ok) return false;                                                              // при ошибке — выход

  #if OWM_FETCH_MOON                                                                  // по желанию: даже при 2.5 можно подтянуть луну из One Call 3.x
  (void)fetchMoon_OneCall_30(apiKey, lat, lon);                                       // «мягко»: не считаем ошибкой, если не пришло
  #endif                                                                              // конец опции луны

  return true;                                                                        // обе части (current + forecast) обновлены
}


// Обёртка, берущая параметры из переменных проекта
// (units="metric", lang="ru" по умолчанию)
bool updateWeatherAnd4DayForecast_OWM_fromVars() {
  const char* apiKey = get_var_apikey();
  double lat = atof(get_var_lat());
  double lon = atof(get_var_lon());
  return updateWeatherAnd4DayForecast_OWM(apiKey, lat, lon, "metric", "ru");
}


// ===================== ДЕМО-ВЫВОД В SERIAL ==========================
// Полезно для проверки корректности парсинга и наполнения массивов.
static void printWeatherToSerial(const char* header, bool showProviderInfo) {
  // --- Конфигурация
  Serial.println();
  Serial.print(F("========== "));
  Serial.print(header);
  Serial.println(F(" =========="));
  if (showProviderInfo) {
    Serial.print(F("server:   ")); Serial.println(get_var_server());
    Serial.print(F("apikey:   ")); Serial.println(get_var_apikey());
  }
  Serial.print(F("city:     ")); Serial.println(get_var_city());
  Serial.print(F("country:  ")); Serial.println(get_var_country());
  Serial.print(F("lat/lon:  ")); Serial.print(get_var_lat()); Serial.print(F(", "));
                              Serial.println(get_var_lon());

  // --- Текущая погода
  Serial.println(F("\n========== CURRENT =========="));
  char buf[64]; // запас с головой под "YYYY-MM-DD HH:MM"
  fmtLocalFromUTC(buf, sizeof(buf), gWeather.dt, gWeather.timezone);
  Serial.print(F("dt: ")); Serial.print((unsigned long)gWeather.dt);
  Serial.print(F(" | local: ")); Serial.println(buf);
  Serial.print(F("tz: ")); Serial.println(gWeather.timezone);

  fmtLocalFromUTC(buf, sizeof(buf), gWeather.sunrise, gWeather.timezone);
  Serial.print(F("sunrise: ")); Serial.println(buf);
  fmtLocalFromUTC(buf, sizeof(buf), gWeather.sunset, gWeather.timezone);
  Serial.print(F("sunset:  ")); Serial.println(buf);

  Serial.print(F("city/country: ")); Serial.print(gWeather.city); Serial.print(F("/")); Serial.println(gWeather.country);

  Serial.print(F("temp: "));       Serial.println(gWeather.temp, 2);
  Serial.print(F("feels_like: ")); Serial.println(gWeather.feels_like, 2);
  Serial.print(F("tmin/tmax: "));  Serial.print(gWeather.temp_min, 2); Serial.print(F(" / "));
                                   Serial.println(gWeather.temp_max, 2);

  Serial.print(F("pressure: "));   Serial.print(gWeather.pressure);   Serial.println(F(" hPa"));
  Serial.print(F("humidity: "));   Serial.print(gWeather.humidity);   Serial.println(F(" %"));
  Serial.print(F("visibility: ")); Serial.print(gWeather.visibility); Serial.println(F(" m"));
  Serial.print(F("clouds: "));     Serial.print(gWeather.clouds);     Serial.println(F(" %"));

  Serial.print(F("rain1h/snow1h: ")); Serial.print(gWeather.rain1h, 2); Serial.print(F(" / "));
                                      Serial.println(gWeather.snow1h, 2);

  Serial.print(F("wind: ")); Serial.print(gWeather.wind_speed, 2); Serial.print(F(" m/s"));
  Serial.print(F("  gust: ")); Serial.print(gWeather.wind_gust, 2); Serial.print(F(" m/s"));
  Serial.print(F("  deg: "));  Serial.println(gWeather.wind_deg);

  Serial.print(F("wid: ")); Serial.print(gWeather.weather_id);
  Serial.print(F("  "));   Serial.print(gWeather.weather_main);
  Serial.print(F("  "));   Serial.print(gWeather.description);
  Serial.print(F("  (" )); Serial.print(gWeather.icon); Serial.println(F(")"));

  // --- Луна (если включено)
  #if OWM_FETCH_MOON
  Serial.println(F("\n========== MOON (OneCall daily[0]) =========="));
  fmtLocalFromUTC(buf, sizeof(buf), gMoon.moonrise, gMoon.timezone);
  Serial.print(F("moonrise: ")); Serial.println(buf);
  fmtLocalFromUTC(buf, sizeof(buf), gMoon.moonset,  gMoon.timezone);
  Serial.print(F("moonset:  ")); Serial.println(buf);
  Serial.print(F("moon_phase: ")); Serial.println(gMoon.moon_phase, 3);
  #endif

  // --- Прогнозные точки
  Serial.println(F("\n========== FORECAST 3h POINTS =========="));
  Serial.print(F("count: ")); Serial.println(gFcCount);
  for (int i = 0; i < gFcCount; ++i) {
    fmtLocalFromUTC(buf, sizeof(buf), gFc_dt[i], gWeather.timezone);
    Serial.print(F("[")); Serial.print(i); Serial.print(F("] "));
    Serial.print(buf);

    Serial.print(F(" | T="));   Serial.print(gFc_temp[i], 2);
    Serial.print(F(" (min/max ")); Serial.print(gFc_tempMin[i], 2); Serial.print(F("/"));
                                   Serial.print(gFc_tempMax[i], 2); Serial.print(F(")"));

    Serial.print(F("  P="));     Serial.print(gFc_pressure[i]); Serial.print(F(" hPa"));
    Serial.print(F("  H="));     Serial.print(gFc_humidity[i]); Serial.print(F(" %"));
    Serial.print(F("  Cl="));    Serial.print(gFc_clouds[i]);   Serial.print(F(" %"));

    Serial.print(F("  R="));     Serial.print(gFc_rainMM[i], 2); Serial.print(F(" mm"));
    Serial.print(F("  S="));     Serial.print(gFc_snowMM[i], 2); Serial.print(F(" mm"));

    Serial.print(F("  W="));     Serial.print(gFc_windSpd[i], 2); Serial.print(F(" m/s"));
    Serial.print(F("  G="));     Serial.print(gFc_windGst[i], 2); Serial.print(F(" m/s"));
    Serial.print(F("  deg="));   Serial.print(gFc_windDeg[i]);

    Serial.print(F("  vis="));   Serial.print(gFc_visib[i]);      Serial.print(F(" m"));
    Serial.print(F("  pop="));   Serial.print(gFc_pop[i], 2);

    Serial.print(F("  | id="));  Serial.print(gFc_wid[i]);
    Serial.print(F(" "));        Serial.print(gFc_main[i]);
    Serial.print(F(" / "));      Serial.print(gFc_desc[i]);
    Serial.print(F(" ("));       Serial.print(gFc_icon[i]); Serial.println(F(")"));
  }
  Serial.println(F("=========================================\n"));
}

void printAllOWMToSerial() {
  printWeatherToSerial("OWM CONFIG", true);
}

void printOpenMeteoToSerial() {
  printWeatherToSerial("OPEN-METEO CONFIG", false);
}

 

void ui_set_current_icon(const char* code);
void update_weather_labels() {
    char buf[32];
    // Берём свежий кэш внутренних датчиков.
    // Если датчик ещё не успел ответить, показываем "--", чтобы экран не врал.
    const internal_sensors_data_t& sensor = internal_sensors_get();

    // Верхняя температура — это внешняя погода из OpenWeatherMap/Open-Meteo.
    snprintf(buf, sizeof(buf), "%d °c", (int)lroundf(gWeather.temp));
    lv_label_set_text(objects.label_temperature, buf);

    // Нижняя температура — уже реальный AHT20 с платы.
    if (sensor.temperature_valid) {
        snprintf(buf, sizeof(buf), "%d °c", (int)lroundf(sensor.temperature_c));
    } else {
        snprintf(buf, sizeof(buf), "-- °c");
    }
    lv_label_set_text(objects.label_temperature_real, buf);

    // Верхняя влажность — внешняя погода.
    snprintf(buf, sizeof(buf), "%d %%", (int)gWeather.humidity);
    lv_label_set_text(objects.label_humidity, buf);

    // Нижняя влажность — реальный AHT20.
    if (sensor.humidity_valid) {
        snprintf(buf, sizeof(buf), "%.0f %%", (double)sensor.humidity_pct);
    } else {
        snprintf(buf, sizeof(buf), "-- %%");
    }
    lv_label_set_text(objects.label_humidity_real, buf);

    // Верхнее давление — внешняя погода, переведённая в mmHg для отображения.
    snprintf(buf, sizeof(buf), "%d mm", (int)(gWeather.pressure * HPA_TO_MMHG));

    lv_label_set_text(objects.label_pressure, buf);

    // Нижнее давление — реальный датчик давления с платы.
    if (sensor.pressure_valid) {
        snprintf(buf, sizeof(buf), "%d mm", (int)lroundf(sensor.pressure_hpa * HPA_TO_MMHG));
    } else {
        snprintf(buf, sizeof(buf), "-- mm");
    }
    lv_label_set_text(objects.label_pressure_real, buf);

    // Большая иконка текущей погоды
    ui_set_current_icon(gWeather.icon);

    // CO2 с MH-Z19B. Это не "качество воздуха" в общем смысле, а именно ppm CO2.
    if (sensor.co2_valid) {
        snprintf(buf, sizeof(buf), "%d ppm", sensor.co2_ppm);
        uint8_t level = 1;
        if      (sensor.co2_ppm >= 2000) level = 5;
        else if (sensor.co2_ppm >= 1200) level = 4;
        else if (sensor.co2_ppm >=  800) level = 3;
        else if (sensor.co2_ppm >=  600) level = 2;
        const lv_img_dsc_t* icons[] = { &img_co_1, &img_co_2, &img_co_3, &img_co_4, &img_co_5 };
        lv_image_set_src(objects.image_co, icons[level - 1]);
    } else {
        snprintf(buf, sizeof(buf), "-- ppm");
    }
    lv_label_set_text(objects.label_air_quality, buf);

   
   char buf_t[16];  // буфер для текста
    time_t sunrise = gWeather.sunrise;   // + gWeather.timezone; // добавить смещение таймзоны в секундах
    time_t sunset  = gWeather.sunset;    //  + gWeather.timezone;

    struct tm *tm_info;

    // --- Восход ---
    tm_info = localtime(&sunrise);                 // преобразовать в локальное время
    strftime(buf_t, sizeof(buf_t), "%H:%M", tm_info);  // формат HH:MM
    lv_label_set_text(objects.label_sunrise, buf_t); // отобразить

    // --- Закат ---
    tm_info = localtime(&sunset);
    strftime(buf_t, sizeof(buf_t), "%H:%M", tm_info);
    lv_label_set_text(objects.label_sunset, buf_t);
   
   
   
   
    // Восход
   // snprintf(buf, sizeof(buf), "%.1f", (double)gWeather.sunrise);
   // lv_label_set_text(objects.label_sunrise, buf);

    // Закат
   // snprintf(buf, sizeof(buf), "%.1f", (double)gWeather.sunset);
    //lv_label_set_text(objects.label_sunset, buf);

    // Прогноз (реальная)
    lv_label_set_text(objects.description_reall, gWeather.description);
  }


 

/******************** WEATHER ICONS + UI FILL (малые=l, большие=w) *****************
 * Малые  (32×32) : img_img_l_01d/n … img_img_l_50d/n
 * Большие (192×192): img_img_w_01d/n … img_img_w_50d/n
 * Обе линейки объявлены в ui/images.h
 **********************************************************************************/

/* --- 1) Подбор иконки по коду "01d".."50n" ------------------------------------- */
/* large=true  → вернуть большую (w)
 * large=false → вернуть малую (l)
 * При некорректном/неизвестном коде — fallback на 04d/04n
 */
const lv_img_dsc_t* icon_ptr_from_code(const char* code, bool large)
//static inline const lv_img_dsc_t* icon_ptr_from_code(const char* code, bool large)     ////////////////////////////////////////////////////////////////////////////////////////////////////////////
{
  // Быстрая валидация формата: две цифры + ('d'|'n') + '\0'
  if(!code || code[0]<'0'||code[0]>'9' || code[1]<'0'||code[1]>'9' || (code[2]!='d' && code[2]!='n') || code[3]!=0)
    return large ? &img_img_w_04d : &img_img_l_04d;  // fallback (день)

  const bool day = (code[2]=='d');                   // true=день, false=ночь

  // Мэппинг по двум цифрам к нужному ресурсу
  switch(code[0]) {                                   // десятки
    case '0':
      switch(code[1]) {                               // единицы
        case '1': return large ? (day? &img_img_w_01d : &img_img_w_01n)
                               : (day? &img_img_l_01d : &img_img_l_01n);
        case '2': return large ? (day? &img_img_w_02d : &img_img_w_02n)
                               : (day? &img_img_l_02d : &img_img_l_02n);
        case '3': return large ? (day? &img_img_w_03d : &img_img_w_03n)
                               : (day? &img_img_l_03d : &img_img_l_03n);
        case '4': return large ? (day? &img_img_w_04d : &img_img_w_04n)
                               : (day? &img_img_l_04d : &img_img_l_04n);
        case '9': return large ? (day? &img_img_w_09d : &img_img_w_09n)
                               : (day? &img_img_l_09d : &img_img_l_09n);
      }
      break;

    case '1':
      switch(code[1]) {
        case '0': return large ? (day? &img_img_w_10d : &img_img_w_10n)
                               : (day? &img_img_l_10d : &img_img_l_10n);
        case '1': return large ? (day? &img_img_w_11d : &img_img_w_11n)
                               : (day? &img_img_l_11d : &img_img_l_11n);
        case '3': return large ? (day? &img_img_w_13d : &img_img_w_13n)
                               : (day? &img_img_l_13d : &img_img_l_13n);
      }
      break;

    case '5':
      if(code[1]=='0')                               // 50 — туман
        return large ? (day? &img_img_w_50d : &img_img_w_50n)
                     : (day? &img_img_l_50d : &img_img_l_50n);
      break;
  }

  // Неизвестный код → облачно по времени суток
  return large ? (day? &img_img_w_04d : &img_img_w_04n)
               : (day? &img_img_l_04d : &img_img_l_04n);
}

/* --- 2) Время “DD HH:MM” -------------------------------------------------------- */
//static inline void fmt_DD_HHMM(char* out, size_t outSize, uint32_t utc, int32_t tzSec)     ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void fmt_DD_HHMM(char* out, size_t outSize, uint32_t utc, int32_t tzSec)
{
  if(!out || outSize==0) return;                       // защита от nullptr/нулевого буфера
  time_t t = (time_t)utc + (time_t)tzSec;              // UTC + смещение провайдера
  struct tm tmv;
  gmtime_r(&t, &tmv);                                  // преобразуем в календарное
  snprintf(out, outSize, "%02d %02d:%02d",             // формат ровно "DD HH:MM"
           tmv.tm_mday, tmv.tm_hour, tmv.tm_min);
}

/* --- 3) Получение объектов UI для слотов 0..7 ----------------------------------- */
//static inline void get_slot_objs(uint8_t slot,
//                                 lv_obj_t** out_time,
 //                                lv_obj_t** out_temp,
 //                                lv_obj_t** out_press,
 //                                lv_obj_t** out_img)
//{

void get_slot_objs(uint8_t slot,
                                 lv_obj_t** out_time,
                                 lv_obj_t** out_temp,
                                 lv_obj_t** out_press,
                                 lv_obj_t** out_img)
{






  *out_time = *out_temp = *out_press = *out_img = nullptr;  // дефолт

  switch (slot) {                                           // соответствие именам из EEZ
    case 0: *out_time=objects.container_time;       *out_temp=objects.container_tempersture;
            *out_press=objects.container_pressure;  *out_img =objects.i_t2;       break;
    case 1: *out_time=objects.container_time_1;     *out_temp=objects.container_tempersture_1;
            *out_press=objects.container_pressure_1;*out_img =objects.i_t2_1;     break;
    case 2: *out_time=objects.container_time_2;     *out_temp=objects.container_tempersture_2;
            *out_press=objects.container_pressure_2;*out_img =objects.i_t2_2;     break;
    case 3: *out_time=objects.container_time_3;     *out_temp=objects.container_tempersture_3;
            *out_press=objects.container_pressure_3;*out_img =objects.i_t2_3;     break;
    case 4: *out_time=objects.container_time_4;     *out_temp=objects.container_tempersture_4;
            *out_press=objects.container_pressure_4;*out_img =objects.i_t2_4;     break;
    case 5: *out_time=objects.container_time_5;     *out_temp=objects.container_tempersture_5;
            *out_press=objects.container_pressure_5;*out_img =objects.i_t2_5;     break;
    case 6: *out_time=objects.container_time_6;     *out_temp=objects.container_tempersture_6;
            *out_press=objects.container_pressure_6;*out_img =objects.i_t2_6;     break;
    case 7: *out_time=objects.container_time_7;     *out_temp=objects.container_tempersture_7;
            *out_press=objects.container_pressure_7;*out_img =objects.i_t2_7;     break;
  }
}

/* --- 4) Заполнение одного слота (малые иконки, без масштабирования) ------------- */
void ui_fill_forecast_slot(uint8_t slot, uint8_t fc_index)
{
  if (slot > 7 || fc_index >= gFcCount) return;             // защита индексов

  // Получаем виджеты конкретного слота
  lv_obj_t *lblTime=nullptr, *lblTemp=nullptr, *lblPress=nullptr, *img=nullptr;
  get_slot_objs(slot, &lblTime, &lblTemp, &lblPress, &img);
  if (!lblTime || !lblTemp || !lblPress || !img) return;    // если чего-то нет — выходим

  // Время "DD HH:MM"
  char buf[32];
  fmt_DD_HHMM(buf, sizeof(buf), gFc_dt[fc_index], gWeather.timezone);
  lv_label_set_text(lblTime, buf);

  // Температура "min/max" (целые)
  int tmin = (int)lroundf(gFc_tempMin[fc_index]);
  int tmax = (int)lroundf(gFc_tempMax[fc_index]);
  if (tmin > tmax) { int tmp=tmin; tmin=tmax; tmax=tmp; }   // на всякий случай
  snprintf(buf, sizeof(buf), "%d/%d", tmin, tmax);
  lv_label_set_text(lblTemp, buf);

  // Давление "XXXмм" (гПа → мм рт. ст.)
  int mm = (int)lround((double)gFc_pressure[fc_index] * 0.7500637554);
  snprintf(buf, sizeof(buf), "%dмм", mm);
  lv_label_set_text(lblPress, buf);

  // Маленькая иконка (l) — просто ставим источник, без scale
  const lv_img_dsc_t* iconPtr = icon_ptr_from_code(gFc_icon[fc_index], /*large=*/false);
  lv_image_set_src(img, iconPtr);
  lv_obj_set_size(img, LV_SIZE_CONTENT, LV_SIZE_CONTENT);    // размер по содержимому
}

/* --- 5) Заполнить первые 8 точек прогноза -------------------------------------- */
void ui_fill_forecast_first8()
{
  uint8_t n = (gFcCount >= 8) ? 8 : (uint8_t)gFcCount;      // гарантируем не больше 8
  for (uint8_t i=0; i<n; ++i) ui_fill_forecast_slot(i, i);  // слот i ← точка i
}

/* --- Установить большую иконку текущей погоды ------------------------------- */
/* Просто подставляет нужный ресурс в существующий объект image_icon,
 * созданный EEZ Studio. Без позиций, размеров, scale и прочего. */
void ui_set_current_icon(const char* code)
{
  if (!objects.image_icon) return;                         // защита: если объект не создан

  // Получаем указатель на большую иконку (w)
  const lv_img_dsc_t* big = icon_ptr_from_code(code, /*large=*/true);

  // Назначаем изображение в UI-объект
  lv_image_set_src(objects.image_icon, big);
}
// ===================== ПРОВЕРКА ИНТЕРНЕТА + ЗАПУСК ОБНОВЛЕНИЯ =====================
// ЛОГИКА:
// - Если Wi-Fi не подключён — сразу false (ничего не делаем).
// - Если Wi-Fi подключён — выполняем твой вызов updateWeatherAnd4DayForecast_OWM(...).
// - При успехе выводим всё в Serial через printAllOWMToSerial() и возвращаем true.
// - При ошибке возвращаем false.
bool tryUpdateWeatherIfOnline() {                                                        // 1) объявляем функцию без параметров
  if (WiFi.status() != WL_CONNECTED) {                                                  // 2) проверяем статус Wi-Fi
    return false;                                                                       // 3) если не подключено — выходим с ошибкой
  }
  const char* provider = get_var_owm_api_version();                                     // 4) читаем выбранный провайдер из EEZ-переменной
  double lat = atof(get_var_lat());                                                     // 5) широта из переменной проекта
  double lon = atof(get_var_lon());                                                     // 6) долгота из переменной проекта

  // Open-Meteo работает без ключа, поэтому идёт отдельной веткой
  if (provider && (
      strcmp(provider, "open_meteo") == 0 ||
      strcmp(provider, "open-meteo") == 0 ||
      strcmp(provider, "openmeteo") == 0))
  {
    if (updateOpenMeteoWeatherAndForecast(lat, lon))
    {
      printOpenMeteoToSerial(); // печатаем уже заполненные общие структуры
      start_time_sync_from_ntp();
      update_weather_labels();
      ui_fill_forecast_first8();
      ui_apply_daynight_theme(gWeather.icon, time(nullptr), gWeather.timezone, gWeather.sunrise, gWeather.sunset, true);
      charts_begin_and_fill_once();
      return true;              // успех
    }
    return false;               // Open-Meteo запрос не удался
  }

  // 7) обычная OWM-ветка: ключ API нужен только здесь
  if (updateWeatherAnd4DayForecast_OWM(get_var_apikey(), lat, lon, "metric", "ru")) {
    printAllOWMToSerial();        // печатаем все переменные и прогноз
    start_time_sync_from_ntp();
    update_weather_labels();
    ui_fill_forecast_first8();

    ui_apply_daynight_theme(gWeather.icon, time(nullptr), gWeather.timezone, gWeather.sunrise, gWeather.sunset, true);
    charts_begin_and_fill_once();

    return true;                  // успех
  }
  return false;                   // если обновление не удалось — сообщаем неуспех
}
