#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_scan_wifi(lv_event_t * e);
extern void action_exit_setting(lv_event_t * e);
extern void action_save_settings(lv_event_t * e);
extern void action_reset_defaults(lv_event_t * e);
extern void action_dropdown_owm_version_event_cb(lv_event_t * e);
extern void action_print_big_chrt_temperature(lv_event_t * e);
extern void action_print_big_chrt_pressure(lv_event_t * e);
extern void action_print_big_chrt_humidity(lv_event_t * e);
extern void action_print_big_chrt_rain(lv_event_t * e);
extern void action_screen_forecast(lv_event_t * e);
extern void action_sample_ssid(lv_event_t * e);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/