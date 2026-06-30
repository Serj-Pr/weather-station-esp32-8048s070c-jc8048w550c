#include "ui_daynight_theme.h"

#include <esp32_smartdisplay.h>
#include "ui/ui.h"
#include "ui/screens.h"
#include "ui/images.h"
#include "vars.h"
#include <cstdlib>
#include <time.h>

static bool g_ui_daynight_is_night = false;
static constexpr lv_state_t NIGHT_STATE = LV_STATE_USER_1;

static constexpr uint32_t DAY_MAIN_BG_HEX = 0xff31c0f3;         // Основной фон днём: яркий голубой, как штатная дневная тема
static constexpr uint32_t NIGHT_MAIN_BG_HEX = 0x24313d;         // Основной фон ночью: тёмный сине-серый, чтобы сразу отличался от дня
static constexpr uint32_t DAY_MAIN_TEXT_HEX = 0x000000;         // Основной текст днём: чёрный, на светлом фоне читается нормально
static constexpr uint32_t NIGHT_MAIN_TEXT_HEX = 0xffffff;       // Основной текст ночью: белый, чтобы читался на тёмном фоне
static constexpr uint32_t NIGHT_MAIN_CHART_BG_HEX = 0x1f2833;    // Фон нижних 4 графиков на main ночью: тёмно-синий, чтобы не оставался белым
static constexpr uint32_t NIGHT_MAIN_CHART_TEXT_HEX = 0xffffff;  // Подписи нижних 4 графиков ночью: белые для читаемости
static constexpr uint32_t NIGHT_MAIN_CHART_BORDER_HEX = 0x404040;// Рамка нижних 4 графиков ночью: тёмно-серая, чтобы не шумела
static constexpr uint32_t NIGHT_FORECAST_SLOT_BG_HEX = 0x5F7895; // Фон именно ночной карточки на main: чуть темнее, чтобы слот читался отдельно
static constexpr uint32_t NIGHT_FORECAST_SLOT_BORDER_HEX = 0x5f7f9a; // Граница ночной карточки: холодный серо-синий акцент
static constexpr float DAY_BACKLIGHT_LEVEL = 0.50f;               // Яркость экрана днём: штатный уровень библиотеки дисплея
static constexpr float NIGHT_BACKLIGHT_MIN_LEVEL = 0.00f;         // Нижняя граница яркости ночью: экран можно почти погасить
static constexpr float NIGHT_BACKLIGHT_MAX_LEVEL = 1.00f;         // Верхняя граница яркости ночью: полный свет, если нужен для отладки

static float g_ui_daynight_backlight_level = -1.0f;               // Последний применённый уровень подсветки, чтобы не дёргать PWM без нужды

static inline lv_color_t from_hex(uint32_t hex)
{
  return lv_color_hex(hex);
}

static inline uint32_t pick_hex(uint32_t day, uint32_t night)
{
  return g_ui_daynight_is_night ? night : day;
}

static inline float clamp01(float value)
{
  if (value < NIGHT_BACKLIGHT_MIN_LEVEL) {
    return NIGHT_BACKLIGHT_MIN_LEVEL;
  }
  if (value > NIGHT_BACKLIGHT_MAX_LEVEL) {
    return NIGHT_BACKLIGHT_MAX_LEVEL;
  }
  return value;
}

static inline float night_backlight_level_from_var()
{
  const char* raw = get_var_night_backlight();
  const int percent = raw ? std::atoi(raw) : 0;
  const int clamped = percent < 0 ? 0 : (percent > 100 ? 100 : percent);
  return clamp01((float)clamped / 100.0f);
}

static inline void apply_backlight(bool night)
{
  const float target = night ? night_backlight_level_from_var() : DAY_BACKLIGHT_LEVEL;
  if (g_ui_daynight_backlight_level == target) {
    return;
  }

  smartdisplay_lcd_set_backlight(target);
  g_ui_daynight_backlight_level = target;
}

