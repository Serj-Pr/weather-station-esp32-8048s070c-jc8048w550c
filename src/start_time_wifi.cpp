/*******************************************************
 * start_time.cpp — модуль времени и NTP-синхронизации
 * -----------------------------------------------------
 * Требования по ТЗ:
 *   • В setup() вызываем start_time_init().
 *   • start_time_init() СРАЗУ делает попытки Wi-Fi (без setAutoReconnect).
 *   • При наличии Wi-Fi — синхронизация NTP по переменным проекта.
 *   • Один LVGL-таймер на 1 сек: тикает счётчиком, обновляет метку времени
 *     при смене минуты, а каждые 60 вызовов — проверка сети и погода.
 *   • Метка objects.time_label — "нет подсоединения", если Wi-Fi не подключён.
 *******************************************************/

#include <Arduino.h>    // ДОЛЖЕН быть первым (требование Arduino: базовые типы/хуки)
#include <WiFi.h>       // Заголовок Wi-Fi стека для ESP32 (Arduino core)
#include <time.h>       // time.h: struct tm, time_t, localtime(), configTime(), getLocalTime()
#include <stdlib.h>     // strtol() — парсинг часовой зоны из текстовой строки
#include "owm_ui_shared.h" // gWeather + общие helper'ы для day/night
#include "ui_daynight_theme.h"
#include "vars.h"       // Твои геттеры проекта: get_var_ssid(), get_var_password(), get_var_ntp_server(), get_var_timezone()
#include "ui/ui.h"      // EEZ-сгенерированные объекты интерфейса: extern objects_t objects;
#include "lvgl.h"       // Заголовок LVGL v9 (таймеры, виджеты, метки)
#include "ui/screens.h" // Экран/виджеты, где лежит objects.time_label
#include "start_time_wifi.h"
#include "ui/eez-flow.h"

extern void update_weather_labels();

static bool s_wifi_connecting = false;
static uint32_t s_wifi_connect_deadline_ms = 0;

static void refresh_daynight_theme()
{
    if (!objects.main)
        return;

    // Используем времена восхода/заката, когда они доступны; если нет — функция
    // сама откатится к коду иконки, так что поведение остаётся безопасным.
    ui_apply_daynight_theme(gWeather.icon,
                            (uint32_t)time(nullptr),
                            gWeather.timezone,
                            gWeather.sunrise,
                            gWeather.sunset,
                            true);
}
// ------------------------------------------------------
// Минимальные обёртки Wi-Fi (по твоему ТЗ): только begin/connected,
// БЕЗ авто-реконнекта и дополнительных состояний.
// ------------------------------------------------------

// extern void wifi_begin();      // (оставлено как напоминание о старом интерфейсе, сейчас реальная реализация ниже)
// extern bool wifi_connected();  // (аналогично; ниже — фактические функции)

/* ==============================
 * Реализация примитивного Wi-Fi
 * ==============================*/

// Выбор лучшей пары SSID/пароль из сохранённых настроек.
// Если указаны оба SSID, пытаемся сканировать доступные сети и подключиться к видимой
// из них с наибольшим уровнем сигнала.
static bool wifi_select_saved_credentials(const char *&out_ssid, const char *&out_password)
{
    const char *ssid1 = get_var_ssid_first();
    const char *pw1   = get_var_password_first();
    const char *ssid2 = get_var_ssid_second();
    const char *pw2   = get_var_password_second();

    const bool has1 = ssid1 && ssid1[0];
    const bool has2 = ssid2 && ssid2[0];
    out_ssid = nullptr;
    out_password = nullptr;

    if (!has1 && !has2)
        return false;

    if (!has2)
    {
        out_ssid = ssid1;
        out_password = pw1;
        return true;
    }

    if (!has1)
    {
        out_ssid = ssid2;
        out_password = pw2;
        return true;
    }

    // Оба SSID заданы. Сканируем сети и выбираем видимую сохранённую сеть с лучшим RSSI.
    int networks = WiFi.scanNetworks(false, true);
    int bestRssi = INT_MIN;
    int bestIdx = -1;

    for (int i = 0; i < networks; ++i)
    {
        String found = WiFi.SSID(i);
        if (found.length() == 0)
            continue;

        if (found == ssid1 || found == ssid2)
        {
            int rssi = WiFi.RSSI(i);
            if (rssi > bestRssi)
            {
                bestRssi = rssi;
                bestIdx = i;
            }
        }
    }

    if (bestIdx >= 0)
    {
        String selected = WiFi.SSID(bestIdx);
        if (selected == ssid1)
        {
            out_ssid = ssid1;
            out_password = pw1;
        }
        else
        {
            out_ssid = ssid2;
            out_password = pw2;
        }
    }
    else
    {
        // Если ни одна из сохранённых сетей не найдена, пробуем первую.
        out_ssid = ssid1;
        out_password = pw1;
    }

    WiFi.scanDelete();
    return true;
}

