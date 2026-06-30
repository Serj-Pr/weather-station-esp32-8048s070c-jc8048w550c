
// ===============================
// File: eeprom_cfg.cpp (версия без CRC)
// ===============================
#include "eeprom_cfg.h"                                        // подключаем заголовок модуля
#include <cstring>                                              // std::memcmp, std::snprintf
#include <cstdio>    // на некоторых toolchain нужен для printf/snprintf
// --- Внешние геттеры/сеттеры EEZ‑переменных (прототипы) ---
// Объявления соответствуют тому, как их генерирует EEZ Studio.
extern "C" const char* get_var_ssid();
extern "C" const char* get_var_ssid_first();
extern "C" const char* get_var_ssid_second();
extern "C" const char* get_var_ssid2();
extern "C" const char* get_var_password();
extern "C" const char* get_var_password_first();
extern "C" const char* get_var_password_second();
extern "C" const char* get_var_password2();
extern "C" const char* get_var_lat();
extern "C" const char* get_var_lon();
extern "C" const char* get_var_apikey();
extern "C" const char* get_var_server();
extern "C" const char* get_var_ntp_server();
extern "C" const char* get_var_city();
extern "C" const char* get_var_country();
extern "C" const char* get_var_timezone();
extern "C" const char* get_var_owm_api_version();

extern "C" void set_var_ssid(const char* v);
extern "C" void set_var_ssid2(const char* v);
extern "C" void set_var_password(const char* v);
extern "C" void set_var_password2(const char* v);
extern "C" void set_var_lat(const char* v);
extern "C" void set_var_lon(const char* v);
extern "C" void set_var_apikey(const char* v);
extern "C" void set_var_server(const char* v);
extern "C" void set_var_ntp_server(const char* v);
extern "C" void set_var_city(const char* v);
extern "C" void set_var_country(const char* v);
extern "C" void set_var_timezone(const char* v);
extern "C" void set_var_owm_api_version(const char* v);

// --- Локальный флаг: инициализирована ли EEPROM.begin(...) ---
static bool s_eeprom_inited = false;                            // защищает от повторных begin()

// --- Перенос: EEZ‑переменные → структура ---
static void cfg_from_vars(eeprom_config_t &c) {                 // заполняем поля структуры строками из переменных
  std::snprintf(c.ssid,            sizeof(c.ssid),            "%s", get_var_ssid_first());
  std::snprintf(c.ssid2,           sizeof(c.ssid2),           "%s", get_var_ssid_second());
  std::snprintf(c.password,        sizeof(c.password),        "%s", get_var_password_first());
  std::snprintf(c.password2,       sizeof(c.password2),       "%s", get_var_password_second());
  std::snprintf(c.lat,             sizeof(c.lat),             "%s", get_var_lat());
  std::snprintf(c.lon,             sizeof(c.lon),             "%s", get_var_lon());
  std::snprintf(c.apikey,          sizeof(c.apikey),          "%s", get_var_apikey());
  std::snprintf(c.server,          sizeof(c.server),          "%s", get_var_server());
  std::snprintf(c.ntp_server,      sizeof(c.ntp_server),      "%s", get_var_ntp_server());
  std::snprintf(c.city,            sizeof(c.city),            "%s", get_var_city());
  std::snprintf(c.country,         sizeof(c.country),         "%s", get_var_country());
  std::snprintf(c.timezone,        sizeof(c.timezone),        "%s", get_var_timezone());
  std::snprintf(c.owm_api_version, sizeof(c.owm_api_version), "%s", get_var_owm_api_version());
}

// --- Перенос: структура → EEZ‑переменные ---
static void cfg_to_vars(const eeprom_config_t &c) {             // рассылаем строки в переменные UI/логики
  set_var_ssid(c.ssid);
  set_var_ssid2(c.ssid2);
  set_var_password(c.password);
  set_var_password2(c.password2);
  set_var_lat(c.lat);
  set_var_lon(c.lon);
  set_var_apikey(c.apikey);
  set_var_server(c.server);
  set_var_ntp_server(c.ntp_server);
  set_var_city(c.city);
  set_var_country(c.country);
  set_var_timezone(c.timezone);
  set_var_owm_api_version(c.owm_api_version);
}

// ---- Реализация публичного API ----

bool eeprom_init() {                                            // однократная инициализация EEPROM
  if (s_eeprom_inited) return true;                             // уже инициализировано — успех
  s_eeprom_inited = EEPROM.begin(EEPROM_CFG_SIZE);              // открываем EEPROM с заданным объёмом
  return s_eeprom_inited;                                       // возвращаем результат begin()
}

