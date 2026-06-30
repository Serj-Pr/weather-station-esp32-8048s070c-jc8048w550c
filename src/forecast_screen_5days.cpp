#include "forecast_screen_5days.h"                                            // наш заголовок
#include "owm_ui_shared.h"                                                    // общие хелперы (icon_ptr_from_code, image_set_and_fit_square, fmt_DD_HHMM, WeatherData)
#include "ui/ui.h"                                                            // EEZ objects.*
#include "ui/screens.h"                                                       // EEZ screens.*
#include "ui/images.h"                                                        // lv_img_dsc_t и иконки
#include <math.h>                                                             // lroundf, lround
#include <time.h>                                                             // time_t, gmtime_r
#include <stdio.h>                                                            // snprintf
#include <string.h>                                                           // memset

// --------------------------- ВНЕШНИЕ ДАННЫЕ OWM -----------------------------
extern int      gFcCount;                                                     // количество точек прогноза 0..40
extern uint32_t gFc_dt[];                                                     // UTC метки точек
extern float    gFc_tempMin[];                                                // min температура в точке
extern float    gFc_tempMax[];                                                // max температура в точке
extern uint16_t gFc_pressure[];                                               // давление в гПа
extern char     gFc_icon[][8];                                                // код иконки "01d".."50n"

// timezone берём из gWeather (как у тебя)
extern struct WeatherData gWeather;                                           // структура текущей погоды

// --------------------------- НАСТРОЙКИ ОТОБРАЖЕНИЯ --------------------------
static constexpr double HPA_TO_MMHG = 0.7500637554192;                        // коэффициент гПа → мм рт. ст.

#ifndef TARGET_FORECAST_ICON_PX
#define TARGET_FORECAST_ICON_PX 32                                            // целевой размер мини-иконки
#endif

// =================== ВАЖНОЕ ИСПРАВЛЕНИЕ ПО ТВОЕМУ "СДВИГУ" ====================
// Сдвиг только для первого дня (Day1) на 1 ячейку вправо.
// 0 = без сдвига, 1 = начать Day1 со 2-й ячейки (первая останется пустой).
#ifndef FORECAST_DAY1_SHIFT_RIGHT
#define FORECAST_DAY1_SHIFT_RIGHT 1
#endif

// --------------------------- ВНУТРЕННЯЯ КАРТА slot->fc_index -----------------
// После группировки по дням slot40 уже НЕ равен индексу прогноза.
// Чтобы правильно затемнять "ночные" слоты — сохраняем fc_index сюда.
static int8_t s_slot_to_fc[40];                                               // -1 = слот пустой, иначе fc_index 0..39

// --------------------------- 1) Ключ даты YYYYMMDD ---------------------------
static inline int32_t local_yyyymmdd_key(uint32_t utc, int32_t tzSec)          // получить ключ даты по локальному времени
{
  time_t t = (time_t)utc + (time_t)tzSec;                                     // UTC + смещение провайдера
  struct tm tmv;                                                              // структура времени
  gmtime_r(&t, &tmv);                                                         // разбор (уже "локальное", потому что tz прибавили)
  int32_t y = (int32_t)(tmv.tm_year + 1900);                                  // год
  int32_t m = (int32_t)(tmv.tm_mon + 1);                                      // месяц 1..12
  int32_t d = (int32_t)(tmv.tm_mday);                                         // день 1..31
  return (y * 10000) + (m * 100) + d;                                         // YYYYMMDD
}

static inline bool forecast_day_sun_times(uint32_t dayKey, uint32_t* outSunrise, uint32_t* outSunset)
{
  if (outSunrise) *outSunrise = 0;
  if (outSunset)  *outSunset  = 0;

  for (uint8_t i = 0; i < gFc_day_count; ++i) {
    if (gFc_day_key[i] == dayKey) {
      if (outSunrise) *outSunrise = gFc_day_sunrise[i];
      if (outSunset)  *outSunset  = gFc_day_sunset[i];
      return true;
    }
  }

  return false;
}

