#pragma once
#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Инициализация (пока пустая, оставлена для будущих подключений к Wi-Fi)
void wifi_init(void);

// ===== Экшены, на которые уже завязаны события в EEZ =====
// Кнопка "Scan Wi-Fi"
void action_scan_wifi(lv_event_t *e);

// Кнопка "Exit" (закрыть окно настроек/сканера)
void action_exit_setting(lv_event_t *e);

#ifdef __cplusplus
}
#endif
