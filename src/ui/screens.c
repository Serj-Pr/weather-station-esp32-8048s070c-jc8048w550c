#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

static const char *screen_names[] = { "Main", "screen_setting", "screen_chart", "screen_forecast" };
static const char *object_names[] = { "main", "screen_setting", "screen_chart", "screen_forecast", "bask_img", "button_setting", "obj0", "obj1", "label_temperature", "label_temperature_real", "label_humidity", "label_pressure", "label_humidity_real", "label_pressure_real", "label_air_quality", "time_label", "chart_temperature", "chart_himidity", "chart_pressure", "chart_rain", "image_icon", "container", "container_time", "container_tempersture", "i_t2", "container_pressure", "container_1", "container_time_1", "container_tempersture_1", "i_t2_1", "container_pressure_1", "container_2", "container_time_2", "container_tempersture_2", "i_t2_2", "container_pressure_2", "container_3", "container_time_3", "container_tempersture_3", "i_t2_3", "container_pressure_3", "container_4", "container_time_4", "container_tempersture_4", "i_t2_4", "container_pressure_4", "container_5", "container_time_5", "container_tempersture_5", "i_t2_5", "container_pressure_5", "container_6", "container_time_6", "container_tempersture_6", "i_t2_6", "container_pressure_6", "container_7", "container_time_7", "container_tempersture_7", "i_t2_7", "container_pressure_7", "description_reall", "icon_wifi_1", "icon_wifi_2", "icon_wifi_3", "icon_wifi_4", "icon_wifi_0", "obj2", "obj3", "label_sunrise", "label_sunset", "image_co", "co_lab1", "textarea_version", "button_exit_setting", "label_exit_setting", "kb_seting", "wifi_ssid", "textarea_lat", "textarea_lon", "textarea_city", "textarea_timezone", "textarea_country", "textarea_ntp_server", "textarea_apikey", "rez2", "wifi_password", "textarea_server", "obj4", "obj5", "button_reset_defaults", "label_save", "dropdown_versian", "button_scan_wifi", "s_sample_ssid", "obj6", "chart_big", "day_1", "day_2", "day_3", "day_4", "day_5", "level_1", "level_2", "level_3", "level_4", "level_5", "level_6", "level_7", "level_8", "level_9", "level_10", "container_forecast_1_1", "container_time_9", "container_tempersture_9", "i_t2_9", "container_pressure_9", "container_forecast_1_2", "container_time_10", "container_tempersture_10", "i_t2_10", "container_pressure_10", "container_forecast_1_3", "container_time_11", "container_tempersture_11", "i_t2_11", "container_pressure_11", "container_forecast_1_4", "container_time_12", "container_tempersture_12", "i_t2_12", "container_pressure_12", "container_forecast_1_5", "container_time_13", "container_tempersture_13", "i_t2_13", "container_pressure_13", "container_forecast_1_6", "container_time_14", "container_tempersture_14", "i_t2_14", "container_pressure_14", "container_forecast_1_7", "container_time_15", "container_tempersture_15", "i_t2_15", "container_pressure_15", "container_forecast_1_8", "container_time_16", "container_tempersture_16", "i_t2_16", "container_pressure_16", "container_forecast_2_1", "container_time_17", "container_tempersture_17", "i_t2_17", "container_pressure_17", "container_forecast_2_2", "container_time_18", "container_tempersture_18", "i_t2_18", "container_pressure_18", "container_forecast_2_3", "container_time_19", "container_tempersture_19", "i_t2_19", "container_pressure_19", "container_forecast_2_4", "container_time_20", "container_tempersture_20", "i_t2_20", "container_pressure_20", "container_forecast_2_5", "container_time_21", "container_tempersture_21", "i_t2_21", "container_pressure_21", "container_forecast_2_6", "container_time_22", "container_tempersture_22", "i_t2_22", "container_pressure_22", "container_forecast_2_7", "container_time_23", "container_tempersture_23", "i_t2_23", "container_pressure_23", "container_forecast_2_8", "container_time_24", "container_tempersture_24", "i_t2_24", "container_pressure_24", "container_forecast_3_1", "container_time_25", "container_tempersture_25", "i_t2_25", "container_pressure_25", "container_forecast_3_2", "container_time_26", "container_tempersture_26", "i_t2_26", "container_pressure_26", "container_forecast_3_3", "container_time_27", "container_tempersture_27", "i_t2_27", "container_pressure_27", "container_forecast_3_4", "container_time_28", "container_tempersture_28", "i_t2_28", "container_pressure_28", "container_forecast_3_5", "container_time_29", "container_tempersture_29", "i_t2_29", "container_pressure_29", "container_forecast_3_6", "container_time_30", "container_tempersture_30", "i_t2_30", "container_pressure_30", "container_forecast_3_7", "container_time_31", "container_tempersture_31", "i_t2_31", "container_pressure_31", "container_forecast_3_8", "container_time_32", "container_tempersture_32", "i_t2_32", "container_pressure_32", "container_forecast_4_1", "container_time_33", "container_tempersture_33", "i_t2_33", "container_pressure_33", "container_forecast_4_2", "container_time_34", "container_tempersture_34", "i_t2_34", "container_pressure_34", "container_forecast_4_3", "container_time_35", "container_tempersture_35", "i_t2_35", "container_pressure_35", "container_forecast_4_4", "container_time_36", "container_tempersture_36", "i_t2_36", "container_pressure_36", "container_forecast_4_5", "container_time_37", "container_tempersture_37", "i_t2_37", "container_pressure_37", "container_forecast_4_6", "container_time_38", "container_tempersture_38", "i_t2_38", "container_pressure_38", "container_forecast_4_7", "container_time_39", "container_tempersture_39", "i_t2_39", "container_pressure_39", "container_forecast_4_8", "container_time_40", "container_tempersture_40", "i_t2_40", "container_pressure_40", "container_forecast_5_1", "container_time_41", "container_tempersture_41", "i_t2_41", "container_pressure_41", "container_forecast_5_2", "container_time_42", "container_tempersture_42", "i_t2_42", "container_pressure_42", "container_forecast_5_3", "container_time_43", "container_tempersture_43", "i_t2_43", "container_pressure_43", "container_forecast_5_4", "container_time_44", "container_tempersture_44", "i_t2_44", "container_pressure_44", "container_forecast_5_5", "container_time_45", "container_tempersture_45", "i_t2_45", "container_pressure_45", "container_forecast_5_6", "container_time_46", "container_tempersture_46", "i_t2_46", "container_pressure_46", "container_forecast_5_7", "container_time_47", "container_tempersture_47", "i_t2_47", "container_pressure_47", "container_forecast_5_8", "container_time_48", "container_tempersture_48", "i_t2_48", "container_pressure_48", "text_label_1", "text_label_2", "text_label_3", "text_label_4", "text_label_5" };

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

