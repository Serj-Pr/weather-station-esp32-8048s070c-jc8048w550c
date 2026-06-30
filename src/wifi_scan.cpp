#include "wifi_scan.h"

// ==== базовые инклюды (как у тебя было) ====
#include <string.h>          // строки C
#include <Arduino.h>         // Arduino API
#include <WiFi.h>            // стек Wi-Fi ESP32
#include <vector>            // буфер результатов
#include <algorithm>         // sort
#include <stdlib.h>          // malloc/free
#include "lvgl.h"
#include "ui/ui.h"           // extern objects_t objects; (EEZ)
#include "ui/screens.h"      // сгенерённые экраны (EEZ)
#include "vars.h"           // get_var_* / set_var_* для слотов Wi-Fi

// -------------------- Глобальное состояние сканера (локальное для модуля) --------------------
static volatile bool       g_cancelRequested = false;  // просили не публиковать результаты
static TaskHandle_t        g_scanTask        = nullptr;
static volatile bool       g_scanBusy        = false;  // скан активен → блокируем повторный старт
static volatile bool       g_scanReady       = false;  // результаты готовы к показу
static std::vector<String> g_results;                  // строки "SSID (-67) *"
static lv_obj_t*           g_scanModal       = nullptr; // модалка
static lv_timer_t*         g_pollTimer       = nullptr; // таймер-поллер готовности

// ============================================================================
//                  УНИВЕРСАЛЬНАЯ ЗАЧИСТКА
// ============================================================================
static void free_modal_user_data_if_any() {
  if (!g_scanModal) return;
  uint32_t n = lv_obj_get_child_cnt(g_scanModal);
  for (uint32_t i = 0; i < n; ++i) {
    lv_obj_t* ch = lv_obj_get_child(g_scanModal, i);
    uint32_t m = lv_obj_get_child_cnt(ch);
    for (uint32_t j = 0; j < m; ++j) {
      lv_obj_t* item = lv_obj_get_child(ch, j);
      void* ud = lv_obj_get_user_data(item);
      if (ud) { free(ud); lv_obj_set_user_data(item, nullptr); } // освобождаем копию SSID
    }
  }
}

// Полная зачистка: закрыть модалку, удалить таймер, очистить результаты, разрешить новый старт
static void scanner_dispose(bool cancelScan, bool clearResults) {
  if (cancelScan) g_cancelRequested = true;

  free_modal_user_data_if_any();

  if (g_scanModal) { lv_obj_del(g_scanModal); g_scanModal = nullptr; }

  if (g_pollTimer) { lv_timer_del(g_pollTimer); g_pollTimer = nullptr; }

  g_scanReady = false;
  if (clearResults) {
    g_results.clear();
    g_results.shrink_to_fit();
  }
  g_scanBusy = false; // ВАЖНО: разрешаем новый старт только здесь
}

// ============================================================================
//                Модалки (как в твоём коде, 1:1 по поведению)
// ============================================================================
static void close_scan_modal(lv_event_t* e = nullptr) {
  LV_UNUSED(e);
  scanner_dispose(/*cancelScan=*/true, /*clearResults=*/true);
}

// "Scanning…" модалка
static void show_info_modal(const char* text) {
  if (g_scanModal) { lv_obj_del(g_scanModal); g_scanModal = nullptr; }

  lv_obj_t* scr = lv_scr_act();
  g_scanModal = lv_obj_create(scr);
  lv_obj_set_style_bg_opa(g_scanModal, LV_OPA_80, 0);
  lv_obj_set_style_bg_color(g_scanModal, lv_color_black(), 0);
  lv_obj_set_style_pad_all(g_scanModal, 14, 0);
  lv_obj_set_size(g_scanModal, lv_pct(80), lv_pct(60));
  lv_obj_center(g_scanModal);

  lv_obj_t* title = lv_label_create(g_scanModal);
  lv_label_set_text(title, text);
  lv_obj_center(title);

  lv_obj_t* close = lv_btn_create(g_scanModal);
  lv_obj_align(close, LV_ALIGN_BOTTOM_MID, 0, -6);
  lv_obj_t* labc = lv_label_create(close);
  lv_label_set_text(labc, "Close");
  lv_obj_center(labc);
  lv_obj_add_event_cb(close, close_scan_modal, LV_EVENT_CLICKED, nullptr);
}