static bool wifi_is_connecting()
{
    if (!s_wifi_connecting)
        return false;

    uint32_t now = millis();
    if ((int32_t)(now - s_wifi_connect_deadline_ms) >= 0)
    {
        s_wifi_connecting = false;
        return false;
    }

    return true;
}

// wifi_begin() — единственная точка «инициировать подключение».
// НИКАКИХ setAutoReconnect здесь: только явный begin() по текущим SSID/паролю.
void wifi_begin()
{
    WiFi.mode(WIFI_STA);                            // Переводим радиомодуль в режим станции (STA), без AP
    WiFi.disconnect(true);                          // Очистим предыдущие настройки и начнём заново

    const char *ssid = nullptr;
    const char *password = nullptr;
    if (!wifi_select_saved_credentials(ssid, password))
        return;

    s_wifi_connecting = true;
    s_wifi_connect_deadline_ms = millis() + 10000;
    WiFi.begin(ssid, password);                     // Берём параметры выбранной сети
    // WiFi.setAutoReconnect(true);            // НЕ используем — по ТЗ выключено (оставлено закомментированным как референс)
}

// wifi_connected() — быстрый опрос статуса.
// Возвращает true тогда, когда стек считает соединение установленным (WL_CONNECTED).
bool wifi_connected()
{
    bool connected = WiFi.status() == WL_CONNECTED; // WL_CONNECTED означает наличие IP (успешный DHCP)
    if (connected)
    {
        s_wifi_connecting = false;
        s_wifi_connect_deadline_ms = 0;
    }
    return connected;
}

/* ==============================
 * Русские текстовые массивы
 * ==============================*/

// Имена дней недели по C-стандарту: tm_wday = 0..6, где 0 — воскресенье.
// Массив выровнен под эту нумерацию.
static const char *weekdays_ru[] = {
    "воскресенье", "понедельник", "вторник",
    "среда", "четверг", "пятница", "суббота"};

// Имена месяцев по C-стандарту: tm_mon = 0..11, где 0 — январь.
static const char *months_ru[] = {
    "января", "февраля", "марта", "апреля", "мая", "июня",
    "июля", "августа", "сентября", "октября", "ноября", "декабря"};

/* ===================================
 * Внутренние переменные подсистемы
 * ===================================*/

static time_t g_unix_time = 0;      // Внутреннее локальное (с учётом TZ) Unix-время, сек
static uint32_t g_last_millis = 0;  // Засечка millis() для расчёта прошедших секунд
static bool g_time_synced = false;  // Флаг успешной первичной NTP-синхронизации
static uint32_t g_last_weather_ms = 0; // Время (millis) последнего обновления погоды

// Интервал обновления погоды (20 минут).
static const uint32_t WEATHER_INTERVAL = 20UL * 60UL * 1000UL;

// Для экономии перерисовок: запоминаем, какую минуту уже отрисовали.
static int g_last_shown_minute = -1; // -1 = «ещё ничего не рисовали»

/* ==========================================================
 * Короткая попытка getLocalTime(): максимум ~800 мс, неблок.
 * ==========================================================
 * Arduino-обёртка getLocalTime() может зависеть от синхры.
 * Мы опрашиваем её с шагом 100 мс (в сумме 8 тиков) и выходим.
 */
static bool short_getLocalTime(struct tm *out)
{
    for (int i = 0; i < 8; ++i)
    { // 8 шагов × 100 мс = ~800 мс максимум
        if (getLocalTime(out))
            return true; // Удалось получить локальное время → готово
        delay(100);      // Короткая задержка: не вешаем UI надолго
    }
    return false; // За отведённое время не пришло — считаем, что не удалось
}

/* ===============================================================
 * start_time_sync_from_ntp() — синхронизация через NTP по ТЗ
 * ===============================================================
 * • Берём сервер NTP из get_var_ntp_server().
 * • Часовой пояс — строка из get_var_timezone() (например, "+5", "-3", "6").
 * • Никакого авто-реконнекта Wi-Fi: если сети нет — выходим быстро.
 * • configTime(offset, dst, server): задаём смещение в секундах, DST=0.
 * • При успехе: выставляем внутренние флаги/счётчики и возвращаем true.
 */