static inline bool forecast_slot_is_night(uint8_t fc_index, uint32_t dayKey)
{
  if (fc_index >= (uint8_t)gFcCount) return false;

  uint32_t sunriseUtc = 0;
  uint32_t sunsetUtc = 0;
  if (forecast_day_sun_times(dayKey, &sunriseUtc, &sunsetUtc) && sunriseUtc && sunsetUtc) {
    time_t slotLocal = (time_t)gFc_dt[fc_index] + (time_t)gWeather.timezone;
    time_t riseLocal = (time_t)sunriseUtc + (time_t)gWeather.timezone;
    time_t setLocal  = (time_t)sunsetUtc + (time_t)gWeather.timezone;
    return (slotLocal < riseLocal) || (slotLocal >= setLocal);
  }

  // Fallback: если дневных времен нет, ориентируемся на код иконки.
  return (gFc_icon[fc_index][2] == 'n');
}

static inline void apply_slot_icon_daynight(lv_obj_t* img, bool night)
{
  if (!img) return;
  (void)night;
}

// --------------------------- 3) Маппинг слота 0..39 -> objects.* --------------
// Возвращает: контейнер слота, time label, temp label, pressure label, icon img
static inline void get_forecast40_slot_objs(uint8_t slot40,                   // слот 0..39
                                            lv_obj_t** out_cont,              // контейнер слота
                                            lv_obj_t** out_time,              // label времени
                                            lv_obj_t** out_temp,              // label температуры
                                            lv_obj_t** out_press,             // label давления
                                            lv_obj_t** out_img)               // img иконки
{
  *out_cont  = nullptr;                                                       // сброс
  *out_time  = nullptr;                                                       // сброс
  *out_temp  = nullptr;                                                       // сброс
  *out_press = nullptr;                                                       // сброс
  *out_img   = nullptr;                                                       // сброс

  uint8_t idx = (uint8_t)(9 + slot40);                                        // EEZ: time_9..time_48 соответствуют 40 слотам

  switch (idx) {
    // --- Day 1 (time_9..16) ------------------------------------------------
    case  9: *out_cont=objects.container_forecast_1_1; *out_time=objects.container_time_9;  *out_temp=objects.container_tempersture_9;  *out_press=objects.container_pressure_9;  *out_img=objects.i_t2_9;  break;
    case 10: *out_cont=objects.container_forecast_1_2; *out_time=objects.container_time_10; *out_temp=objects.container_tempersture_10; *out_press=objects.container_pressure_10; *out_img=objects.i_t2_10; break;
    case 11: *out_cont=objects.container_forecast_1_3; *out_time=objects.container_time_11; *out_temp=objects.container_tempersture_11; *out_press=objects.container_pressure_11; *out_img=objects.i_t2_11; break;
    case 12: *out_cont=objects.container_forecast_1_4; *out_time=objects.container_time_12; *out_temp=objects.container_tempersture_12; *out_press=objects.container_pressure_12; *out_img=objects.i_t2_12; break;
    case 13: *out_cont=objects.container_forecast_1_5; *out_time=objects.container_time_13; *out_temp=objects.container_tempersture_13; *out_press=objects.container_pressure_13; *out_img=objects.i_t2_13; break;
    case 14: *out_cont=objects.container_forecast_1_6; *out_time=objects.container_time_14; *out_temp=objects.container_tempersture_14; *out_press=objects.container_pressure_14; *out_img=objects.i_t2_14; break;
    case 15: *out_cont=objects.container_forecast_1_7; *out_time=objects.container_time_15; *out_temp=objects.container_tempersture_15; *out_press=objects.container_pressure_15; *out_img=objects.i_t2_15; break;
    case 16: *out_cont=objects.container_forecast_1_8; *out_time=objects.container_time_16; *out_temp=objects.container_tempersture_16; *out_press=objects.container_pressure_16; *out_img=objects.i_t2_16; break;

    // --- Day 2 (time_17..24) -----------------------------------------------
    case 17: *out_cont=objects.container_forecast_2_1; *out_time=objects.container_time_17; *out_temp=objects.container_tempersture_17; *out_press=objects.container_pressure_17; *out_img=objects.i_t2_17; break;
    case 18: *out_cont=objects.container_forecast_2_2; *out_time=objects.container_time_18; *out_temp=objects.container_tempersture_18; *out_press=objects.container_pressure_18; *out_img=objects.i_t2_18; break;
    case 19: *out_cont=objects.container_forecast_2_3; *out_time=objects.container_time_19; *out_temp=objects.container_tempersture_19; *out_press=objects.container_pressure_19; *out_img=objects.i_t2_19; break;
    case 20: *out_cont=objects.container_forecast_2_4; *out_time=objects.container_time_20; *out_temp=objects.container_tempersture_20; *out_press=objects.container_pressure_20; *out_img=objects.i_t2_20; break;
    case 21: *out_cont=objects.container_forecast_2_5; *out_time=objects.container_time_21; *out_temp=objects.container_tempersture_21; *out_press=objects.container_pressure_21; *out_img=objects.i_t2_21; break;
    case 22: *out_cont=objects.container_forecast_2_6; *out_time=objects.container_time_22; *out_temp=objects.container_tempersture_22; *out_press=objects.container_pressure_22; *out_img=objects.i_t2_22; break;
    case 23: *out_cont=objects.container_forecast_2_7; *out_time=objects.container_time_23; *out_temp=objects.container_tempersture_23; *out_press=objects.container_pressure_23; *out_img=objects.i_t2_23; break;
    case 24: *out_cont=objects.container_forecast_2_8; *out_time=objects.container_time_24; *out_temp=objects.container_tempersture_24; *out_press=objects.container_pressure_24; *out_img=objects.i_t2_24; break;

    // --- Day 3 (time_25..32) -----------------------------------------------
    case 25: *out_cont=objects.container_forecast_3_1; *out_time=objects.container_time_25; *out_temp=objects.container_tempersture_25; *out_press=objects.container_pressure_25; *out_img=objects.i_t2_25; break;
    case 26: *out_cont=objects.container_forecast_3_2; *out_time=objects.container_time_26; *out_temp=objects.container_tempersture_26; *out_press=objects.container_pressure_26; *out_img=objects.i_t2_26; break;
    case 27: *out_cont=objects.container_forecast_3_3; *out_time=objects.container_time_27; *out_temp=objects.container_tempersture_27; *out_press=objects.container_pressure_27; *out_img=objects.i_t2_27; break;
    case 28: *out_cont=objects.container_forecast_3_4; *out_time=objects.container_time_28; *out_temp=objects.container_tempersture_28; *out_press=objects.container_pressure_28; *out_img=objects.i_t2_28; break;
    case 29: *out_cont=objects.container_forecast_3_5; *out_time=objects.container_time_29; *out_temp=objects.container_tempersture_29; *out_press=objects.container_pressure_29; *out_img=objects.i_t2_29; break;
    case 30: *out_cont=objects.container_forecast_3_6; *out_time=objects.container_time_30; *out_temp=objects.container_tempersture_30; *out_press=objects.container_pressure_30; *out_img=objects.i_t2_30; break;
    case 31: *out_cont=objects.container_forecast_3_7; *out_time=objects.container_time_31; *out_temp=objects.container_tempersture_31; *out_press=objects.container_pressure_31; *out_img=objects.i_t2_31; break;
    case 32: *out_cont=objects.container_forecast_3_8; *out_time=objects.container_time_32; *out_temp=objects.container_tempersture_32; *out_press=objects.container_pressure_32; *out_img=objects.i_t2_32; break;

    // --- Day 4 (time_33..40) -----------------------------------------------
    case 33: *out_cont=objects.container_forecast_4_1; *out_time=objects.container_time_33; *out_temp=objects.container_tempersture_33; *out_press=objects.container_pressure_33; *out_img=objects.i_t2_33; break;
    case 34: *out_cont=objects.container_forecast_4_2; *out_time=objects.container_time_34; *out_temp=objects.container_tempersture_34; *out_press=objects.container_pressure_34; *out_img=objects.i_t2_34; break;
    case 35: *out_cont=objects.container_forecast_4_3; *out_time=objects.container_time_35; *out_temp=objects.container_tempersture_35; *out_press=objects.container_pressure_35; *out_img=objects.i_t2_35; break;
    case 36: *out_cont=objects.container_forecast_4_4; *out_time=objects.container_time_36; *out_temp=objects.container_tempersture_36; *out_press=objects.container_pressure_36; *out_img=objects.i_t2_36; break;
    case 37: *out_cont=objects.container_forecast_4_5; *out_time=objects.container_time_37; *out_temp=objects.container_tempersture_37; *out_press=objects.container_pressure_37; *out_img=objects.i_t2_37; break;
    case 38: *out_cont=objects.container_forecast_4_6; *out_time=objects.container_time_38; *out_temp=objects.container_tempersture_38; *out_press=objects.container_pressure_38; *out_img=objects.i_t2_38; break;
    case 39: *out_cont=objects.container_forecast_4_7; *out_time=objects.container_time_39; *out_temp=objects.container_tempersture_39; *out_press=objects.container_pressure_39; *out_img=objects.i_t2_39; break;
    case 40: *out_cont=objects.container_forecast_4_8; *out_time=objects.container_time_40; *out_temp=objects.container_tempersture_40; *out_press=objects.container_pressure_40; *out_img=objects.i_t2_40; break;

    // --- Day 5 (time_41..48) -----------------------------------------------
    case 41: *out_cont=objects.container_forecast_5_1; *out_time=objects.container_time_41; *out_temp=objects.container_tempersture_41; *out_press=objects.container_pressure_41; *out_img=objects.i_t2_41; break;
    case 42: *out_cont=objects.container_forecast_5_2; *out_time=objects.container_time_42; *out_temp=objects.container_tempersture_42; *out_press=objects.container_pressure_42; *out_img=objects.i_t2_42; break;
    case 43: *out_cont=objects.container_forecast_5_3; *out_time=objects.container_time_43; *out_temp=objects.container_tempersture_43; *out_press=objects.container_pressure_43; *out_img=objects.i_t2_43; break;
    case 44: *out_cont=objects.container_forecast_5_4; *out_time=objects.container_time_44; *out_temp=objects.container_tempersture_44; *out_press=objects.container_pressure_44; *out_img=objects.i_t2_44; break;
    case 45: *out_cont=objects.container_forecast_5_5; *out_time=objects.container_time_45; *out_temp=objects.container_tempersture_45; *out_press=objects.container_pressure_45; *out_img=objects.i_t2_45; break;
    case 46: *out_cont=objects.container_forecast_5_6; *out_time=objects.container_time_46; *out_temp=objects.container_tempersture_46; *out_press=objects.container_pressure_46; *out_img=objects.i_t2_46; break;
    case 47: *out_cont=objects.container_forecast_5_7; *out_time=objects.container_time_47; *out_temp=objects.container_tempersture_47; *out_press=objects.container_pressure_47; *out_img=objects.i_t2_47; break;
    case 48: *out_cont=objects.container_forecast_5_8; *out_time=objects.container_time_48; *out_temp=objects.container_tempersture_48; *out_press=objects.container_pressure_48; *out_img=objects.i_t2_48; break;

    default: break;
  }
}