bool eeprom_read_raw(eeprom_config_t &out) {                    // низкоуровневое чтение
  if (!eeprom_init()) return false;                             // гарантируем, что begin() выполнен
  EEPROM.get(EEPROM_CFG_ADDR, out);                             // считываем блок структуры из EEPROM
  return true;                                                  // сигнализируем вызывающему — прочитано
}

bool eeprom_write_raw(const eeprom_config_t &in) {              // низкоуровневая запись с оптимизацией износа
  if (!eeprom_init()) return false;                             // проверяем инициализацию

  eeprom_config_t old{};                                        // буфер под текущие данные в EEPROM
  EEPROM.get(EEPROM_CFG_ADDR, old);                             // читаем старое содержимое
  if (std::memcmp(&old, &in, sizeof(in)) == 0) {                // если полностью совпадает
    return true;                                                // запись не требуется — экономим ресурс flash
  }

  EEPROM.put(EEPROM_CFG_ADDR, in);                              // пишем новый блок
  return EEPROM.commit();                                       // коммитим (true/false)
}

// ЧИТАЕМ И ПРИМЕНЯЕМ. НИЧЕГО НЕ ЗАПИСЫВАЕМ ПРИ ОТСУТСТВИИ БЛОКА.
bool eeprom_load_and_apply() {
  eeprom_config_t tmp{};                                        // локальный приёмник
  if (!eeprom_read_raw(tmp)) {
    Serial.println("[EEPROM] begin() failed");
    return false;                                               // EEPROM не инициализирован
  }

  // Проверка валидности блока (MAGIC + VERSION)
  if (tmp.magic != EEPROM_CFG_MAGIC || tmp.version != EEPROM_CFG_VERSION) {
    Serial.println("[EEPROM] no valid config -> using defaults from vars.cpp");
    return false;                                               // оставляем дефолты из vars.cpp
  }

  // Валидный блок → разложить в переменные
  cfg_to_vars(tmp);
  Serial.printf("[EEPROM] loaded OK (v0x%04X)\n", tmp.version);
  return true;
}






 bool eeprom_save_current() {                                    // сбор из переменных и сохранение
  eeprom_config_t tmp{};                                        // создаём пустую структуру
  tmp.magic    = EEPROM_CFG_MAGIC;                              // ставим корректный MAGIC
  tmp.version  = EEPROM_CFG_VERSION;                            // и актуальную VERSION
  tmp.reserved = 0;                                             // резерв оставляем нулём

  cfg_from_vars(tmp);                                           // наполняем из переменных EEZ

  return eeprom_write_raw(tmp);                                 // низкоуровневая запись + commit
}

void eeprom_invalidate_and_restart() {                          // сделать блок невалидным и рестарт
  if (!eeprom_init()) return;                                   // без begin() не работаем

  eeprom_config_t tmp{};                                        // берём текущий блок (или нули)
  EEPROM.get(EEPROM_CFG_ADDR, tmp);                             // читаем, что лежит по адресу
  tmp.magic   = 0;                                              // сбрасываем MAGIC — загрузка его не примет
  tmp.version = 0;                                              // и версию на 0 для надёжности
  EEPROM.put(EEPROM_CFG_ADDR, tmp);                             // пишем обратно
  EEPROM.commit();                                              // фиксируем запись

  ESP.restart();                                                // программно перезапускаем MCU
} 


// ===============================
// APPENDIX: Компактные размеры под vars.cpp
// ===============================
// В этом проекте буферы переменных заданы компактно в vars.cpp (SSID_LEN=16, PASS_LEN=16, ...).
// Чтобы EEPROM-структура точно соответствовала этим размерам и не тратить память впустую,
// используем следующую версию структуры с идентичными длинами полей и повышением версии формата.
// ВАЖНО: увеличьте EEPROM_CFG_VERSION до 0x0003 (или выше), т.к. формат изменился.
// После первого старта рекомендуем вызвать eeprom_invalidate_and_restart() либо один раз «Сохранить» в настройках.

// Пример обновлённой структуры (замените в eeprom_cfg.h):
/*
#ifndef EEPROM_CFG_VERSION
#define EEPROM_CFG_VERSION 0x0003
#endif

typedef struct __attribute__((packed)) {
  uint32_t magic;            // (4)
  uint16_t version;          // (2)
  uint16_t reserved;         // (2)
  char ssid[16];             // как SSID_LEN в vars.cpp
  char password[16];         // PASS_LEN
  char lat[16];              // COORD_LEN
  char lon[16];              // COORD_LEN
  char apikey[40];           // APIKEY_LEN
  char server[24];           // SERVER_LEN
  char ntp_server[24];       // NTP_LEN
  char city[24];             // CITY_LEN
  char country[8];           // COUNTRY_LEN
  char timezone[8];          // TZ_LEN
  char owm_api_version[16];  // API_VER_LEN
} eeprom_config_t;
*/