bool start_time_sync_from_ntp()
{
    if (!wifi_connected())
        return false; // Если Wi-Fi нет — не блокируемся и выходим

    const char *ntpServer = get_var_ntp_server(); // Имя/адрес NTP-сервера из переменных проекта
    const char *tz_str = get_var_timezone();      // Текстовый часовой пояс, например "+5"

    long tz_hours = 0;                          // Значение по умолчанию: GMT+0
    if (tz_str && *tz_str)                      // Если строка не пустая,
        tz_hours = strtol(tz_str, nullptr, 10); // парсим её как целое (база 10): "+5" → 5, "-3" → -3, "6" → 6

    long timezoneSec = tz_hours * 3600;    // Перевод часов в секунды
    configTime(timezoneSec, 0, ntpServer); // Устанавливаем TZ-смещение, DST=0, NTP-сервер — наш

    struct tm timeinfo;                 // Буфер для локального времени
    if (!short_getLocalTime(&timeinfo)) // Пробуем «коротко» получить локальное время
        return false;                   // Не вышло — считаем синхронизацию неуспешной

    g_unix_time = mktime(&timeinfo); // Преобразуем struct tm → time_t (локальное время → Unix с TZ)
    g_last_millis = millis();        // Фиксируем текущие миллисекунды для будущего тика
    g_time_synced = true;            // Выставляем флаг «время синхронизировано»
    return true;                     // Успех
}

/* ============================================================
 * start_time_tick_counter() — «тиканье» нашего счётчика времени
 * ============================================================
 * Накапливаем прошедшие секунды между вызовами, чтобы не дёргать
 * системные часы каждую секунду и не зависеть от getLocalTime().
 */
static void start_time_tick_counter()
{
    uint32_t now = millis();
    if (g_time_synced)
    {
        g_unix_time += (now - g_last_millis) / 1000;
    }
    g_last_millis = now;
}

/* ===================================================
 * start_time_update_label() — обновление метки времени
 * ===================================================
 * Логика:
 *   • Если Wi-Fi не подключён → «нет подсоединения».
 *   • Если NTP ещё не синкался → не перерисовываем (ждём синхру).
 *   • Иначе: берём наше внутреннее время, форматируем строку
 *     "HH:MM день_недели d месяц" (на русском).
 *   • Рисуем ТОЛЬКО при смене минуты (экономия перерисовок).
 */
void start_time_update_label()
{

    wifi_icon_update(); //   • Проверяет текущее состояние Wi-Fi (есть ли соединение). Если подключено — определяет уровень сигнала по RSSI.
                        //   • Включает только одну из 5 иконок уровня (0..4),

    if (!wifi_connected())
    {
        if (s_wifi_connecting && wifi_is_connecting())
        {
            lv_label_set_text(objects.time_label,
                              "идет подсоединение к wifi");
            g_last_shown_minute = -1;
            return;
        }

        // Потребовал ТЗ: явный статус при отсутствии сети
        lv_label_set_text(objects.time_label,   // Обновляем текст LVGL-метки
                          "нет подсоединения"); // Понятная пользователю подпись
        g_last_shown_minute = -1;               // Сбрасываем кэш, чтобы после возврата сети перерисовать сразу
        return;                                 // Выходим: дальше время не показываем
    }

    if (!g_time_synced)
        return; // Время ещё не синхронизировано — метку не трогаем

    time_t now = g_unix_time;       // Берём наше внутреннее (локальное) Unix-время
    struct tm *t = localtime(&now); // Разворачиваем в календарную структуру
    if (!t)
        return; // Страховка: если вдруг localtime() вернуло nullptr

    if (t->tm_min == g_last_shown_minute) // Если минута не изменилась с прошлого раза —
        return;                           // лишний раз не перерисовываем (оптимизация)

    char buf[64];                                    // Буфер форматируемой строки
    snprintf(buf, sizeof(buf), "%02d:%02d %s %d %s", // Формат: 00:00 понедельник 1 января
             t->tm_hour, t->tm_min,                  // Часы и минуты с ведущим нулём
             weekdays_ru[t->tm_wday],                // День недели: индекс 0..6 → строка из массива
             t->tm_mday,                             // День месяца (1..31)
             months_ru[t->tm_mon]);                  // Месяц: индекс 0..11 → строка из массива

    lv_label_set_text(objects.time_label, buf); // Выводим сформированный текст в метку LVGL
    g_last_shown_minute = t->tm_min;            // Запоминаем, какую минуту уже отрисовали
}

// Возврат на главный экран при бездействии 30 секунд
static uint32_t g_screen_enter_ms = 0;
static int16_t g_last_screen = -1;