// --------------------------- DAY TITLE LABELS (5 штук) ------------------------
static inline lv_obj_t* get_day_title_label(uint8_t dayIndex) {
  switch (dayIndex) {
    case 0: return objects.text_label_1;
    case 1: return objects.text_label_2;
    case 2: return objects.text_label_3;
    case 3: return objects.text_label_4;
    case 4: return objects.text_label_5;
    default: return nullptr;
  }
}

// Формат: "Пт 19 дек" (ru)
static inline void fmt_day_title_ru(char* out, size_t outSize, uint32_t utc, int32_t tzSec) {
  if (!out || outSize == 0) return;

  static const char* WD[7] = {"Вс","Пн","Вт","Ср","Чт","Пт","Сб"};
  static const char* MN[12]= {"янв","фев","мар","апр","май","июн","июл","авг","сен","окт","ноя","дек"};

  time_t t = (time_t)utc + (time_t)tzSec;
  struct tm tmv;
  gmtime_r(&t, &tmv);

  const char* wd = (tmv.tm_wday >= 0 && tmv.tm_wday < 7) ? WD[tmv.tm_wday] : "??";
  const char* mn = (tmv.tm_mon  >= 0 && tmv.tm_mon  < 12) ? MN[tmv.tm_mon]  : "???";

  snprintf(out, outSize, "%s %02d %s", wd, tmv.tm_mday, mn);
}

