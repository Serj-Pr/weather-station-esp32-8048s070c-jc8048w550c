// ===============================
// File: eeprom_cfg.h (версия без CRC)
// ===============================
#pragma once                                                     // защита от повторного включения заголовка
#include <Arduino.h>                                             // базовые типы Arduino (uint8_t и т.п.)
#include <EEPROM.h>                                              // Arduino EEPROM API

/**
 * @file eeprom_cfg.h
 * @brief Публичный интерфейс модуля EEPROM (без CRC): хранение/загрузка настроек.
 *
 * Минимальная, но надёжная проверка: MAGIC + VERSION.
 * CRC исключён по твоему запросу, чтобы упростить сборку и исключить зависимость.
 *
 * Использование:
 *   1) В setup():  eeprom_init(); eeprom_load_and_apply();
 *   2) При нажатии "Save":  eeprom_save_current();
 *   3) Для сброса к дефолтам: eeprom_invalidate_and_restart();
 */

// ---- Конфигурационные константы модуля ----
#ifndef EEPROM_CFG_VERSION
#define EEPROM_CFG_VERSION 0x0004                               // версия формата хранимой структуры (увеличивать при её изменении)
#endif

#ifndef EEPROM_CFG_SIZE
#define EEPROM_CFG_SIZE    4096                                 // общий размер, передаваемый в EEPROM.begin...
#endif

#ifndef EEPROM_CFG_ADDR
#define EEPROM_CFG_ADDR    0                                     // адрес начала блока конфигурации в EEPROM
#endif

// Магическое число для простой и быстрой валидации блока (защита от мусора)
#ifndef EEPROM_CFG_MAGIC
#define EEPROM_CFG_MAGIC   0x4D504545u                          // 'E''E''P''M' в виде 32-битного числа
#endif

#ifdef __cplusplus
extern "C" {
#endif

// ---- Плотная структура конфигурации (без поля CRC) ----
// Важно: порядок и размеры полей образуют бинарный формат в EEPROM.
// При изменении полей обязательно инкрементируйте EEPROM_CFG_VERSION.

typedef struct __attribute__((packed)) {
  uint32_t magic;                                               // (4) магическое число для проверки корректности
  uint16_t version;                                             // (2) версия формата
  uint16_t reserved;                                            // (2) выравнивание/резерв (на будущее)

  char ssid[16];                                                // SSID Wi‑Fi            (как в vars.cpp: 16)
  char ssid2[16];                                               // запасной SSID         (как в vars.cpp: 16)
  char password[16];                                            // пароль Wi‑Fi          (16)
  char password2[16];                                           // пароль для запасного SSID
  char lat[16];                                                 // широта                (16)
  char lon[16];                                                 // долгота               (16)
  char apikey[40];                                              // API-ключ OWM          (40)
  char server[24];                                              // базовый сервер        (24)
  char ntp_server[24];                                          // NTP сервер            (24)
  char city[24];                                                // город                 (24)
  char country[8];                                              // страна                (8)
  char timezone[8];                                             // таймзона (текстом)    (8)
  char owm_api_version[16];                                     // "2.5" | "3.0" | "open_meteo" (16)
} eeprom_config_t;

// ---- Публичный API ----

/**
 * @brief Однократная инициализация EEPROM.
 * @return true — инициализация успешна; false — ошибка.
 */
bool eeprom_init();

/**
 * @brief Читает структуру из EEPROM, проверяет MAGIC/версию и применяет к переменным EEZ.
 * @return true — данные валидны и применены; false — некорректно или отсутствуют.
 */
bool eeprom_load_and_apply();

/**
 * @brief Собирает структуру из переменных EEZ и записывает её в EEPROM (с commit).
 * @return true — успешно сохранено (или данные совпадают и запись пропущена); false — ошибка.
 */
bool eeprom_save_current();

/**
 * @brief Помечает блок как невалидный и программно перезапускает MCU.
 */
void eeprom_invalidate_and_restart();

/**
 * @brief Низкоуровневое чтение блока конфигурации без проверок.
 * @param out Приёмник данных.
 * @return true — прочитано; false — ошибка begin.
 */
bool eeprom_read_raw(eeprom_config_t &out);

/**
 * @brief Низкоуровневая запись блока конфигурации с оптимизацией износа (commit внутри).
 * @param in Источник данных.
 * @return true — успешно; false — ошибка begin/commit.
 */
bool eeprom_write_raw(const eeprom_config_t &in);

#ifdef __cplusplus
} // extern "C"
#endif