static void event_handler_cb_main_button_setting(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 2, 0, e);
    }
}

static void event_handler_cb_main_chart_temperature(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 18, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_print_big_chrt_temperature(e);
    }
}

static void event_handler_cb_main_chart_himidity(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_print_big_chrt_humidity(e);
    }
}

static void event_handler_cb_main_chart_pressure(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 20, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_print_big_chrt_pressure(e);
    }
}

static void event_handler_cb_main_chart_rain(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 21, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_print_big_chrt_rain(e);
    }
}

static void event_handler_cb_main_container(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 23, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
}

static void event_handler_cb_main_container_1(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 28, 0, e);
    }
}

static void event_handler_cb_main_container_2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 33, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
}

static void event_handler_cb_main_container_3(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 38, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
}

static void event_handler_cb_main_container_4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 42, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
}

static void event_handler_cb_main_container_5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 48, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
}

static void event_handler_cb_main_container_6(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 53, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
}

static void event_handler_cb_main_container_7(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 58, 0, e);
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_screen_forecast(e);
    }
}

static void event_handler_cb_screen_setting_button_exit_setting(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_exit_setting(e);
    }
    if (event == LV_EVENT_RELEASED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 11, 1, e);
    }
}

static void event_handler_cb_screen_setting_wifi_ssid(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 14, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 14, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_lat(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 15, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 15, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_lon(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 16, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 16, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_city(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 17, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 17, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_timezone(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 18, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 18, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_country(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 19, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 19, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_ntp_server(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 20, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 20, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_apikey(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 21, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 21, 0, e);
    }
}

static void event_handler_cb_screen_setting_rez2(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 22, 0, e);
    }
}

static void event_handler_cb_screen_setting_wifi_password(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 23, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 23, 0, e);
    }
}

static void event_handler_cb_screen_setting_textarea_server(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            assignStringProperty(flowState, 24, 3, value, "Failed to assign Text in Textarea widget");
        }
    }
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 24, 0, e);
    }
}

static void event_handler_cb_screen_setting_obj4(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_save_settings(e);
    }
}

static void event_handler_cb_screen_setting_obj5(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 27, 0, e);
    }
}

static void event_handler_cb_screen_setting_button_reset_defaults(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_reset_defaults(e);
    }
}

static void event_handler_cb_screen_setting_dropdown_versian(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        e->user_data = (void *)0;
        action_dropdown_owm_version_event_cb(e);
    }
}

static void event_handler_cb_screen_setting_button_scan_wifi(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        action_scan_wifi(e);
    }
}

static void event_handler_cb_screen_setting_s_sample_ssid(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_VALUE_CHANGED) {
        e->user_data = (void *)0;
        action_sample_ssid(e);
    }
}

static void event_handler_cb_screen_chart_chart_big(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 0, 0, e);
    }
}

static void event_handler_cb_screen_forecast_screen_forecast(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    if (event == LV_EVENT_CLICKED) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 1, 0, e);
    }
}

//
// Screens
//