static inline void clear_all_day_titles(void) {
  for (uint8_t d = 0; d < 5; ++d) {
    lv_obj_t* lbl = get_day_title_label(d);
    if (lbl) lv_label_set_text(lbl, "");
  }
}









// --------------------------- 4) Скрыть слот -----------------------------------
static inline void hide_slot40(uint8_t slot40)
{
  lv_obj_t *cont=nullptr, *t=nullptr, *temp=nullptr, *press=nullptr, *img=nullptr;
  get_forecast40_slot_objs(slot40, &cont, &t, &temp, &press, &img);
  if (t)     lv_label_set_text(t, "");
  if (temp)  lv_label_set_text(temp, "");
  if (press) lv_label_set_text(press, "");
  if (img)   lv_image_set_src(img, nullptr);
  if (cont)  lv_obj_add_flag(cont, LV_OBJ_FLAG_HIDDEN);
  s_slot_to_fc[slot40] = -1;                                                  // отметить, что слот пустой
}

// --------------------------- 5) Заполнить слот --------------------------------
static inline void show_and_fill_slot40(uint8_t slot40, uint8_t fc_index)
{
  if (slot40 >= 40) return;                                                   // защита
  if (fc_index >= (uint8_t)gFcCount) return;                                  // защита

  lv_obj_t *cont=nullptr, *t=nullptr, *temp=nullptr, *press=nullptr, *img=nullptr;
  get_forecast40_slot_objs(slot40, &cont, &t, &temp, &press, &img);
  if (!cont || !t || !temp || !press || !img) return;

  lv_obj_clear_flag(cont, LV_OBJ_FLAG_HIDDEN);

  char buf[32];

  fmt_DD_HHMM(buf, sizeof(buf), gFc_dt[fc_index], gWeather.timezone);
  lv_label_set_text(t, buf);

  int tmin = (int)lroundf(gFc_tempMin[fc_index]);
  int tmax = (int)lroundf(gFc_tempMax[fc_index]);
  if (tmin > tmax) { int tmp=tmin; tmin=tmax; tmax=tmp; }
  snprintf(buf, sizeof(buf), "%d/%d", tmin, tmax);
  lv_label_set_text(temp, buf);

  int mm = (int)lround((double)gFc_pressure[fc_index] * HPA_TO_MMHG);
  snprintf(buf, sizeof(buf), "%dмм", mm);
  lv_label_set_text(press, buf);

  const lv_img_dsc_t* iconPtr = icon_ptr_from_code(gFc_icon[fc_index], false);
  image_set_and_fit_square(img, iconPtr, TARGET_FORECAST_ICON_PX);
  apply_slot_icon_daynight(img, (gFc_icon[fc_index][2] == 'n'));

  s_slot_to_fc[slot40] = (int8_t)fc_index;                                    // сохранить связь slot->fc_index (для day/night)
}

