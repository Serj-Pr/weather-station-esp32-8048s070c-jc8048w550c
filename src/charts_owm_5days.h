//==============================================================
// charts_owm_5days.h
// -------------------------------------------------------------
// Большие графики прогноза на 5 дней.
// Сейчас реализуем только ТЕМПЕРАТУРУ.
// График берёт данные напрямую из массивов gFc_* (waveshare.cpp).
//==============================================================

#ifndef CHARTS_OWM_5DAYS_H
#define CHARTS_OWM_5DAYS_H

#include <lvgl.h>                          // типы LVGL

// Максимальное количество точек прогноза (5 дней по 3 часа)
constexpr uint16_t BIG_POINTS_5D = 40;     // соответствует MAX_FORECAST в waveshare.cpp

// Основная функция большого графика температуры на 5 дней.
// Берёт данные напрямую из массивов gFc_temp[] / gFcCount.
void chart_temperature(void);
void chart_humidity();  
void chart_pressure();
void chart_rain();

// Обёртка для совместимости (если где-то уже вызывается).
void charts_layout_and_fill_big_full(void);

#endif // CHARTS_OWM_5DAYS_H