void create_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 800, 480);
    {
        lv_obj_t *parent_obj = obj;
        {
            // bask_img
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.bask_img = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 800, 480);
            lv_image_set_src(obj, &img_bask);
        }
        {
            // button_setting
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.button_setting = obj;
            lv_obj_set_pos(obj, 765, 0);
            lv_obj_set_size(obj, 35, 35);
            lv_obj_add_event_cb(obj, event_handler_cb_main_button_setting, LV_EVENT_ALL, flowState);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj0 = obj;
                    lv_obj_set_pos(obj, -4, 4);
                    lv_obj_set_size(obj, 31, 39);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x2048f1), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            lv_obj_t *obj = lv_line_create(parent_obj);
            objects.obj1 = obj;
            lv_obj_set_pos(obj, 0, 37);
            lv_obj_set_size(obj, 800, 1);
            static lv_point_precise_t line_points[] = {
                { 0, 0 },
                { 800, 0 }
            };
            lv_line_set_points(obj, line_points, 2);
            lv_obj_set_style_border_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x0004ff), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 11, 130);
            lv_obj_set_size(obj, 100, 23);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Влажность");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 11, 177);
            lv_obj_set_size(obj, 100, 23);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Давление");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 497, 38);
            lv_obj_set_size(obj, 174, 36);
            lv_obj_set_style_text_font(obj, &ui_font_m1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "В помещении");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 497, 119);
            lv_obj_set_size(obj, 75, 23);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Влажность ");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 497, 169);
            lv_obj_set_size(obj, 64, 23);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Давление");
        }
        {
            // label_temperature
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_temperature = obj;
            lv_obj_set_pos(obj, 11, 62);
            lv_obj_set_size(obj, 194, 68);
            lv_obj_set_style_text_font(obj, &ui_font_libre_baskerville, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "00");
        }
        {
            // label_temperature_real
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_temperature_real = obj;
            lv_obj_set_pos(obj, 512, 73);
            lv_obj_set_size(obj, 159, 46);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_48, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "0");
        }
        {
            // label_humidity
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_humidity = obj;
            lv_obj_set_pos(obj, 20, 147);
            lv_obj_set_size(obj, 104, 30);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "00%");
        }
        {
            // label_pressure
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_pressure = obj;
            lv_obj_set_pos(obj, 20, 200);
            lv_obj_set_size(obj, 130, 32);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "000 ");
        }
        {
            // label_humidity_real
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_humidity_real = obj;
            lv_obj_set_pos(obj, 513, 137);
            lv_obj_set_size(obj, 158, 32);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "0");
        }
        {
            // label_pressure_real
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_pressure_real = obj;
            lv_obj_set_pos(obj, 513, 189);
            lv_obj_set_size(obj, 158, 32);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "0");
        }
        {
            // label_air_quality
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_air_quality = obj;
            lv_obj_set_pos(obj, 689, 180);
            lv_obj_set_size(obj, 109, 30);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "5000ppm");
        }
        {
            // time_label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.time_label = obj;
            lv_obj_set_pos(obj, 11, 2);
            lv_obj_set_size(obj, 382, 33);
            lv_obj_set_style_text_font(obj, &ui_font_m1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "нет подсоединеня");
        }
        {
            // chart_temperature
            lv_obj_t *obj = lv_chart_create(parent_obj);
            objects.chart_temperature = obj;
            lv_obj_set_pos(obj, 1, 380);
            lv_obj_set_size(obj, 190, 100);
            lv_obj_add_event_cb(obj, event_handler_cb_main_chart_temperature, LV_EVENT_ALL, flowState);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_color(obj, lv_color_hex(0xc10606), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x09ac3c), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // chart_himidity
            lv_obj_t *obj = lv_chart_create(parent_obj);
            objects.chart_himidity = obj;
            lv_obj_set_pos(obj, 205, 380);
            lv_obj_set_size(obj, 190, 100);
            lv_obj_add_event_cb(obj, event_handler_cb_main_chart_himidity, LV_EVENT_ALL, flowState);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_color(obj, lv_color_hex(0xc10606), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x09ac3c), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // chart_pressure
            lv_obj_t *obj = lv_chart_create(parent_obj);
            objects.chart_pressure = obj;
            lv_obj_set_pos(obj, 405, 380);
            lv_obj_set_size(obj, 190, 100);
            lv_obj_add_event_cb(obj, event_handler_cb_main_chart_pressure, LV_EVENT_ALL, flowState);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_color(obj, lv_color_hex(0xc10606), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x09ac3c), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // chart_rain
            lv_obj_t *obj = lv_chart_create(parent_obj);
            objects.chart_rain = obj;
            lv_obj_set_pos(obj, 608, 380);
            lv_obj_set_size(obj, 190, 100);
            lv_obj_add_event_cb(obj, event_handler_cb_main_chart_rain, LV_EVENT_ALL, flowState);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_line_color(obj, lv_color_hex(0xc10606), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x09ac3c), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // image_icon
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.image_icon = obj;
            lv_obj_set_pos(obj, 209, 41);
            lv_obj_set_size(obj, 192, 192);
            lv_image_set_src(obj, &img_img_w_50n);
            lv_image_set_scale(obj, 350);
        }
        {
            // container
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container = obj;
            lv_obj_set_pos(obj, 1, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x114dd4), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 100, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_1 = obj;
            lv_obj_set_pos(obj, 102, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container_1, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_1 = obj;
                    lv_obj_set_pos(obj, 1, -1);
                    lv_obj_set_size(obj, 89, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_1 = obj;
                    lv_obj_set_pos(obj, 41, 21);
                    lv_obj_set_size(obj, 50, 18);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_1
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_1 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_1
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_1 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_2 = obj;
            lv_obj_set_pos(obj, 201, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container_2, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_2 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 93, 19);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_2 = obj;
                    lv_obj_set_pos(obj, 45, 21);
                    lv_obj_set_size(obj, 50, 18);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_2
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_2 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_im_test);
                }
                {
                    // container_pressure_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_2 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_3 = obj;
            lv_obj_set_pos(obj, 301, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container_3, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_3 = obj;
                    lv_obj_set_pos(obj, 0, 1);
                    lv_obj_set_size(obj, 93, 18);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_3 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_3
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_3 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_3 = obj;
                    lv_obj_set_pos(obj, 33, 39);
                    lv_obj_set_size(obj, 58, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_4 = obj;
            lv_obj_set_pos(obj, 401, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container_4, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_4 = obj;
                    lv_obj_set_pos(obj, 0, 1);
                    lv_obj_set_size(obj, 87, 18);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_4 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 49, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_4
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_4 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_4 = obj;
                    lv_obj_set_pos(obj, 33, 39);
                    lv_obj_set_size(obj, 54, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_5 = obj;
            lv_obj_set_pos(obj, 501, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container_5, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_5
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_5 = obj;
                    lv_obj_set_pos(obj, 0, 1);
                    lv_obj_set_size(obj, 93, 18);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_5
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_5 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 47, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_5
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_5 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_5
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_5 = obj;
                    lv_obj_set_pos(obj, 33, 39);
                    lv_obj_set_size(obj, 56, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_6 = obj;
            lv_obj_set_pos(obj, 601, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container_6, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_6
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_6 = obj;
                    lv_obj_set_pos(obj, 1, 1);
                    lv_obj_set_size(obj, 87, 18);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_6
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_6 = obj;
                    lv_obj_set_pos(obj, 42, 19);
                    lv_obj_set_size(obj, 46, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_6
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_6 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_6
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_6 = obj;
                    lv_obj_set_pos(obj, 33, 39);
                    lv_obj_set_size(obj, 55, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_7 = obj;
            lv_obj_set_pos(obj, 701, 289);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_add_event_cb(obj, event_handler_cb_main_container_7, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_7
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_7 = obj;
                    lv_obj_set_pos(obj, 0, 1);
                    lv_obj_set_size(obj, 92, 18);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_7
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_7 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 46, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_7
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_7 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_7
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_7 = obj;
                    lv_obj_set_pos(obj, 33, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // description_reall
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.description_reall = obj;
            lv_obj_set_pos(obj, 131, 240);
            lv_obj_set_size(obj, 460, 49);
            lv_obj_set_style_text_font(obj, &ui_font_m1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Дождь А может и нет, кто его знает");
        }
        {
            // icon-wifi_1
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.icon_wifi_1 = obj;
            lv_obj_set_pos(obj, 720, 3);
            lv_obj_set_size(obj, 32, 32);
            lv_image_set_src(obj, &img_icon_wifi_1);
            lv_obj_set_style_image_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // icon-wifi_2
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.icon_wifi_2 = obj;
            lv_obj_set_pos(obj, 720, 3);
            lv_obj_set_size(obj, 32, 32);
            lv_image_set_src(obj, &img_icon_wifi_2);
            lv_obj_set_style_image_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // icon-wifi_3
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.icon_wifi_3 = obj;
            lv_obj_set_pos(obj, 720, 3);
            lv_obj_set_size(obj, 32, 32);
            lv_image_set_src(obj, &img_icon_wifi_3);
            lv_obj_set_style_image_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // icon-wifi_4
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.icon_wifi_4 = obj;
            lv_obj_set_pos(obj, 720, 3);
            lv_obj_set_size(obj, 32, 32);
            lv_image_set_src(obj, &img_icon_wifi_4);
            lv_obj_set_style_image_opa(obj, 50, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // icon-wifi_0
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.icon_wifi_0 = obj;
            lv_obj_set_pos(obj, 720, 3);
            lv_obj_set_size(obj, 32, 32);
            lv_image_set_src(obj, &img_icon_wifi_0);
            lv_obj_set_style_image_recolor(obj, lv_color_hex(0xff0707), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_image_recolor_opa(obj, 250, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_image_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 0, 357);
            lv_obj_set_size(obj, 587, 16);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "           Температура                                   Влажность                                 Давление");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj2 = obj;
            lv_obj_set_pos(obj, 614, 357);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0x3f51b5), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Дождь мм");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj3 = obj;
            lv_obj_set_pos(obj, 741, 357);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Снег мм");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 0, 240);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Восход");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 0, 264);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Закат");
        }
        {
            // label_sunrise
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_sunrise = obj;
            lv_obj_set_pos(obj, 50, 243);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text_static(obj, "T");
        }
        {
            // label_sunset
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_sunset = obj;
            lv_obj_set_pos(obj, 50, 267);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text_static(obj, "T");
        }
        {
            // image_co
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.image_co = obj;
            lv_obj_set_pos(obj, 683, 80);
            lv_obj_set_size(obj, 100, 100);
            lv_image_set_src(obj, &img_img_);
        }
        {
            // co_lab1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.co_lab1 = obj;
            lv_obj_set_pos(obj, 701, 46);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Воздух CO2");
        }
    }
    
    tick_screen_main();
}

void delete_screen_main() {
    lv_obj_delete(objects.main);
    objects.main = 0;
    objects.bask_img = 0;
    objects.button_setting = 0;
    objects.obj0 = 0;
    objects.obj1 = 0;
    objects.label_temperature = 0;
    objects.label_temperature_real = 0;
    objects.label_humidity = 0;
    objects.label_pressure = 0;
    objects.label_humidity_real = 0;
    objects.label_pressure_real = 0;
    objects.label_air_quality = 0;
    objects.time_label = 0;
    objects.chart_temperature = 0;
    objects.chart_himidity = 0;
    objects.chart_pressure = 0;
    objects.chart_rain = 0;
    objects.image_icon = 0;
    objects.container = 0;
    objects.container_time = 0;
    objects.container_tempersture = 0;
    objects.i_t2 = 0;
    objects.container_pressure = 0;
    objects.container_1 = 0;
    objects.container_time_1 = 0;
    objects.container_tempersture_1 = 0;
    objects.i_t2_1 = 0;
    objects.container_pressure_1 = 0;
    objects.container_2 = 0;
    objects.container_time_2 = 0;
    objects.container_tempersture_2 = 0;
    objects.i_t2_2 = 0;
    objects.container_pressure_2 = 0;
    objects.container_3 = 0;
    objects.container_time_3 = 0;
    objects.container_tempersture_3 = 0;
    objects.i_t2_3 = 0;
    objects.container_pressure_3 = 0;
    objects.container_4 = 0;
    objects.container_time_4 = 0;
    objects.container_tempersture_4 = 0;
    objects.i_t2_4 = 0;
    objects.container_pressure_4 = 0;
    objects.container_5 = 0;
    objects.container_time_5 = 0;
    objects.container_tempersture_5 = 0;
    objects.i_t2_5 = 0;
    objects.container_pressure_5 = 0;
    objects.container_6 = 0;
    objects.container_time_6 = 0;
    objects.container_tempersture_6 = 0;
    objects.i_t2_6 = 0;
    objects.container_pressure_6 = 0;
    objects.container_7 = 0;
    objects.container_time_7 = 0;
    objects.container_tempersture_7 = 0;
    objects.i_t2_7 = 0;
    objects.container_pressure_7 = 0;
    objects.description_reall = 0;
    objects.icon_wifi_1 = 0;
    objects.icon_wifi_2 = 0;
    objects.icon_wifi_3 = 0;
    objects.icon_wifi_4 = 0;
    objects.icon_wifi_0 = 0;
    objects.obj2 = 0;
    objects.obj3 = 0;
    objects.label_sunrise = 0;
    objects.label_sunset = 0;
    objects.image_co = 0;
    objects.co_lab1 = 0;
    deletePageFlowState(0);
}

void tick_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    {
        const char *new_val = evalTextProperty(flowState, 3, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.obj0);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj0;
            lv_label_set_text(objects.obj0, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_screen_setting() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_setting = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 800, 480);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x067135), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 0, 42);
            lv_obj_set_size(obj, 229, 47);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Местоположение дома Широта");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 0, 113);
            lv_obj_set_size(obj, 229, 47);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Местоположение дома Долгота");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 229, 113);
            lv_obj_set_size(obj, 163, 47);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Страна");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 229, 42);
            lv_obj_set_size(obj, 163, 47);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Город");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 444, 42);
            lv_obj_set_size(obj, 128, 47);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Временная зона");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // textarea_version
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_version = obj;
            lv_obj_set_pos(obj, 620, 42);
            lv_obj_set_size(obj, 180, 41);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Версия");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 620, 113);
            lv_obj_set_size(obj, 180, 41);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Home ");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 444, 113);
            lv_obj_set_size(obj, 128, 41);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "NTP server");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 0, 199);
            lv_obj_set_size(obj, 158, 47);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Твой API ключ");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            lv_obj_set_pos(obj, 468, 199);
            lv_obj_set_size(obj, 239, 41);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "Server api.openweathermap.org");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // button_exit_setting
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.button_exit_setting = obj;
            lv_obj_set_pos(obj, 742, 0);
            lv_obj_set_size(obj, 53, 50);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_button_exit_setting, LV_EVENT_ALL, flowState);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // label_exit_setting
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_exit_setting = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "EXIT");
                }
            }
        }
        {
            // kb_seting
            lv_obj_t *obj = lv_keyboard_create(parent_obj);
            objects.kb_seting = obj;
            lv_obj_set_pos(obj, 0, 282);
            lv_obj_set_size(obj, 800, 198);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // wifi_ssid
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.wifi_ssid = obj;
            lv_obj_set_pos(obj, 212, 0);
            lv_obj_set_size(obj, 216, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_wifi_ssid, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_lat
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_lat = obj;
            lv_obj_set_pos(obj, 0, 71);
            lv_obj_set_size(obj, 138, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_lat, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_lon
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_lon = obj;
            lv_obj_set_pos(obj, 0, 144);
            lv_obj_set_size(obj, 138, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_lon, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_city
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_city = obj;
            lv_obj_set_pos(obj, 212, 71);
            lv_obj_set_size(obj, 156, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_city, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_timezone
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_timezone = obj;
            lv_obj_set_pos(obj, 428, 71);
            lv_obj_set_size(obj, 166, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_timezone, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_country
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_country = obj;
            lv_obj_set_pos(obj, 212, 145);
            lv_obj_set_size(obj, 156, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_country, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_ntp_server
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_ntp_server = obj;
            lv_obj_set_pos(obj, 428, 145);
            lv_obj_set_size(obj, 166, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_ntp_server, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_apikey
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_apikey = obj;
            lv_obj_set_pos(obj, 0, 240);
            lv_obj_set_size(obj, 320, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_apikey, LV_EVENT_ALL, flowState);
        }
        {
            // rez2
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.rez2 = obj;
            lv_obj_set_pos(obj, 638, 144);
            lv_obj_set_size(obj, 150, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_rez2, LV_EVENT_ALL, flowState);
        }
        {
            // wifi_password
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.wifi_password = obj;
            lv_obj_set_pos(obj, 468, 0);
            lv_obj_set_size(obj, 156, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, true);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_wifi_password, LV_EVENT_ALL, flowState);
        }
        {
            // textarea_server
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.textarea_server = obj;
            lv_obj_set_pos(obj, 468, 240);
            lv_obj_set_size(obj, 324, 42);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_textarea_server, LV_EVENT_ALL, flowState);
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj4 = obj;
            lv_obj_set_pos(obj, 649, 0);
            lv_obj_set_size(obj, 58, 50);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_obj4, LV_EVENT_ALL, flowState);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Save");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.obj5 = obj;
            lv_obj_set_pos(obj, 398, 236);
            lv_obj_set_size(obj, 60, 44);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_obj5, LV_EVENT_ALL, flowState);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.obj6 = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_40, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // button_reset_defaults
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.button_reset_defaults = obj;
            lv_obj_set_pos(obj, 329, 240);
            lv_obj_set_size(obj, 54, 36);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_button_reset_defaults, LV_EVENT_ALL, flowState);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xda0606), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 4, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "RESET");
                }
            }
        }
        {
            // label_save
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_save = obj;
            lv_obj_set_pos(obj, 212, 0);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_40, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xf00000), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x54ce77), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "   ");
        }
        {
            // dropdown_versian
            lv_obj_t *obj = lv_dropdown_create(parent_obj);
            objects.dropdown_versian = obj;
            lv_obj_set_pos(obj, 638, 71);
            lv_obj_set_size(obj, 150, LV_SIZE_CONTENT);
            lv_dropdown_set_options_static(obj, "Versian 2.5\nVersian 3.0\nVersion open_meteo");
            lv_dropdown_set_selected(obj, 0);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_dropdown_versian, LV_EVENT_ALL, flowState);
        }
        {
            // button_scan_wifi
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.button_scan_wifi = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 79, 44);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_button_scan_wifi, LV_EVENT_ALL, flowState);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Scan WiFi");
                }
            }
        }
        {
            // s_sample_ssid
            lv_obj_t *obj = lv_dropdown_create(parent_obj);
            objects.s_sample_ssid = obj;
            lv_obj_set_pos(obj, 113, 0);
            lv_obj_set_size(obj, 90, LV_SIZE_CONTENT);
            lv_dropdown_set_options_static(obj, "ssid 1\nssid 2");
            lv_dropdown_set_selected(obj, 0);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_setting_s_sample_ssid, LV_EVENT_ALL, flowState);
        }
    }
    
    eez_flow_delete_screen_on_unload(SCREEN_ID_SCREEN_SETTING - 1);
    
    tick_screen_screen_setting();
}