// --------------------------- ПУБЛИЧНЫЕ ФУНКЦИИ ---------------------------------
void forecast5d40_clear_all(void)
{
  for (uint8_t s = 0; s < 40; ++s) {
    hide_slot40(s);
  }
}

void forecast5d40_fill_all(void)
{
  // --- 1) Сначала очищаем/прячем все 40 ячеек ---
  forecast5d40_clear_all();

  // --- 2) Если прогноза нет — выходим ---
  if (gFcCount <= 0) return;

  // --- 3) Внутренние таблицы группировки по дням ---
  int32_t dayKey[5];                 // ключ YYYYMMDD для каждого из 5 дней
  uint8_t dayCount[5];               // сколько точек (0..8) в каждом дне
  int8_t  mapFc[5][8];               // mapFc[day][pos] = fc_index (0..39) или -1

  // --- 4) Инициализация массивов ---
  for (uint8_t d = 0; d < 5; ++d) {
    dayKey[d] = 0;
    dayCount[d] = 0;
    for (uint8_t k = 0; k < 8; ++k) mapFc[d][k] = -1;
  }

  // --- 5) Группируем точки прогноза по дням (локальная дата по timezone) ---
  uint8_t daysUsed = 0;

  for (uint8_t i = 0; i < (uint8_t)gFcCount; ++i) {
    int32_t key = local_yyyymmdd_key(gFc_dt[i], gWeather.timezone);

    int8_t dayIndex = -1;
    for (uint8_t d = 0; d < daysUsed; ++d) {
      if (dayKey[d] == key) { dayIndex = (int8_t)d; break; }
    }

    if (dayIndex < 0) {
      if (daysUsed >= 5) break;
      dayIndex = (int8_t)daysUsed;
      dayKey[daysUsed] = key;
      dayCount[daysUsed] = 0;
      daysUsed++;
    }

    if (dayCount[(uint8_t)dayIndex] >= 8) continue;

    uint8_t pos = dayCount[(uint8_t)dayIndex];
    mapFc[(uint8_t)dayIndex][pos] = (int8_t)i;
    dayCount[(uint8_t)dayIndex]++;
  }

  // --- 6) Хелпер: получить label дня (text_label_1..5) по индексу секции 0..4 ---
  auto get_day_label = [&](uint8_t d) -> lv_obj_t* {
    switch (d) {
      case 0: return objects.text_label_1;
      case 1: return objects.text_label_2;
      case 2: return objects.text_label_3;
      case 3: return objects.text_label_4;
      case 4: return objects.text_label_5;
      default: return nullptr;
    }
  };

  // --- 7) Таблицы для форматирования даты по-русски ---
  static const char* WD[7]  = { "Вс","Пн","Вт","Ср","Чт","Пт","Сб" };
  static const char* MON[12]= { "Янв","Фев","Мар","Апр","Май","Июн","Июл","Авг","Сен","Окт","Ноя","Дек" };

  // --- 8) Заполняем секции (дни) ---
  for (uint8_t d = 0; d < daysUsed; ++d) {

    uint8_t cnt = dayCount[d];
    if (cnt == 0) {
      lv_obj_t* lbl = get_day_label(d);
      if (lbl) lv_label_set_text(lbl, "");
      continue;
    }

    // --- 8.1) Заполняем заголовок дня (text_label_d) по первой точке дня ---
    int8_t first_fc = mapFc[d][0];
    lv_obj_t* dayLbl = get_day_label(d);

    if (dayLbl && first_fc >= 0 && first_fc < (int8_t)gFcCount) {
      time_t t = (time_t)gFc_dt[(uint8_t)first_fc] + (time_t)gWeather.timezone;
      struct tm tmv;
      gmtime_r(&t, &tmv);

      char title[32];
      const char* w = WD[tmv.tm_wday];
      const char* m = (tmv.tm_mon >= 0 && tmv.tm_mon < 12) ? MON[tmv.tm_mon] : "";
      snprintf(title, sizeof(title), "%s %02d %s", w, tmv.tm_mday, m);

      lv_label_set_text(dayLbl, title);
    }

    // --- 8.2) Смещение вправо только для первого дня (сегодня): выравниваем к правому краю секции ---
    uint8_t start = (d == 0) ? (uint8_t)(8 - cnt) : 0;

    // --- 8.3) База секции (0,8,16,24,32) ---
    uint8_t base = (uint8_t)(d * 8);

    // --- 8.4) Рисуем ячейки дня ---
    for (uint8_t k = 0; k < cnt; ++k) {
      int8_t fc_index = mapFc[d][k];
      if (fc_index < 0) continue;

      uint8_t slot40 = (uint8_t)(base + start + k);
      show_and_fill_slot40(slot40, (uint8_t)fc_index);
    }
  }

  // --- 9) Если дней меньше 5 — очистим оставшиеся заголовки, чтобы не висел старый текст ---
  for (uint8_t d = daysUsed; d < 5; ++d) {
    lv_obj_t* lbl = get_day_label(d);
    if (lbl) lv_label_set_text(lbl, "");
  }
}


