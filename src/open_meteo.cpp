#include "open_meteo.h"

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <math.h>
#include <string.h>

#include "owm_ui_shared.h"

extern "C" {
const char* get_var_city(void);
const char* get_var_country(void);
}

extern WeatherData gWeather;
extern float    gFc_temp[];
extern uint8_t  gFc_humidity[];
extern uint8_t  gFc_clouds[];
extern float    gFc_rainMM[];
extern float    gFc_snowMM[];
extern float    gFc_windSpd[];
extern float    gFc_windGst[];
extern uint16_t gFc_windDeg[];
extern uint16_t gFc_visib[];
extern float    gFc_pop[];
extern int      gFc_wid[];
extern char     gFc_main[][24];
extern char     gFc_desc[][48];
extern uint32_t gFc_day_key[];
extern uint32_t gFc_day_sunrise[];
extern uint32_t gFc_day_sunset[];
extern uint8_t  gFc_day_count;

static constexpr int MAX_FORECAST_OM = 40;

static inline void safeCopy(char* dst, const char* src, size_t n)
{
  if (!dst || n == 0) return;
  if (!src) { dst[0] = 0; return; }
  strncpy(dst, src, n - 1);
  dst[n - 1] = 0;
}

static uint32_t local_yyyymmdd_key(uint32_t utc, int32_t tzSec)
{
  time_t t = (time_t)utc + (time_t)tzSec;
  struct tm tmv;
  gmtime_r(&t, &tmv);
  return (uint32_t)((tmv.tm_year + 1900) * 10000 + (tmv.tm_mon + 1) * 100 + tmv.tm_mday);
}

static double json_num_or(JsonVariantConst v, double fallback)
{
  return v.isNull() ? fallback : v.as<double>();
}

static double json_num_first(JsonVariantConst a, JsonVariantConst b, double fallback)
{
  if (!a.isNull())
    return a.as<double>();
  if (!b.isNull())
    return b.as<double>();
  return fallback;
}

static WiFiClientSecure makeTlsClient()
{
  WiFiClientSecure c;
  c.setTimeout(12000);
  c.setInsecure();
  return c;
}

static const char* om_main_from_wmo(int code)
{
  switch (code)
  {
  case 0: return "Clear";
  case 1:
  case 2: return "Partly cloudy";
  case 3: return "Overcast";
  case 45:
  case 48: return "Fog";
  case 51:
  case 53:
  case 55: return "Drizzle";
  case 56:
  case 57: return "Freezing drizzle";
  case 61:
  case 63:
  case 65: return "Rain";
  case 66:
  case 67: return "Freezing rain";
  case 71:
  case 73:
  case 75: return "Snow";
  case 77: return "Snow grains";
  case 80:
  case 81:
  case 82: return "Showers";
  case 85:
  case 86: return "Snow showers";
  case 95: return "Thunderstorm";
  case 96:
  case 99: return "Thunderstorm hail";
  default: return "Unknown";
  }
}

static const char* om_desc_from_wmo(int code)
{
  switch (code)
  {
  case 0: return "ясно";
  case 1:
  case 2: return "переменная облачность";
  case 3: return "пасмурно";
  case 45:
  case 48: return "туман";
  case 51:
  case 53:
  case 55: return "морось";
  case 56:
  case 57: return "ледяная морось";
  case 61:
  case 63:
  case 65: return "дождь";
  case 66:
  case 67: return "ледяной дождь";
  case 71:
  case 73:
  case 75: return "снег";
  case 77: return "снежные зерна";
  case 80:
  case 81:
  case 82: return "ливень";
  case 85:
  case 86: return "снегопад";
  case 95: return "гроза";
  case 96:
  case 99: return "гроза с градом";
  default: return "неизвестно";
  }
}

static const char* om_icon_from_wmo(int code, bool is_day)
{
  switch (code)
  {
  case 0: return is_day ? "01d" : "01n";
  case 1:
  case 2: return is_day ? "02d" : "02n";
  case 3: return is_day ? "04d" : "04n";
  case 45:
  case 48: return is_day ? "50d" : "50n";
  case 51:
  case 53:
  case 55:
  case 56:
  case 57: return is_day ? "09d" : "09n";
  case 61:
  case 63:
  case 65:
  case 66:
  case 67: return is_day ? "10d" : "10n";
  case 71:
  case 73:
  case 75:
  case 77:
  case 85:
  case 86: return is_day ? "13d" : "13n";
  case 80:
  case 81:
  case 82: return is_day ? "09d" : "09n";
  case 95:
  case 96:
  case 99: return is_day ? "11d" : "11n";
  default: return is_day ? "04d" : "04n";
  }
}

