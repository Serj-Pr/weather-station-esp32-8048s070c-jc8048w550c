#pragma once                                                                 // защита от повторного включения

#include <stdint.h>                                                          // uint8_t, uint32_t
#include <stdbool.h>                                                         // bool

// Очистить/спрятать все 40 слотов (5×8) на экране прогноза                   // комментарий
void forecast5d40_clear_all(void);                                           // прототип

// Заполнить 40 слотов (5×8) данными из gFc_* с группировкой по дням           // комментарий
void forecast5d40_fill_all(void);                                            // прототип

// Применить дневной/ночной стиль для 40 слотов (ночные затемнить)            // комментарий
void forecast5d40_apply_daynight(void);                                      // прототип

// Экшен для EEZ: вызывать при активации экрана прогноза                       // комментарий
void action_open_forecast_screen_5days(void);                                // прототип