// Модалка со списком результатов
static void show_results_modal() {
  if (g_scanModal) { lv_obj_del(g_scanModal); g_scanModal = nullptr; }

  lv_obj_t* scr = lv_scr_act();
  g_scanModal = lv_obj_create(scr);
  lv_obj_set_style_bg_opa(g_scanModal, LV_OPA_80, 0);
  lv_obj_set_style_bg_color(g_scanModal, lv_color_black(), 0);
  lv_obj_set_style_pad_all(g_scanModal, 12, 0);
  lv_obj_set_size(g_scanModal, lv_pct(90), lv_pct(80));
  lv_obj_center(g_scanModal);

  lv_obj_t* title = lv_label_create(g_scanModal);
  lv_label_set_text(title, "Wi-Fi networks");
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 6);

  lv_obj_t* cont = lv_obj_create(g_scanModal);
  lv_obj_set_size(cont, lv_pct(100), lv_pct(70));
  lv_obj_align(cont, LV_ALIGN_CENTER, 0, 8);
  lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_scroll_dir(cont, LV_DIR_VER);
  lv_obj_set_style_pad_row(cont, 6, 0);
  lv_obj_set_style_pad_all(cont, 8, 0);

  if (g_results.empty()) {
    lv_obj_t* lab = lv_label_create(cont);
    lv_label_set_text(lab, "No networks found");
  } else {
    for (const auto& line : g_results) {
      String cleanSsid = line;
      int cut = cleanSsid.indexOf(" (");
      if (cut > 0) cleanSsid = cleanSsid.substring(0, cut);

      lv_obj_t* btn = lv_btn_create(cont);
      lv_obj_set_width(btn, lv_pct(100));
      lv_obj_t* lab = lv_label_create(btn);
      lv_label_set_text(lab, line.c_str());
      lv_obj_center(lab);

      char* ud = (char*)malloc(cleanSsid.length() + 1);
      if (ud) {
        memcpy(ud, cleanSsid.c_str(), cleanSsid.length() + 1);
        lv_obj_set_user_data(btn, ud);
      }

      lv_obj_add_event_cb(btn, [](lv_event_t* e2){
        if (lv_event_get_code(e2) != LV_EVENT_CLICKED) return;
        lv_obj_t* b = (lv_obj_t*)lv_event_get_target(e2);
        char* ud = (char*)lv_obj_get_user_data(b);
        const char* ssid = ud ? ud : "";

        uint16_t slot = 0;
        if (objects.s_sample_ssid && lv_obj_is_valid(objects.s_sample_ssid)) {
          slot = lv_dropdown_get_selected(objects.s_sample_ssid);
        }

        if (objects.wifi_ssid && lv_obj_is_valid(objects.wifi_ssid)) {
          lv_textarea_set_text(objects.wifi_ssid, ssid);
        }
        if (objects.wifi_password && lv_obj_is_valid(objects.wifi_password)) {
          lv_textarea_set_text(objects.wifi_password, "");
        }

        if (slot == 1) {
          set_var_ssid2(ssid);
          set_var_password2("");
        } else {
          set_var_ssid(ssid);
          set_var_password("");
        }

        if (ud) { free(ud); lv_obj_set_user_data(b, nullptr); }
        close_scan_modal(); // ← полная зачистка всего UI/флагов/буферов
      }, LV_EVENT_CLICKED, nullptr);
    }
  }

  // Сразу освобождаем память под результаты — LVGL сделал копии текста
  g_results.clear();
  g_results.shrink_to_fit();

  lv_obj_t* close = lv_btn_create(g_scanModal);
  lv_obj_align(close, LV_ALIGN_BOTTOM_MID, 0, -6);
  lv_obj_t* labc = lv_label_create(close);
  lv_label_set_text(labc, "Close");
  lv_obj_center(labc);
  lv_obj_add_event_cb(close, close_scan_modal, LV_EVENT_CLICKED, nullptr);
}