void delete_screen_screen_setting() {
    lv_obj_delete(objects.screen_setting);
    objects.screen_setting = 0;
    objects.textarea_version = 0;
    objects.button_exit_setting = 0;
    objects.label_exit_setting = 0;
    objects.kb_seting = 0;
    objects.wifi_ssid = 0;
    objects.textarea_lat = 0;
    objects.textarea_lon = 0;
    objects.textarea_city = 0;
    objects.textarea_timezone = 0;
    objects.textarea_country = 0;
    objects.textarea_ntp_server = 0;
    objects.textarea_apikey = 0;
    objects.rez2 = 0;
    objects.wifi_password = 0;
    objects.textarea_server = 0;
    objects.obj4 = 0;
    objects.obj5 = 0;
    objects.obj6 = 0;
    objects.button_reset_defaults = 0;
    objects.label_save = 0;
    objects.dropdown_versian = 0;
    objects.button_scan_wifi = 0;
    objects.s_sample_ssid = 0;
    deletePageFlowState(1);
}

void tick_screen_screen_setting() {
    void *flowState = getFlowState(0, 1);
    (void)flowState;
    {
        const char *new_val = evalTextProperty(flowState, 14, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.wifi_ssid);
        uint32_t max_length = lv_textarea_get_max_length(objects.wifi_ssid);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.wifi_ssid;
            lv_textarea_set_text(objects.wifi_ssid, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 15, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_lat);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_lat);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_lat;
            lv_textarea_set_text(objects.textarea_lat, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 16, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_lon);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_lon);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_lon;
            lv_textarea_set_text(objects.textarea_lon, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 17, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_city);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_city);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_city;
            lv_textarea_set_text(objects.textarea_city, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 18, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_timezone);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_timezone);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_timezone;
            lv_textarea_set_text(objects.textarea_timezone, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 19, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_country);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_country);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_country;
            lv_textarea_set_text(objects.textarea_country, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 20, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_ntp_server);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_ntp_server);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_ntp_server;
            lv_textarea_set_text(objects.textarea_ntp_server, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 21, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_apikey);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_apikey);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_apikey;
            lv_textarea_set_text(objects.textarea_apikey, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 23, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.wifi_password);
        uint32_t max_length = lv_textarea_get_max_length(objects.wifi_password);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.wifi_password;
            lv_textarea_set_text(objects.wifi_password, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 24, 3, "Failed to evaluate Text in Textarea widget");
        const char *cur_val = lv_textarea_get_text(objects.textarea_server);
        uint32_t max_length = lv_textarea_get_max_length(objects.textarea_server);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.textarea_server;
            lv_textarea_set_text(objects.textarea_server, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = evalTextProperty(flowState, 28, 3, "Failed to evaluate Text in Label widget");
        const char *cur_val = lv_label_get_text(objects.obj6);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj6;
            lv_label_set_text(objects.obj6, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_screen_chart() {
    void *flowState = getFlowState(0, 2);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_chart = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 800, 480);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x4eb2b2), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // chart_big
            lv_obj_t *obj = lv_chart_create(parent_obj);
            objects.chart_big = obj;
            lv_obj_set_pos(obj, 60, 30);
            lv_obj_set_size(obj, 740, 450);
            lv_obj_add_event_cb(obj, event_handler_cb_screen_chart_chart_big, LV_EVENT_ALL, flowState);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x8cc1ff), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // day_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.day_1 = obj;
            lv_obj_set_pos(obj, 60, 0);
            lv_obj_set_size(obj, 148, 38);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "");
        }
        {
            // day_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.day_2 = obj;
            lv_obj_set_pos(obj, 208, 0);
            lv_obj_set_size(obj, 148, 38);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "");
        }
        {
            // day_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.day_3 = obj;
            lv_obj_set_pos(obj, 356, 0);
            lv_obj_set_size(obj, 148, 38);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "");
        }
        {
            // day_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.day_4 = obj;
            lv_obj_set_pos(obj, 504, 0);
            lv_obj_set_size(obj, 148, 38);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "");
        }
        {
            // day_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.day_5 = obj;
            lv_obj_set_pos(obj, 652, 0);
            lv_obj_set_size(obj, 148, 38);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "");
        }
        {
            // level_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_1 = obj;
            lv_obj_set_pos(obj, 0, 463);
            lv_obj_set_size(obj, 60, 17);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_2 = obj;
            lv_obj_set_pos(obj, 0, 420);
            lv_obj_set_size(obj, 60, 19);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_3 = obj;
            lv_obj_set_pos(obj, 0, 371);
            lv_obj_set_size(obj, 60, 26);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_4 = obj;
            lv_obj_set_pos(obj, 0, 323);
            lv_obj_set_size(obj, 60, 22);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_5 = obj;
            lv_obj_set_pos(obj, 0, 272);
            lv_obj_set_size(obj, 60, 32);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_6
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_6 = obj;
            lv_obj_set_pos(obj, 0, 223);
            lv_obj_set_size(obj, 60, 19);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_7
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_7 = obj;
            lv_obj_set_pos(obj, 0, 173);
            lv_obj_set_size(obj, 60, 19);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_8
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_8 = obj;
            lv_obj_set_pos(obj, 0, 124);
            lv_obj_set_size(obj, 60, 45);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_9
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_9 = obj;
            lv_obj_set_pos(obj, 0, 72);
            lv_obj_set_size(obj, 60, 23);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
        {
            // level_10
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.level_10 = obj;
            lv_obj_set_pos(obj, 0, 25);
            lv_obj_set_size(obj, 60, 30);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "750mm");
        }
    }
    
    eez_flow_delete_screen_on_unload(SCREEN_ID_SCREEN_CHART - 1);
    
    tick_screen_screen_chart();
}