static inline bool theme_is_night_by_time(uint32_t now_utc,
                                          int32_t tz_sec,
                                          uint32_t sunrise_utc,
                                          uint32_t sunset_utc,
                                          bool prefer_sun_times,
                                          const char* current_icon_code)
{
  const char* forced = get_var_force_night_theme();
  if (forced && forced[0] == '1') {
    return true;
  }
  if (prefer_sun_times && sunrise_utc && sunset_utc) {
    int32_t now  = (int32_t)now_utc     + tz_sec;
    int32_t rise = (int32_t)sunrise_utc + tz_sec;
    int32_t set  = (int32_t)sunset_utc  + tz_sec;
    return (now < rise) || (now >= set);
  }
  return (current_icon_code && current_icon_code[2] == 'n');
}

lv_color_t ui_daynight_main_bg(void) { return from_hex(pick_hex(DAY_MAIN_BG_HEX, NIGHT_MAIN_BG_HEX)); }
lv_color_t ui_daynight_main_text(void) { return from_hex(pick_hex(DAY_MAIN_TEXT_HEX, NIGHT_MAIN_TEXT_HEX)); }

static inline void style_screen_bg(lv_obj_t* obj, lv_color_t bg)
{
  if (!obj) return;
  lv_obj_set_style_bg_color(obj, bg, LV_PART_MAIN | NIGHT_STATE);
  lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_MAIN | NIGHT_STATE);
}

static inline void style_text(lv_obj_t* obj, lv_color_t text)
{
  if (!obj) return;
  lv_obj_set_style_text_color(obj, text, LV_PART_MAIN | NIGHT_STATE);
}

static inline bool main_forecast_slot_is_night(uint8_t idx)
{
  if (idx >= (uint8_t)gFcCount) {
    return false;
  }

  const char* icon = gFc_icon[idx];
  return icon && icon[2] == 'n';
}