void forecast5d40_apply_daynight(void)
{
  const lv_color_t DAY_BG     = lv_color_hex(0xff31c0f3);
  const lv_color_t NIGHT_BG   = lv_color_hex(0x1b2430);
  const lv_color_t DAY_TEXT   = lv_color_hex(0x000000);
  const lv_color_t NIGHT_TEXT = lv_color_hex(0xffffff);
  const lv_color_t DAY_BORDER = lv_color_hex(0x8d1313);
  const lv_color_t NIGHT_BORDER = lv_color_hex(0x5f7f9a);
  const uint8_t    DAY_OPA    = 0;
  const uint8_t    NIGHT_OPA  = 255;

  for (uint8_t slot = 0; slot < 40; ++slot) {
    lv_obj_t *cont=nullptr, *t=nullptr, *temp=nullptr, *press=nullptr, *img=nullptr;
    get_forecast40_slot_objs(slot, &cont, &t, &temp, &press, &img);
    if (!cont) continue;
    if (lv_obj_has_flag(cont, LV_OBJ_FLAG_HIDDEN)) continue;

    // Берём РЕАЛЬНЫЙ fc_index для этого слота (после группировки)
    int8_t fc_index = s_slot_to_fc[slot];
    bool night = false;
    if (fc_index >= 0 && fc_index < (int8_t)gFcCount) {
      uint32_t slotDayKey = local_yyyymmdd_key(gFc_dt[(uint8_t)fc_index], gWeather.timezone);
      night = forecast_slot_is_night((uint8_t)fc_index, slotDayKey);
    }

    lv_obj_set_style_bg_color(cont, night ? NIGHT_BG : DAY_BG, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(cont,   night ? NIGHT_OPA : DAY_OPA, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(cont, night ? NIGHT_BORDER : DAY_BORDER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(cont,   255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(cont, night ? 2 : 1, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_color_t tc = night ? NIGHT_TEXT : DAY_TEXT;
    if (t)     lv_obj_set_style_text_color(t,     tc, LV_PART_MAIN | LV_STATE_DEFAULT);
    if (temp)  lv_obj_set_style_text_color(temp,  tc, LV_PART_MAIN | LV_STATE_DEFAULT);
    if (press) lv_obj_set_style_text_color(press, tc, LV_PART_MAIN | LV_STATE_DEFAULT);
    apply_slot_icon_daynight(img, night);
  }
}

void action_open_forecast_screen_5days(void)
{
  forecast5d40_fill_all();
  forecast5d40_apply_daynight();
}