void delete_screen_screen_chart() {
    lv_obj_delete(objects.screen_chart);
    objects.screen_chart = 0;
    objects.chart_big = 0;
    objects.day_1 = 0;
    objects.day_2 = 0;
    objects.day_3 = 0;
    objects.day_4 = 0;
    objects.day_5 = 0;
    objects.level_1 = 0;
    objects.level_2 = 0;
    objects.level_3 = 0;
    objects.level_4 = 0;
    objects.level_5 = 0;
    objects.level_6 = 0;
    objects.level_7 = 0;
    objects.level_8 = 0;
    objects.level_9 = 0;
    objects.level_10 = 0;
    deletePageFlowState(2);
}

void tick_screen_screen_chart() {
    void *flowState = getFlowState(0, 2);
    (void)flowState;
}

void create_screen_screen_forecast() {
    void *flowState = getFlowState(0, 3);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.screen_forecast = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 800, 480);
    lv_obj_add_event_cb(obj, event_handler_cb_screen_forecast_screen_forecast, LV_EVENT_ALL, flowState);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x7afff9), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // container_forecast_1_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_1 = obj;
            lv_obj_set_pos(obj, 2, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_9
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_9 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_9
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_9 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_9
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_9 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_9
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_9 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_1_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_2 = obj;
            lv_obj_set_pos(obj, 102, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_10
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_10 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_10
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_10 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_10
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_10 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_10
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_10 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_1_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_3 = obj;
            lv_obj_set_pos(obj, 202, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_11
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_11 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_11
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_11 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_11
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_11 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_11
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_11 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_1_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_4 = obj;
            lv_obj_set_pos(obj, 302, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_12
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_12 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_12
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_12 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_12
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_12 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_12
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_12 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_1_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_5 = obj;
            lv_obj_set_pos(obj, 402, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_13
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_13 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_13
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_13 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_13
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_13 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_13
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_13 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_1_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_6 = obj;
            lv_obj_set_pos(obj, 502, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_14
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_14 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_14
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_14 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_14
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_14 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_14
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_14 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_1_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_7 = obj;
            lv_obj_set_pos(obj, 602, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_15
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_15 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_15
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_15 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_15
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_15 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_15
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_15 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_1_8
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_1_8 = obj;
            lv_obj_set_pos(obj, 702, 30);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_16
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_16 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_16
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_16 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_16
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_16 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_16
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_16 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_1 = obj;
            lv_obj_set_pos(obj, 2, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_17
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_17 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_17
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_17 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_17
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_17 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_17
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_17 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_2 = obj;
            lv_obj_set_pos(obj, 102, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_18
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_18 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_18
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_18 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_18
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_18 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_18
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_18 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_3 = obj;
            lv_obj_set_pos(obj, 202, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_19
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_19 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_19
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_19 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_19
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_19 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_19
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_19 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_4 = obj;
            lv_obj_set_pos(obj, 302, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_20
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_20 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_20
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_20 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_20
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_20 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_20
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_20 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_5 = obj;
            lv_obj_set_pos(obj, 402, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_21
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_21 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_21
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_21 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_21
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_21 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_21
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_21 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_6 = obj;
            lv_obj_set_pos(obj, 502, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_22
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_22 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_22
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_22 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_22
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_22 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_22
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_22 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_7 = obj;
            lv_obj_set_pos(obj, 602, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_23
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_23 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_23
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_23 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_23
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_23 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_23
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_23 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_2_8
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_2_8 = obj;
            lv_obj_set_pos(obj, 702, 123);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_24
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_24 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_24
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_24 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_24
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_24 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_24
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_24 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_1 = obj;
            lv_obj_set_pos(obj, 2, 216);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_25
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_25 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_25
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_25 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_25
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_25 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_25
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_25 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_2 = obj;
            lv_obj_set_pos(obj, 102, 216);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_26
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_26 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_26
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_26 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_26
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_26 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_26
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_26 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_3 = obj;
            lv_obj_set_pos(obj, 202, 216);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_27
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_27 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_27
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_27 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_27
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_27 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_27
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_27 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_4 = obj;
            lv_obj_set_pos(obj, 302, 217);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_28
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_28 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_28
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_28 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_28
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_28 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_28
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_28 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_5 = obj;
            lv_obj_set_pos(obj, 402, 217);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_29
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_29 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_29
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_29 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_29
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_29 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_29
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_29 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_6 = obj;
            lv_obj_set_pos(obj, 502, 217);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_30
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_30 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_30
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_30 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_30
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_30 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_30
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_30 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_7 = obj;
            lv_obj_set_pos(obj, 602, 217);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_31
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_31 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_31
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_31 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_31
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_31 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_31
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_31 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_3_8
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_3_8 = obj;
            lv_obj_set_pos(obj, 702, 217);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_32
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_32 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_32
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_32 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_32
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_32 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_32
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_32 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_1 = obj;
            lv_obj_set_pos(obj, 2, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_33
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_33 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_33
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_33 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_33
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_33 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_33
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_33 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_2 = obj;
            lv_obj_set_pos(obj, 102, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_34
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_34 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_34
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_34 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_34
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_34 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_34
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_34 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_3 = obj;
            lv_obj_set_pos(obj, 202, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_35
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_35 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_35
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_35 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_35
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_35 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_35
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_35 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_4 = obj;
            lv_obj_set_pos(obj, 302, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_36
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_36 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_36
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_36 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_36
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_36 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_36
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_36 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_5 = obj;
            lv_obj_set_pos(obj, 402, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_37
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_37 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_37
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_37 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_37
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_37 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_37
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_37 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_6 = obj;
            lv_obj_set_pos(obj, 501, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_38
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_38 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_38
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_38 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_38
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_38 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_38
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_38 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_7 = obj;
            lv_obj_set_pos(obj, 601, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_39
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_39 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_39
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_39 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_39
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_39 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_39
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_39 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_4_8
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_4_8 = obj;
            lv_obj_set_pos(obj, 702, 309);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_40
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_40 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_40
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_40 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_40
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_40 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_40
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_40 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_1 = obj;
            lv_obj_set_pos(obj, 2, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_41
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_41 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_41
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_41 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_41
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_41 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_41
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_41 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_2 = obj;
            lv_obj_set_pos(obj, 102, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_42
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_42 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_42
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_42 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_42
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_42 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_42
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_42 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_3
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_3 = obj;
            lv_obj_set_pos(obj, 202, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_43
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_43 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_43
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_43 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_43
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_43 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_43
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_43 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_4
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_4 = obj;
            lv_obj_set_pos(obj, 302, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_44
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_44 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_44
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_44 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_44
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_44 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_44
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_44 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_5
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_5 = obj;
            lv_obj_set_pos(obj, 402, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_45
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_45 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_45
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_45 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_45
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_45 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_45
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_45 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_6
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_6 = obj;
            lv_obj_set_pos(obj, 502, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_46
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_46 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_46
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_46 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_46
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_46 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_46
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_46 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_7
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_7 = obj;
            lv_obj_set_pos(obj, 602, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_47
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_47 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_47
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_47 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_47
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_47 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_47
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_47 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // container_forecast_5_8
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_forecast_5_8 = obj;
            lv_obj_set_pos(obj, 702, 402);
            lv_obj_set_size(obj, 97, 68);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x8d1313), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // container_time_48
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_time_48 = obj;
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, 90, 20);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00:00");
                }
                {
                    // container_tempersture_48
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_tempersture_48 = obj;
                    lv_obj_set_pos(obj, 46, 19);
                    lv_obj_set_size(obj, 45, 20);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "00/00");
                }
                {
                    // i_t2_48
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.i_t2_48 = obj;
                    lv_obj_set_pos(obj, 0, 23);
                    lv_obj_set_size(obj, 32, 32);
                    lv_image_set_src(obj, &img_1_t2_1);
                }
                {
                    // container_pressure_48
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.container_pressure_48 = obj;
                    lv_obj_set_pos(obj, 32, 39);
                    lv_obj_set_size(obj, 59, 19);
                    lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "000mm");
                }
            }
        }
        {
            // text_label_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.text_label_1 = obj;
            lv_obj_set_pos(obj, 362, 9);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Text");
        }
        {
            // text_label_2
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.text_label_2 = obj;
            lv_obj_set_pos(obj, 362, 103);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Text");
        }
        {
            // text_label_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.text_label_3 = obj;
            lv_obj_set_pos(obj, 362, 197);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Text");
        }
        {
            // text_label_4
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.text_label_4 = obj;
            lv_obj_set_pos(obj, 362, 289);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Text");
        }
        {
            // text_label_5
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.text_label_5 = obj;
            lv_obj_set_pos(obj, 362, 381);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_monomakh, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Text");
        }
    }
    
    eez_flow_delete_screen_on_unload(SCREEN_ID_SCREEN_FORECAST - 1);
    
    tick_screen_screen_forecast();
}

void delete_screen_screen_forecast() {
    lv_obj_delete(objects.screen_forecast);
    objects.screen_forecast = 0;
    objects.container_forecast_1_1 = 0;
    objects.container_time_9 = 0;
    objects.container_tempersture_9 = 0;
    objects.i_t2_9 = 0;
    objects.container_pressure_9 = 0;
    objects.container_forecast_1_2 = 0;
    objects.container_time_10 = 0;
    objects.container_tempersture_10 = 0;
    objects.i_t2_10 = 0;
    objects.container_pressure_10 = 0;
    objects.container_forecast_1_3 = 0;
    objects.container_time_11 = 0;
    objects.container_tempersture_11 = 0;
    objects.i_t2_11 = 0;
    objects.container_pressure_11 = 0;
    objects.container_forecast_1_4 = 0;
    objects.container_time_12 = 0;
    objects.container_tempersture_12 = 0;
    objects.i_t2_12 = 0;
    objects.container_pressure_12 = 0;
    objects.container_forecast_1_5 = 0;
    objects.container_time_13 = 0;
    objects.container_tempersture_13 = 0;
    objects.i_t2_13 = 0;
    objects.container_pressure_13 = 0;
    objects.container_forecast_1_6 = 0;
    objects.container_time_14 = 0;
    objects.container_tempersture_14 = 0;
    objects.i_t2_14 = 0;
    objects.container_pressure_14 = 0;
    objects.container_forecast_1_7 = 0;
    objects.container_time_15 = 0;
    objects.container_tempersture_15 = 0;
    objects.i_t2_15 = 0;
    objects.container_pressure_15 = 0;
    objects.container_forecast_1_8 = 0;
    objects.container_time_16 = 0;
    objects.container_tempersture_16 = 0;
    objects.i_t2_16 = 0;
    objects.container_pressure_16 = 0;
    objects.container_forecast_2_1 = 0;
    objects.container_time_17 = 0;
    objects.container_tempersture_17 = 0;
    objects.i_t2_17 = 0;
    objects.container_pressure_17 = 0;
    objects.container_forecast_2_2 = 0;
    objects.container_time_18 = 0;
    objects.container_tempersture_18 = 0;
    objects.i_t2_18 = 0;
    objects.container_pressure_18 = 0;
    objects.container_forecast_2_3 = 0;
    objects.container_time_19 = 0;
    objects.container_tempersture_19 = 0;
    objects.i_t2_19 = 0;
    objects.container_pressure_19 = 0;
    objects.container_forecast_2_4 = 0;
    objects.container_time_20 = 0;
    objects.container_tempersture_20 = 0;
    objects.i_t2_20 = 0;
    objects.container_pressure_20 = 0;
    objects.container_forecast_2_5 = 0;
    objects.container_time_21 = 0;
    objects.container_tempersture_21 = 0;
    objects.i_t2_21 = 0;
    objects.container_pressure_21 = 0;
    objects.container_forecast_2_6 = 0;
    objects.container_time_22 = 0;
    objects.container_tempersture_22 = 0;
    objects.i_t2_22 = 0;
    objects.container_pressure_22 = 0;
    objects.container_forecast_2_7 = 0;
    objects.container_time_23 = 0;
    objects.container_tempersture_23 = 0;
    objects.i_t2_23 = 0;
    objects.container_pressure_23 = 0;
    objects.container_forecast_2_8 = 0;
    objects.container_time_24 = 0;
    objects.container_tempersture_24 = 0;
    objects.i_t2_24 = 0;
    objects.container_pressure_24 = 0;
    objects.container_forecast_3_1 = 0;
    objects.container_time_25 = 0;
    objects.container_tempersture_25 = 0;
    objects.i_t2_25 = 0;
    objects.container_pressure_25 = 0;
    objects.container_forecast_3_2 = 0;
    objects.container_time_26 = 0;
    objects.container_tempersture_26 = 0;
    objects.i_t2_26 = 0;
    objects.container_pressure_26 = 0;
    objects.container_forecast_3_3 = 0;
    objects.container_time_27 = 0;
    objects.container_tempersture_27 = 0;
    objects.i_t2_27 = 0;
    objects.container_pressure_27 = 0;
    objects.container_forecast_3_4 = 0;
    objects.container_time_28 = 0;
    objects.container_tempersture_28 = 0;
    objects.i_t2_28 = 0;
    objects.container_pressure_28 = 0;
    objects.container_forecast_3_5 = 0;
    objects.container_time_29 = 0;
    objects.container_tempersture_29 = 0;
    objects.i_t2_29 = 0;
    objects.container_pressure_29 = 0;
    objects.container_forecast_3_6 = 0;
    objects.container_time_30 = 0;
    objects.container_tempersture_30 = 0;
    objects.i_t2_30 = 0;
    objects.container_pressure_30 = 0;
    objects.container_forecast_3_7 = 0;
    objects.container_time_31 = 0;
    objects.container_tempersture_31 = 0;
    objects.i_t2_31 = 0;
    objects.container_pressure_31 = 0;
    objects.container_forecast_3_8 = 0;
    objects.container_time_32 = 0;
    objects.container_tempersture_32 = 0;
    objects.i_t2_32 = 0;
    objects.container_pressure_32 = 0;
    objects.container_forecast_4_1 = 0;
    objects.container_time_33 = 0;
    objects.container_tempersture_33 = 0;
    objects.i_t2_33 = 0;
    objects.container_pressure_33 = 0;
    objects.container_forecast_4_2 = 0;
    objects.container_time_34 = 0;
    objects.container_tempersture_34 = 0;
    objects.i_t2_34 = 0;
    objects.container_pressure_34 = 0;
    objects.container_forecast_4_3 = 0;
    objects.container_time_35 = 0;
    objects.container_tempersture_35 = 0;
    objects.i_t2_35 = 0;
    objects.container_pressure_35 = 0;
    objects.container_forecast_4_4 = 0;
    objects.container_time_36 = 0;
    objects.container_tempersture_36 = 0;
    objects.i_t2_36 = 0;
    objects.container_pressure_36 = 0;
    objects.container_forecast_4_5 = 0;
    objects.container_time_37 = 0;
    objects.container_tempersture_37 = 0;
    objects.i_t2_37 = 0;
    objects.container_pressure_37 = 0;
    objects.container_forecast_4_6 = 0;
    objects.container_time_38 = 0;
    objects.container_tempersture_38 = 0;
    objects.i_t2_38 = 0;
    objects.container_pressure_38 = 0;
    objects.container_forecast_4_7 = 0;
    objects.container_time_39 = 0;
    objects.container_tempersture_39 = 0;
    objects.i_t2_39 = 0;
    objects.container_pressure_39 = 0;
    objects.container_forecast_4_8 = 0;
    objects.container_time_40 = 0;
    objects.container_tempersture_40 = 0;
    objects.i_t2_40 = 0;
    objects.container_pressure_40 = 0;
    objects.container_forecast_5_1 = 0;
    objects.container_time_41 = 0;
    objects.container_tempersture_41 = 0;
    objects.i_t2_41 = 0;
    objects.container_pressure_41 = 0;
    objects.container_forecast_5_2 = 0;
    objects.container_time_42 = 0;
    objects.container_tempersture_42 = 0;
    objects.i_t2_42 = 0;
    objects.container_pressure_42 = 0;
    objects.container_forecast_5_3 = 0;
    objects.container_time_43 = 0;
    objects.container_tempersture_43 = 0;
    objects.i_t2_43 = 0;
    objects.container_pressure_43 = 0;
    objects.container_forecast_5_4 = 0;
    objects.container_time_44 = 0;
    objects.container_tempersture_44 = 0;
    objects.i_t2_44 = 0;
    objects.container_pressure_44 = 0;
    objects.container_forecast_5_5 = 0;
    objects.container_time_45 = 0;
    objects.container_tempersture_45 = 0;
    objects.i_t2_45 = 0;
    objects.container_pressure_45 = 0;
    objects.container_forecast_5_6 = 0;
    objects.container_time_46 = 0;
    objects.container_tempersture_46 = 0;
    objects.i_t2_46 = 0;
    objects.container_pressure_46 = 0;
    objects.container_forecast_5_7 = 0;
    objects.container_time_47 = 0;
    objects.container_tempersture_47 = 0;
    objects.i_t2_47 = 0;
    objects.container_pressure_47 = 0;
    objects.container_forecast_5_8 = 0;
    objects.container_time_48 = 0;
    objects.container_tempersture_48 = 0;
    objects.i_t2_48 = 0;
    objects.container_pressure_48 = 0;
    objects.text_label_1 = 0;
    objects.text_label_2 = 0;
    objects.text_label_3 = 0;
    objects.text_label_4 = 0;
    objects.text_label_5 = 0;
    deletePageFlowState(3);
}

void tick_screen_screen_forecast() {
    void *flowState = getFlowState(0, 3);
    (void)flowState;
}

typedef void (*create_screen_func_t)();
create_screen_func_t create_screen_funcs[] = {
    create_screen_main,
    create_screen_screen_setting,
    create_screen_screen_chart,
    create_screen_screen_forecast,
};
void create_screen(int screen_index) {
    create_screen_funcs[screen_index]();
}
void create_screen_by_id(enum ScreensEnum screenId) {
    create_screen_funcs[screenId - 1]();
}

typedef void (*delete_screen_func_t)();
delete_screen_func_t delete_screen_funcs[] = {
    delete_screen_main,
    delete_screen_screen_setting,
    delete_screen_screen_chart,
    delete_screen_screen_forecast,
};
void delete_screen(int screen_index) {
    delete_screen_funcs[screen_index]();
}
void delete_screen_by_id(enum ScreensEnum screenId) {
    delete_screen_funcs[screenId - 1]();
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
    tick_screen_screen_setting,
    tick_screen_screen_chart,
    tick_screen_screen_forecast,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 4) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
    { "Monomakh", &ui_font_monomakh },
    { "LibreBaskerville", &ui_font_libre_baskerville },
    { "m1", &ui_font_m1 },
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
//
//

void create_screens() {
    
    eez_flow_init_fonts(fonts, sizeof(fonts) / sizeof(ext_font_desc_t));

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    eez_flow_init_screen_names(screen_names, sizeof(screen_names) / sizeof(const char *));
    eez_flow_init_object_names(object_names, sizeof(object_names) / sizeof(const char *));
    
    eez_flow_set_create_screen_func(create_screen);
    eez_flow_set_delete_screen_func(delete_screen);
    
    // Create screens
    create_screen_main();
}