// ============================================================================
//                Фоновой скан (никаких вызовов LVGL тут!)
// ============================================================================
static void scan_task(void*) {
  Serial.println("[SCAN] fast task start");

  // Отключаемся от текущей точки, как и просил
  if (WiFi.status() == WL_CONNECTED) {
    WiFi.disconnect(true);                        // очистить и разорвать
    vTaskDelay(pdMS_TO_TICKS(150));
  }

  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.disconnect(true);
  vTaskDelay(pdMS_TO_TICKS(150));

  const bool     SHOW_HIDDEN  = false;
  const bool     PASSIVE      = false;
  const uint32_t MS_PER_CHAN  = 140;

  int n = WiFi.scanNetworks(/*async=*/false, /*show_hidden=*/SHOW_HIDDEN,
                            /*passive=*/PASSIVE, /*max_ms_per_chan=*/MS_PER_CHAN);
  Serial.printf("[SCAN] fast found=%d\n", n);

  std::vector<String> tmp;
  tmp.reserve(n > 0 ? n : 0);

  for (int i = 0; i < n; ++i) {
    String ssid = WiFi.SSID(i);
    if (!ssid.length()) continue;
    int  rssi = WiFi.RSSI(i);
    bool sec  = WiFi.encryptionType(i) != WIFI_AUTH_OPEN;
    tmp.push_back(ssid + " (" + String(rssi) + ")" + (sec ? " *" : ""));
  }
  WiFi.scanDelete();

  auto getRssi = [](const String& s)->int{
    int l = s.lastIndexOf('('), r = s.lastIndexOf(')');
    if (l < 0 || r < 0 || r <= l + 1) return -999;
    return s.substring(l+1, r).toInt();
  };
  std::sort(tmp.begin(), tmp.end(),
            [&](const String& a, const String& b){ return getRssi(a) > getRssi(b); });

  g_results.swap(tmp);

  const bool canceled = g_cancelRequested;
  g_cancelRequested = false;

  if (!canceled) {
    g_scanReady = true;
  } else {
    g_results.clear();
    g_results.shrink_to_fit();
  }

  Serial.printf("[SCAN] fast done: %u (canceled=%d)\n",
                (unsigned)g_results.size(), (int)canceled);
  vTaskDelete(nullptr);
}

// ============================================================================
//                Поллер готовности (один показ → удаляемся)
// ============================================================================
static void poll_timer_cb(lv_timer_t *t) {
  if (!t) return;
  if (!g_scanReady) return;

  g_scanReady = false;
  show_results_modal();   // построим список и тут же очистим g_results

  lv_timer_del(t);
  g_pollTimer = nullptr;

  Serial.println("[UI] results shown");
}

// ============================================================================
//                Публичные экшены (EEZ вызывает их напрямую)
// ============================================================================
extern "C" void action_scan_wifi(lv_event_t* e) {
  if (e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_CLICKED && code != LV_EVENT_PRESSED) return;
  }

  // Форс-очистка старого состояния
  g_cancelRequested = true;
  if (g_pollTimer) { lv_timer_del(g_pollTimer); g_pollTimer = nullptr; }
  free_modal_user_data_if_any();
  if (g_scanModal) { lv_obj_del(g_scanModal); g_scanModal = nullptr; }
  g_results.clear(); g_results.shrink_to_fit();
  g_scanReady = false;

  // Новая сессия
  show_info_modal("Scanning…");
  g_scanBusy        = true;
  g_cancelRequested = false;

  // Поллер готовности
  g_pollTimer = lv_timer_create(poll_timer_cb, 100, nullptr);

  // Фоновая задача сканирования (ядро 1)
  xTaskCreatePinnedToCore(scan_task, "wifi_scan_once", 8192, nullptr, 1, &g_scanTask, 1);
}

extern "C" void action_exit_setting(lv_event_t *e) {
  LV_UNUSED(e);
  scanner_dispose(/*cancelScan=*/true, /*clearResults=*/true);
  Serial.println("[EXIT] scanner disposed");
}

// На будущее (подключение восстановим потом)
void wifi_init(void) { /* пока ничего не нужно */ }