static inline void style_main_forecast_slot(lv_obj_t* cont,
                                            lv_obj_t* time_lbl,
                                            lv_obj_t* temp_lbl,
                                            lv_obj_t* press_lbl,
                                            bool night_slot,
                                            bool night_theme)
{
  if (!cont) return;

  const lv_color_t day_text = lv_color_black();
  const lv_color_t night_text = ui_daynight_main_text();
  const lv_color_t text_color = (night_theme || night_slot) ? night_text : day_text;

  if (night_slot) {
    lv_obj_add_state(cont, NIGHT_STATE);
    lv_obj_set_style_bg_color(cont, from_hex(NIGHT_FORECAST_SLOT_BG_HEX), LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_bg_opa(cont, LV_OPA_COVER, LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_border_color(cont, from_hex(NIGHT_FORECAST_SLOT_BORDER_HEX), LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_border_opa(cont, LV_OPA_COVER, LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_border_width(cont, 2, LV_PART_MAIN | NIGHT_STATE);
  } else {
    lv_obj_remove_state(cont, NIGHT_STATE);
    lv_obj_set_style_bg_color(cont, lv_color_black(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(cont, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(cont, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(cont, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(cont, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
  }

  if (time_lbl) {
    lv_obj_set_style_text_color(time_lbl, text_color, LV_PART_MAIN | LV_STATE_DEFAULT);
  }
  if (temp_lbl) {
    lv_obj_set_style_text_color(temp_lbl, text_color, LV_PART_MAIN | LV_STATE_DEFAULT);
  }
  if (press_lbl) {
    lv_obj_set_style_text_color(press_lbl, text_color, LV_PART_MAIN | LV_STATE_DEFAULT);
  }
}

static inline void style_main_chart(lv_obj_t* chart, bool night)
{
  if (!chart) return;

  if (night) {
    lv_obj_add_state(chart, NIGHT_STATE);
    lv_obj_set_style_bg_color(chart, from_hex(NIGHT_MAIN_CHART_BG_HEX), LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_bg_opa(chart, LV_OPA_COVER, LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_text_color(chart, from_hex(NIGHT_MAIN_CHART_TEXT_HEX), LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_border_color(chart, from_hex(NIGHT_MAIN_CHART_BORDER_HEX), LV_PART_MAIN | NIGHT_STATE);
    lv_obj_set_style_border_opa(chart, LV_OPA_COVER, LV_PART_MAIN | NIGHT_STATE);
  } else {
    lv_obj_remove_state(chart, NIGHT_STATE);
  }
}

static inline void style_main_bask_image(bool night)
{
  if (!objects.bask_img || !lv_obj_is_valid(objects.bask_img)) {
    return;
  }

  lv_image_set_src(objects.bask_img, night ? &img_bask_n : &img_bask);
  lv_obj_invalidate(objects.bask_img);
}

static void apply_main_forecast_theme(bool night)
{
  lv_obj_t* roots[] = { objects.main };
  lv_obj_t* forecast_conts[] = {
    objects.container, objects.container_1, objects.container_2, objects.container_3,
    objects.container_4, objects.container_5, objects.container_6, objects.container_7
  };
  lv_obj_t* times[] = {
    objects.container_time, objects.container_time_1, objects.container_time_2, objects.container_time_3,
    objects.container_time_4, objects.container_time_5, objects.container_time_6, objects.container_time_7
  };
  lv_obj_t* temps[] = {
    objects.container_tempersture, objects.container_tempersture_1, objects.container_tempersture_2, objects.container_tempersture_3,
    objects.container_tempersture_4, objects.container_tempersture_5, objects.container_tempersture_6, objects.container_tempersture_7
  };
  lv_obj_t* press[] = {
    objects.container_pressure, objects.container_pressure_1, objects.container_pressure_2, objects.container_pressure_3,
    objects.container_pressure_4, objects.container_pressure_5, objects.container_pressure_6, objects.container_pressure_7
  };

  for (lv_obj_t* root : roots) {
    if (!root) continue;
    if (night) {
      lv_obj_add_state(root, NIGHT_STATE);
      style_screen_bg(root, ui_daynight_main_bg());
      style_text(root, ui_daynight_main_text());
    } else {
      lv_obj_remove_state(root, NIGHT_STATE);
    }
  }

  style_main_bask_image(night);

  for (uint8_t i = 0; i < 8; ++i) {
    const bool slot_night = main_forecast_slot_is_night(i);
    style_main_forecast_slot(forecast_conts[i], times[i], temps[i], press[i], slot_night, night);
  }

  if (objects.description_reall) {
    if (night) {
      lv_obj_add_state(objects.description_reall, NIGHT_STATE);
      style_text(objects.description_reall, ui_daynight_main_text());
    } else {
      lv_obj_remove_state(objects.description_reall, NIGHT_STATE);
    }
  }

  lv_obj_t* extra_texts[] = {
    objects.time_label,
    objects.label_sunrise,
    objects.label_sunset
  };
  for (lv_obj_t* obj : extra_texts) {
    if (!obj) continue;
    if (night) {
      lv_obj_add_state(obj, NIGHT_STATE);
      style_text(obj, ui_daynight_main_text());
    } else {
      lv_obj_remove_state(obj, NIGHT_STATE);
    }
  }

  lv_obj_t* charts[] = {
    objects.chart_temperature,
    objects.chart_himidity,
    objects.chart_pressure,
    objects.chart_rain
  };
  for (lv_obj_t* chart : charts) {
    style_main_chart(chart, night);
  }
}

void ui_apply_daynight_theme(const char* current_icon_code,
                             uint32_t    now_utc,
                             int32_t     tz_sec,
                             uint32_t    sunrise_utc,
                             uint32_t    sunset_utc,
                             bool        prefer_sun_times)
{
  if (!objects.main) return;

  g_ui_daynight_is_night = theme_is_night_by_time(now_utc, tz_sec, sunrise_utc, sunset_utc,
                                                   prefer_sun_times, current_icon_code);

  apply_backlight(g_ui_daynight_is_night);
  apply_main_forecast_theme(g_ui_daynight_is_night);
}