/* =====================================================
 * start_time_minute_timer_cb() — колбэк LVGL-таймера
 * =====================================================
 * Период = 1000 мс (1 секунда). Делает следующее:
 *   Каждый тик:
 *     1) Тикает внутренний счётчик секунд.
 *     2) Обновляет метку времени (перерисовка только при смене минуты).
 *     3) Возврат на главный экран из графиков/прогноза через 30 сек бездействия.
 *   Каждые 60 тиков (~1 минута):
 *     4) Пытается переподключить Wi-Fi, если сеть потеряна.
 *     5) Обновление погоды раз в 20 минут.
 *     6) Day/night тема.
 *   NTP синхронизация — вместе с запросом погоды (в tryUpdateWeatherIfOnline).
 */
static void start_time_minute_timer_cb(lv_timer_t *timer)
{
    LV_UNUSED(timer);

    start_time_tick_counter();
    start_time_update_label();

    // Авто-возврат с экранов графиков/прогноза через 30 сек
    if (g_currentScreen != g_last_screen) {
        g_last_screen = g_currentScreen;
        g_screen_enter_ms = millis();
    }
    if (g_currentScreen >= 2 && g_currentScreen <= 3) {
        if (millis() - g_screen_enter_ms >= 30000) {
            g_last_screen = -1;
            eez_flow_pop_screen(LV_SCR_LOAD_ANIM_NONE, 0, 0);
        }
    }

    static uint8_t slow_counter = 0;
    if (++slow_counter < 60) return;
    slow_counter = 0;

    if (!wifi_connected())
    {
        wifi_begin();
    }
    else
    {
        uint32_t now = millis();
        if (now - g_last_weather_ms >= WEATHER_INTERVAL)
        {
            g_last_weather_ms = now;
            tryUpdateWeatherIfOnline();
            refresh_daynight_theme();
            update_weather_labels();
        }
    }
}

/* ============================================
 * start_time_init() — инициализация подсистемы
 * ============================================
 * Вызывается из setup():
 *   • до 3 попыток Wi-Fi, каждая до 5 секунд;
 *   • если подключились — первичная NTP-синхронизация;
 *   • первичное отображение статуса («время» или «нет подсоединения»);
 *   • запуск одного LVGL-таймера на 1 сек (секундный тик).
 */
void start_time_init()
{
    if (objects.time_label && lv_obj_is_valid(objects.time_label))
    {
        lv_label_set_text(objects.time_label, "идет подсоединение к wifi");
        lv_timer_handler();
    }

    // === Шаг 1. Пробуем подключиться к Wi-Fi до 3 раз ===
    for (int attempt = 0; attempt < 3 && !wifi_connected(); ++attempt)
    {                            // Цикл от 0 до 2, или пока не подключимся
        wifi_begin();            // Инициируем попытку подключения (begin по текущим SSID/паролю)
        uint32_t t0 = millis();  // Засекаем момент старта попытки
        while (!wifi_connected() // Пока не подключились
               && (millis() - t0) < 5000)
        {               // и не вышло 5 секунд окна на попытку —
            delay(100); // ждём малыми шагами (100 мс), не блокируя насмерть
        }
    }

    // === Шаг 2. Если подключились — делаем первичную NTP-синхронизацию ===
    if (wifi_connected())
    {
        (void)start_time_sync_from_ntp(); // Пытаемся синхронизировать; ошибки здесь не фатальны
    }

    // Сразу отобразим статус (время либо «нет подсоединения»)
    start_time_update_label();
    refresh_daynight_theme();

    // Погода обновится при первом же slow-тике таймера
    g_last_weather_ms = millis() - WEATHER_INTERVAL;

    // === Шаг 3. Запускаем один LVGL-таймер на 1 секунду ===
    // Колбэк: start_time_minute_timer_cb (описан выше).
    // Таймер:
    //   • каждую секунду тикает счётчиком и обновляет метку времени;
    //   • каждые 60 вызовов — Wi-Fi (переподключение), погода, тема.
    lv_timer_create(start_time_minute_timer_cb, // Функция-колбэк, вызываемая LVGL
                    1000,                       // Период таймера: 1000 мс = 1 секунда
                    nullptr);                   // user_data не требуется
}

#include <WiFi.h>  // Для WiFi.status() и WiFi.RSSI()
#include "lvgl.h"  // Для lv_obj_set_style_image_opa()
#include "ui/ui.h" // extern objects_t objects; (создан в EEZ Studio)

