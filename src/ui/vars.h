#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_NONE
};

// Native global variables

extern const char *get_var_ssid();
extern void set_var_ssid(const char *value);
extern const char *get_var_password();
extern void set_var_password(const char *value);
extern const char *get_var_lat();
extern void set_var_lat(const char *value);
extern const char *get_var_lon();
extern void set_var_lon(const char *value);
extern const char *get_var_apikey();
extern void set_var_apikey(const char *value);
extern const char *get_var_server();
extern void set_var_server(const char *value);
extern const char *get_var_ntp_server();
extern void set_var_ntp_server(const char *value);
extern const char *get_var_city();
extern void set_var_city(const char *value);
extern const char *get_var_country();
extern void set_var_country(const char *value);
extern const char *get_var_timezone();
extern void set_var_timezone(const char *value);
extern const char *get_var_owm_api_version();
extern void set_var_owm_api_version(const char *value);
extern const char *get_var_ssid2();
extern void set_var_ssid2(const char *value);
extern const char *get_var_password2();
extern void set_var_password2(const char *value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/