static void om_apply_weather_text(int code, bool is_day,
                                  char* mainOut, size_t mainSize,
                                  char* descOut, size_t descSize,
                                  char* iconOut, size_t iconSize)
{
  safeCopy(mainOut, om_main_from_wmo(code), mainSize);
  safeCopy(descOut, om_desc_from_wmo(code), descSize);
  safeCopy(iconOut, om_icon_from_wmo(code, is_day), iconSize);
}

static void parse_hourly_series(JsonDocument& doc)
{
  JsonArray timeArr  = doc["hourly"]["time"].as<JsonArray>();
  JsonArray tempArr  = doc["hourly"]["temperature_2m"].as<JsonArray>();
  JsonArray rhArr    = doc["hourly"]["relative_humidity_2m"].as<JsonArray>();
  JsonArray codeArr  = doc["hourly"]["weather_code"].as<JsonArray>();
  JsonArray cloudArr = doc["hourly"]["cloud_cover"].as<JsonArray>();
  JsonArray pressArr = doc["hourly"]["pressure_msl"].as<JsonArray>();
  JsonArray pressSArr= doc["hourly"]["surface_pressure"].as<JsonArray>();
  JsonArray windSpArr = doc["hourly"]["wind_speed_10m"].as<JsonArray>();
  JsonArray windDegArr= doc["hourly"]["wind_direction_10m"].as<JsonArray>();
  JsonArray windGArr  = doc["hourly"]["wind_gusts_10m"].as<JsonArray>();
  JsonArray visArr    = doc["hourly"]["visibility"].as<JsonArray>();
  JsonArray popArr    = doc["hourly"]["precipitation_probability"].as<JsonArray>();
  JsonArray precipArr = doc["hourly"]["precipitation"].as<JsonArray>();
  JsonArray rainArr   = doc["hourly"]["rain"].as<JsonArray>();
  JsonArray snowArr   = doc["hourly"]["snowfall"].as<JsonArray>();
  JsonArray dayArr    = doc["hourly"]["is_day"].as<JsonArray>();

  const size_t hourlyCount = timeArr.size();
  gFcCount = 0;

  for (size_t src = 0; src < hourlyCount && gFcCount < MAX_FORECAST_OM; src += 3)
  {
    uint8_t dst = (uint8_t)gFcCount;
    gFc_dt[dst]       = (uint32_t)json_num_or(timeArr[src], 0);

    float temp = (float)json_num_or(tempArr[src], NAN);
    gFc_temp[dst]     = temp;
    gFc_tempMin[dst]  = temp;
    gFc_tempMax[dst]  = temp;
    gFc_pressure[dst] = (uint16_t)json_num_first(pressArr[src], pressSArr[src], 0);
    gFc_humidity[dst] = (uint8_t)json_num_or(rhArr[src], 0);
    gFc_clouds[dst]   = (uint8_t)json_num_or(cloudArr[src], 0);
    gFc_rainMM[dst]   = (float)json_num_first(rainArr[src], precipArr[src], 0.0);
    gFc_snowMM[dst]   = (float)json_num_or(snowArr[src], 0.0);
    gFc_windSpd[dst]  = (float)json_num_or(windSpArr[src], NAN);
    gFc_windGst[dst]  = (float)json_num_or(windGArr[src], NAN);
    gFc_windDeg[dst]  = (uint16_t)json_num_or(windDegArr[src], 0);
    gFc_visib[dst]    = (uint16_t)json_num_or(visArr[src], 0);
    gFc_pop[dst]      = (float)json_num_or(popArr[src], 0.0) / 100.0f;

    int fcCode = (int)json_num_or(codeArr[src], 0);
    bool fcDay = ((int)json_num_or(dayArr[src], 1) != 0);
    gFc_wid[dst] = fcCode;
    om_apply_weather_text(fcCode, fcDay,
                          gFc_main[dst], sizeof(gFc_main[dst]),
                          gFc_desc[dst], sizeof(gFc_desc[dst]),
                          gFc_icon[dst], sizeof(gFc_icon[dst]));

    ++gFcCount;
  }
}