// ==========================================================
// ЕДИНАЯ ФУНКЦИЯ: wifi_icon_update()
// ----------------------------------------------------------
// Назначение:
//   • Проверяет текущее состояние Wi-Fi (есть ли соединение).
//   • Если подключено — определяет уровень сигнала по RSSI.
//   • Включает только одну из 5 иконок уровня (0..4),
//     а остальные делает прозрачными.
//   • Иконка icon_wifi_4 всегда полупрозрачная (OPA=50),
//     если не активна — как «фон».
//
// Пороговая таблица по RSSI (дБм):
//   RSSI < -80   → уровень 1 (очень слабый)
//   -80..-70     → уровень 2 (слабый)
//   -70..-60     → уровень 3 (хороший)
//   >= -60       → уровень 4 (отличный)
//   Нет сети     → уровень 0 (icon_wifi_0, красный крестик)
//
// Использование:
//   • вызывать где угодно: в таймере, в loop(), после подключения Wi-Fi
//     просто одной строкой: wifi_icon_update();
//
// Внутренне:
//   • обновляет иконки только если уровень изменился
//     (экономия вызовов lv_obj_set_style_image_opa)
// ==========================================================
void wifi_icon_update()
{

    // === 1. Проверяем, что все иконки реально созданы ===
    if (!(objects.icon_wifi_0 && objects.icon_wifi_1 &&
          objects.icon_wifi_2 && objects.icon_wifi_3 &&
          objects.icon_wifi_4))
    {
        return; // если хоть одной иконки нет — не работаем
    }

    // === 2. Определяем уровень сигнала 0..4 ===
    uint8_t level = 0; // по умолчанию — "нет соединения"
    if (WiFi.status() == WL_CONNECTED)
    {                           // если подключение есть —
        int rssi = WiFi.RSSI(); // читаем уровень сигнала (дБм, отрицательное число)
        if (rssi < -80)
            level = 1; // очень слабый
        else if (rssi < -70)
            level = 2; // слабый
        else if (rssi < -60)
            level = 3; // хороший
        else
            level = 4; // отличный
    }

    // === 3. Проверяем, не совпадает ли с прошлым уровнем ===
    static int8_t last_level = -1; // -1 → ещё ничего не показывали
    if (last_level == (int8_t)level)
        return; // тот же уровень — ничего не меняем

    // === 4. Упрощённые ссылки на иконки (чтобы не писать длинно) ===
    lv_obj_t *i0 = objects.icon_wifi_0; // крестик "нет сети"
    lv_obj_t *i1 = objects.icon_wifi_1; // 1 дуга
    lv_obj_t *i2 = objects.icon_wifi_2; // 2 дуги
    lv_obj_t *i3 = objects.icon_wifi_3; // 3 дуги
    lv_obj_t *i4 = objects.icon_wifi_4; // 4 дуги (фон/максимум)

    // === 5. Константы прозрачности ===
    const uint16_t OPA_OFF = 0;   // полностью скрыт
    const uint16_t OPA_ON = 255;  // полностью видим
    const uint16_t OPA_DIM4 = 50; // слабый фон icon_wifi_4 (как в твоём коде)

    // === 6. Сначала всех гасим ===
    lv_obj_set_style_image_opa(i0, OPA_OFF, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(i1, OPA_OFF, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(i2, OPA_OFF, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(i3, OPA_OFF, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(i4, OPA_OFF, LV_PART_MAIN | LV_STATE_DEFAULT);

    // === 7. Устанавливаем фон icon_wifi_4 (призрачная дуга) ===
    lv_obj_set_style_image_opa(i4, OPA_DIM4, LV_PART_MAIN | LV_STATE_DEFAULT);

    // === 8. Включаем нужную иконку по уровню ===
    switch (level)
    {
    case 0:
        // Нет соединения — красный крестик
        lv_obj_set_style_image_opa(i0, OPA_ON, LV_PART_MAIN | LV_STATE_DEFAULT);
        // i4 остаётся полупрозрачным (фон)
        break;
    case 1:
        lv_obj_set_style_image_opa(i1, OPA_ON, LV_PART_MAIN | LV_STATE_DEFAULT);
        break;
    case 2:
        lv_obj_set_style_image_opa(i2, OPA_ON, LV_PART_MAIN | LV_STATE_DEFAULT);
        break;
    case 3:
        lv_obj_set_style_image_opa(i3, OPA_ON, LV_PART_MAIN | LV_STATE_DEFAULT);
        break;
    case 4:
        // Максимальный сигнал — делаем icon_wifi_4 полностью видимым
        lv_obj_set_style_image_opa(i4, OPA_ON, LV_PART_MAIN | LV_STATE_DEFAULT);
        break;
    }

    // === 9. Запоминаем текущий уровень ===
    last_level = (int8_t)level;
}
