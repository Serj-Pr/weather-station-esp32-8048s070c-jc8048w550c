#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <lvgl.h>

#include "owm_ui_shared.h"

lv_color_t ui_daynight_main_bg(void);
lv_color_t ui_daynight_main_text(void);

void ui_apply_daynight_theme(const char* current_icon_code,
                             uint32_t    now_utc,
                             int32_t     tz_sec,
                             uint32_t    sunrise_utc,
                             uint32_t    sunset_utc,
                             bool        prefer_sun_times);