bool updateOpenMeteoWeatherAndForecast(double lat, double lon)
{
  memset(gFc_day_key, 0, sizeof(gFc_day_key));
  memset(gFc_day_sunrise, 0, sizeof(gFc_day_sunrise));
  memset(gFc_day_sunset, 0, sizeof(gFc_day_sunset));
  gFc_day_count = 0;

  String url;
  url.reserve(640);
  url  = "https://api.open-meteo.com/v1/forecast?latitude=";
  url += String(lat, 6);
  url += "&longitude=";
  url += String(lon, 6);
  url += "&temperature_unit=celsius";
  url += "&wind_speed_unit=ms";
  url += "&precipitation_unit=mm";
  url += "&timezone=auto";
  url += "&timeformat=unixtime";
  url += "&forecast_hours=120";
  url += "&current=temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,cloud_cover,pressure_msl,surface_pressure,wind_speed_10m,wind_direction_10m,wind_gusts_10m,visibility,precipitation,rain,snowfall,is_day";
  url += "&hourly=temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,cloud_cover,pressure_msl,surface_pressure,wind_speed_10m,wind_direction_10m,wind_gusts_10m,visibility,precipitation_probability,precipitation,rain,snowfall,is_day";
  url += "&daily=sunrise,sunset";

  WiFiClientSecure client = makeTlsClient();
  HTTPClient http;
  if (!http.begin(client, url))
    return false;

  int code = http.GET();
  if (code != HTTP_CODE_OK)
  {
    Serial.printf("HTTP %d for %s", code, url.c_str());
    http.end();
    return false;
  }

  String body = http.getString();
  http.end();

  JsonDocument filter;
  filter["utc_offset_seconds"] = true;
  filter["current"]["time"] = true;
  filter["current"]["temperature_2m"] = true;
  filter["current"]["relative_humidity_2m"] = true;
  filter["current"]["apparent_temperature"] = true;
  filter["current"]["weather_code"] = true;
  filter["current"]["cloud_cover"] = true;
  filter["current"]["pressure_msl"] = true;
  filter["current"]["surface_pressure"] = true;
  filter["current"]["wind_speed_10m"] = true;
  filter["current"]["wind_direction_10m"] = true;
  filter["current"]["wind_gusts_10m"] = true;
  filter["current"]["visibility"] = true;
  filter["current"]["precipitation"] = true;
  filter["current"]["rain"] = true;
  filter["current"]["snowfall"] = true;
  filter["current"]["is_day"] = true;
  filter["daily"]["time"][0] = true;
  filter["daily"]["sunrise"][0] = true;
  filter["daily"]["sunset"][0] = true;
  filter["hourly"]["time"][0] = true;
  filter["hourly"]["temperature_2m"][0] = true;
  filter["hourly"]["relative_humidity_2m"][0] = true;
  filter["hourly"]["apparent_temperature"][0] = true;
  filter["hourly"]["weather_code"][0] = true;
  filter["hourly"]["cloud_cover"][0] = true;
  filter["hourly"]["pressure_msl"][0] = true;
  filter["hourly"]["surface_pressure"][0] = true;
  filter["hourly"]["wind_speed_10m"][0] = true;
  filter["hourly"]["wind_direction_10m"][0] = true;
  filter["hourly"]["wind_gusts_10m"][0] = true;
  filter["hourly"]["visibility"][0] = true;
  filter["hourly"]["precipitation_probability"][0] = true;
  filter["hourly"]["precipitation"][0] = true;
  filter["hourly"]["rain"][0] = true;
  filter["hourly"]["snowfall"][0] = true;
  filter["hourly"]["is_day"][0] = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(
      doc, body, DeserializationOption::Filter(filter));
  if (err)
  {
    Serial.printf("JSON error: %s", err.c_str());
    return false;
  }

  if (doc["current"]["time"].isNull() || doc["hourly"]["time"].isNull())
  {
    Serial.println("Open-Meteo JSON missing current/hourly block");
    Serial.println(body.substring(0, 500));
    return false;
  }

  gWeather.timezone = (int32_t)json_num_or(doc["utc_offset_seconds"], 0);
  gWeather.dt       = (uint32_t)json_num_or(doc["current"]["time"], 0);
  gWeather.sunrise  = (uint32_t)json_num_or(doc["daily"]["sunrise"][0], 0);
  gWeather.sunset   = (uint32_t)json_num_or(doc["daily"]["sunset"][0], 0);

  memset(gFc_day_key, 0, sizeof(gFc_day_key));
  memset(gFc_day_sunrise, 0, sizeof(gFc_day_sunrise));
  memset(gFc_day_sunset, 0, sizeof(gFc_day_sunset));
  gFc_day_count = 0;

  JsonArray dailyTime = doc["daily"]["time"].as<JsonArray>();
  JsonArray dailySunrise = doc["daily"]["sunrise"].as<JsonArray>();
  JsonArray dailySunset = doc["daily"]["sunset"].as<JsonArray>();
  size_t dailyCount = dailyTime.size();
  if (dailySunrise.size() < dailyCount) dailyCount = dailySunrise.size();
  if (dailySunset.size() < dailyCount) dailyCount = dailySunset.size();
  if (dailyCount > OWM_MAX_FORECAST_DAYS) dailyCount = OWM_MAX_FORECAST_DAYS;
  const uint8_t dailyCountU8 = (uint8_t)dailyCount;
  for (uint8_t i = 0; i < dailyCountU8; ++i)
  {
    uint32_t dayUtc = (uint32_t)json_num_or(dailyTime[i], 0);
    gFc_day_key[i] = local_yyyymmdd_key(dayUtc, gWeather.timezone);
    gFc_day_sunrise[i] = (uint32_t)json_num_or(dailySunrise[i], 0);
    gFc_day_sunset[i] = (uint32_t)json_num_or(dailySunset[i], 0);
    gFc_day_count++;
  }

  safeCopy(gWeather.city, get_var_city(), sizeof(gWeather.city));
  safeCopy(gWeather.country, get_var_country(), sizeof(gWeather.country));

  gWeather.temp       = (float)json_num_or(doc["current"]["temperature_2m"], NAN);
  gWeather.feels_like = (float)json_num_or(doc["current"]["apparent_temperature"], gWeather.temp);
  gWeather.temp_min   = gWeather.temp;
  gWeather.temp_max   = gWeather.temp;
  gWeather.pressure   = (uint16_t)json_num_first(doc["current"]["pressure_msl"], doc["current"]["surface_pressure"], 0);
  gWeather.humidity   = (uint8_t )json_num_or(doc["current"]["relative_humidity_2m"], 0);
  gWeather.visibility = (uint16_t)json_num_or(doc["current"]["visibility"], 0);
  gWeather.clouds     = (uint8_t )json_num_or(doc["current"]["cloud_cover"], 0);
  gWeather.rain1h     = (float   )json_num_first(doc["current"]["rain"], doc["current"]["precipitation"], 0.0);
  gWeather.snow1h     = (float   )json_num_or(doc["current"]["snowfall"], 0.0);
  gWeather.wind_speed = (float   )json_num_or(doc["current"]["wind_speed_10m"], NAN);
  gWeather.wind_gust  = (float   )json_num_or(doc["current"]["wind_gusts_10m"], NAN);
  gWeather.wind_deg   = (uint16_t)json_num_or(doc["current"]["wind_direction_10m"], 0);

  int wmo = (int)json_num_or(doc["current"]["weather_code"], 0);
  bool isDay = ((int)json_num_or(doc["current"]["is_day"], 1) != 0);
  gWeather.weather_id = wmo;
  om_apply_weather_text(wmo, isDay,
                        gWeather.weather_main, sizeof(gWeather.weather_main),
                        gWeather.description, sizeof(gWeather.description),
                        gWeather.icon, sizeof(gWeather.icon));

  parse_hourly_series(doc);
  if (gFcCount <= 0)
  {
    Serial.println("Open-Meteo parsed 0 forecast points");
    return false;
  }
  return true;
}
