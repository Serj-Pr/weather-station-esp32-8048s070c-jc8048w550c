#include "vars.h"             // Подключаем заголовок с общими переменными и функциями проекта
#include "ui/screens.h"       // Заголовок с описанием экранов, сгенерированных EEZ Studio
#include <lvgl.h>             // Основная библиотека LVGL (GUI, виджеты, графики)
#include <math.h>             // Математические функции (lroundf и т.п.)
#include <Arduino.h>          // Базовые типы и функции Arduino (uint8_t, Serial и т.п.)
#include "ui/images.h"        // Картинки, сгенерированные EEZ Studio (пока не используем здесь)
#include "start_time_wifi.h"  // Модуль времени и Wi-Fi (в этом файле не трогаем, но пусть будет)
#include "charts_owm_3days.h" // Наш заголовок для функций работы с графиками прогноза
#include "ui/ui.h"            // Заголовок EEZ: объявляет extern objects_t objects; с указателями на виджеты
#include <stdlib.h>           // Стандартные функции C (atoi, rand и т.п.), пока напрямую не используем

// ==========================================================
//   ВНЕШНИЕ ДАННЫЕ ПРОГНОЗА (ОПРЕДЕЛЕНЫ В waveshare.cpp)
//   ЗДЕСЬ МЫ ИХ ТОЛЬКО ЧИТАЕМ ЧЕРЕЗ extern, НИЧЕГО НЕ ДУБЛИРУЕМ
// ==========================================================

// Фактическое количество точек в массиве прогноза (0..MAX_FORECAST, обычно до 40)
extern int gFcCount; // число валидных элементов в массивах gFc_*

/* // Массивы сырых данных OpenWeatherMap (5-дневный прогноз с шагом 3 часа)
extern float gFc_temp[];        // Температура, °C (float)
extern uint8_t gFc_humidity[];  // Влажность, % (0..100)
extern uint16_t gFc_pressure[]; // Давление, hPa (гПа)
extern float gFc_rainMM[];      // Дождь за 3 часа, мм (float)
extern float gFc_snowMM[];      // Снег за 3 часа, мм (float)
extern time_t gFc_dt[];         // Метки времени для каждой точки прогноза (UNIX time) */

// Для малых графиков мы используем максимум 3 суток по 3 часа → 24 точки
//static const uint8_t CHART_POINTS_MAX = 24; // Жёсткий лимит точек для расчёта min/avg/max

// Локальный коэффициент перевода давления из hPa в мм рт. ст.
// 1 hPa ≈ 0.75006 мм рт. ст. (используем более точное значение)
//static constexpr double HPA_TO_MMHG_LOCAL = 0.7500637554;

// ==========================================================
//   ЛЕЙБЛЫ ДЛЯ ЦИФР MIN / AVG / MAX ДЛЯ КАЖДОГО МАЛОГО ГРАФИКА
//   РАСПОЛОЖЕНИЕ ВНУТРИ ГРАФИКА СЛЕВА СТОЛБИКОМ:
//     ВВЕРХУ  СЛЕВА — MAX
//     ПО СЕРЕДИНЕ СЛЕВА — AVG
//     ВНИЗУ  СЛЕВА — MIN
//   ТЕКСТ ЛЕЙБЛОВ: ТОЛЬКО ЦИФРЫ, БЕЗ СЛОВ И ЕДИНИЦ
// ==========================================================

// Указатели на лейблы для графика температуры
static lv_obj_t *g_temp_min = nullptr; // Лейбл с числом MIN (внизу слева)
static lv_obj_t *g_temp_avg = nullptr; // Лейбл с числом AVG (по центру слева)
static lv_obj_t *g_temp_max = nullptr; // Лейбл с числом MAX (вверху слева)

// Указатели на лейблы для графика влажности
static lv_obj_t *g_hum_min = nullptr; // MIN для влажности
static lv_obj_t *g_hum_avg = nullptr; // AVG для влажности
static lv_obj_t *g_hum_max = nullptr; // MAX для влажности

// Указатели на лейблы для графика давления
static lv_obj_t *g_press_min = nullptr; // MIN для давления (в мм рт. ст.)
static lv_obj_t *g_press_avg = nullptr; // AVG для давления
static lv_obj_t *g_press_max = nullptr; // MAX для давления

// Указатели на лейблы для графика осадков
static lv_obj_t *g_rain_min = nullptr; // MIN для суммарных осадков (дождь+снег)
static lv_obj_t *g_rain_avg = nullptr; // AVG для осадков
static lv_obj_t *g_rain_max = nullptr; // MAX для осадков

// ==========================================================
//   ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ: СТАТИСТИКА ДЛЯ int16_t
//   СЧИТАЕМ MIN / MAX / AVG ДЛЯ ЦЕЛОЧИСЛЕННЫХ МАССИВОВ
// ==========================================================
static void compute_stats_i16(const int16_t *data, uint8_t count,
                              int16_t &outMin, int16_t &outMax, int16_t &outAvg)
{
    // Если указатель нулевой или count == 0 — защищаемся от мусора
    if (!data || count == 0)
    {
        outMin = 0; // При отсутствии данных все три значения делаем 0
        outMax = 0;
        outAvg = 0;
        return; // Выходим из функции
    }

    int16_t mn = data[0]; // Начальный минимум — первый элемент массива
    int16_t mx = data[0]; // Начальный максимум — тоже первый элемент
    long sum = data[0];   // Сумма для последующего среднего — начинаем с data[0]

    // Проходим по всем остальным элементам массива
    for (uint8_t i = 1; i < count; ++i)
    {
        int16_t v = data[i]; // Берём текущее значение
        if (v < mn)
            mn = v; // Если меньше текущего минимума — обновляем минимум
        if (v > mx)
            mx = v; // Если больше текущего максимума — обновляем максимум
        sum += v;   // Прибавляем значение к сумме
    }

    outMin = mn;                     // Возвращаем найденный минимум
    outMax = mx;                     // Возвращаем найденный максимум
    outAvg = (int16_t)(sum / count); // Среднее арифметическое (целочисленное деление)
}

// ==========================================================
//   ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ: СТАТИСТИКА ДЛЯ uint8_t
//   ИСПОЛЬЗУЕМ ДЛЯ ВЛАЖНОСТИ (0..100 %)
// ==========================================================
static void compute_stats_u8(const uint8_t *data, uint8_t count,
                             uint8_t &outMin, uint8_t &outMax, uint8_t &outAvg)
{
    // Аналогичная защита: если данных нет — все результаты = 0
    if (!data || count == 0)
    {
        outMin = 0;
        outMax = 0;
        outAvg = 0;
        return;
    }

    uint8_t mn = data[0];        // Начальный минимум — первый элемент
    uint8_t mx = data[0];        // Начальный максимум — первый элемент
    unsigned long sum = data[0]; // Сумма для среднего — начинаем с первого элемента

    // Обходим оставшиеся элементы массива
    for (uint8_t i = 1; i < count; ++i)
    {
        uint8_t v = data[i]; // Текущее значение влажности
        if (v < mn)
            mn = v; // Обновляем минимум
        if (v > mx)
            mx = v; // Обновляем максимум
        sum += v;   // Добавляем к сумме
    }

    outMin = mn;                     // Возвращаем минимум
    outMax = mx;                     // Возвращаем максимум
    outAvg = (uint8_t)(sum / count); // Среднее арифметическое (целочисленное)
}

// ==========================================================
//   СОЗДАНИЕ И РАЗМЕЩЕНИЕ ТРЁХ ЛЕЙБЛОВ ВНУТРИ ГРАФИКА
//   РАСПОЛОЖЕНИЕ ПО ТРЕБОВАНИЮ:
//     ВВЕРХУ  СЛЕВА — MAX
//     ПО СЕРЕДИНЕ СЛЕВА — AVG
//     ВНИЗУ  СЛЕВА — MIN
// ==========================================================
static void ensure_stats_labels_in_chart(lv_obj_t *chart,
                                         lv_obj_t **lblMin,
                                         lv_obj_t **lblAvg,
                                         lv_obj_t **lblMax)
{
    if (!chart)
        return; // Если указатель на график нулевой — просто выходим

    lv_obj_t *parent = chart; // Лейблы делаем дочерними объектами самого графика

    // Если лейбл MIN ещё не создан — создаём его
    if (!*lblMin)
        *lblMin = lv_label_create(parent);
    // Если лейбл AVG ещё не создан — создаём его
    if (!*lblAvg)
        *lblAvg = lv_label_create(parent);
    // Если лейбл MAX ещё не создан — создаём его
    if (!*lblMax)
        *lblMax = lv_label_create(parent);

    // ВЕРХ СЛЕВА — ЗДЕСЬ ДОЛЖЕН БЫТЬ MAX
    lv_obj_align(*lblMax, LV_ALIGN_TOP_LEFT, 2, 2); // Привязываем g_*_max к верхнему левому углу с небольшим отступом

    // СЕРЕДИНА СЛЕВА — ЗДЕСЬ ДОЛЖЕН БЫТЬ AVG
    lv_obj_align(*lblAvg, LV_ALIGN_LEFT_MID, 2, 0); // Привязываем g_*_avg к середине левой стороны

    // НИЗ СЛЕВА — ЗДЕСЬ ДОЛЖЕН БЫТЬ MIN
    lv_obj_align(*lblMin, LV_ALIGN_BOTTOM_LEFT, 2, -2); // Привязываем g_*_min к нижнему левому углу с небольшим отступом
}

// ==========================================================
//   ТЕМПЕРАТУРА: MIN / AVG / MAX + АВТОМАСШТАБ Y
//   ВХОД: gFc_temp[] (float, °C)
//   НА ЛЕЙБЛЫ ВЫВОДИМ ТОЛЬКО ЦИФРЫ (БЕЗ "°")
//   РАСПОЛОЖЕНИЕ: MAX СВЕРХУ, AVG ПО СЕРЕДИНЕ, MIN СНИЗУ
// ==========================================================
static void update_temp_stats_labels(lv_obj_t *chart,
                                     const float *data_f,
                                     uint8_t count)
{
    if (!chart || !data_f || count == 0)
        return; // Проверка входных параметров

    const uint8_t MAX_LOCAL = 40; // Максимум точек, которые мы готовы обрабатывать локально
    if (count > MAX_LOCAL)
        count = MAX_LOCAL; // Если данных больше, чем 40 — обрезаем до 40

    int16_t tmp[MAX_LOCAL]; // Локальный массив для целочисленных температур (°C)

    // Переводим float → int16_t с округлением
    for (uint8_t i = 0; i < count; ++i)
    {
        tmp[i] = (int16_t)lroundf(data_f[i]); // Округляем каждое значение температуры до целого
    }

    int16_t mn, mx, avg;                        // Переменные для MIN / MAX / AVG
    compute_stats_i16(tmp, count, mn, mx, avg); // Считаем статистику по массиву tmp[]

    // Автоматический диапазон по Y для графика
    int16_t d = mx - mn; // Диапазон значений = max - min
    if (d < 4)
        d = 4; // Если диапазон слишком маленький — делаем минимальную "толщину"

    int32_t yMin = mn - d / 4;                                      // Нижняя граница оси Y (чуть ниже минимума)
    int32_t yMax = mx + d / 4;                                      // Верхняя граница оси Y (чуть выше максимума)
    lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, yMin, yMax); // Применяем диапазон к оси Y

    // Убеждаемся, что лейблы MIN / AVG / MAX созданы и правильно выровнены
    ensure_stats_labels_in_chart(chart, &g_temp_min, &g_temp_avg, &g_temp_max);

    char buf[16]; // Небольшой буфер для форматирования текста (цифр)

    // ВЕРХ СЛЕВА — MAX
    snprintf(buf, sizeof(buf), "%d", (int)mx); // Пишем максимум в буфер (только число)
    lv_label_set_text(g_temp_max, buf);        // Устанавливаем текст в лейбл MAX

    // СЕРЕДИНА СЛЕВА — AVG
    snprintf(buf, sizeof(buf), "%d", (int)avg); // Пишем среднее значение
    lv_label_set_text(g_temp_avg, buf);         // Устанавливаем текст в лейбл AVG

    // НИЗ СЛЕВА — MIN
    snprintf(buf, sizeof(buf), "%d", (int)mn); // Пишем минимум
    lv_label_set_text(g_temp_min, buf);        // Устанавливаем текст в лейбл MIN
}

// ==========================================================
//   ВЛАЖНОСТЬ: MIN / AVG / MAX + АВТОМАСШТАБ 0..100 %
//   ВХОД: gFc_humidity[] (uint8_t, %)
//   ЛЕЙБЛЫ: ТОЛЬКО ЦИФРЫ, БЕЗ "%"
// ==========================================================
static void update_hum_stats_labels(lv_obj_t *chart,
                                    const uint8_t *data_u8,
                                    uint8_t count)
{
    if (!chart || !data_u8 || count == 0)
        return; // Проверка входных параметров

    uint8_t mn, mx, avg;                           // MIN / MAX / AVG для влажности
    compute_stats_u8(data_u8, count, mn, mx, avg); // Считаем статистику по массиву uint8_t

    uint8_t d = mx - mn; // Диапазон влажности
    if (d < 5)
        d = 5; // Защита от слишком узкого диапазона

    int32_t yMin = (int32_t)mn - d / 4; // Нижняя граница оси Y (чуть ниже минимума)
    if (yMin < 0)
        yMin = 0;                       // Влажность не может быть меньше 0 %
    int32_t yMax = (int32_t)mx + d / 4; // Верхняя граница оси Y (чуть выше максимума)
    if (yMax > 100)
        yMax = 100;                                                 // Влажность не может быть больше 100 %
    lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, yMin, yMax); // Применяем диапазон к графику

    // Создаём/выравниваем лейблы внутри графика
    ensure_stats_labels_in_chart(chart, &g_hum_min, &g_hum_avg, &g_hum_max);

    char buf[16]; // Буфер для строкового представления чисел

    // ВЕРХ — MAX
    snprintf(buf, sizeof(buf), "%u", (unsigned)mx); // Преобразуем максимум влажности в строку
    lv_label_set_text(g_hum_max, buf);              // Устанавливаем текст в лейбл MAX

    // СЕРЕДИНА — AVG
    snprintf(buf, sizeof(buf), "%u", (unsigned)avg); // Среднее значение влажности
    lv_label_set_text(g_hum_avg, buf);               // Текст для лейбла AVG

    // НИЗ — MIN
    snprintf(buf, sizeof(buf), "%u", (unsigned)mn); // Минимальное значение влажности
    lv_label_set_text(g_hum_min, buf);              // Текст лейбла MIN
}

// ==========================================================
//   ДАВЛЕНИЕ: gFc_pressure[] (hPa) → мм рт. ст.
//   MIN / AVG / MAX + АВТОМАСШТАБ Y
//   НА ЭКРАН ВЫВОДИМ ТОЛЬКО ЧИСЛА В ММ РТ. СТ. (БЕЗ ЕДИНИЦ)
// ==========================================================
static void update_press_stats_labels(lv_obj_t *chart,
                                      const uint16_t *data_hpa,
                                      uint8_t count)
{
    if (!chart || !data_hpa || count == 0)
        return; // Проверка входных параметров

    const uint8_t MAX_LOCAL = 40; // Максимум точек для локального массива
    if (count > MAX_LOCAL)
        count = MAX_LOCAL; // Обрезаем количество точек при необходимости

    int16_t mm[MAX_LOCAL]; // Локальный массив давления в мм рт. ст.

    // Переводим давление из hPa в мм рт. ст.
    for (uint8_t i = 0; i < count; ++i)
    {
        mm[i] = (int16_t)lround((double)data_hpa[i] * HPA_TO_MMHG_LOCAL); // hPa * коэфф. → округлённый int16
    }

    int16_t mn, mx, avg;                       // MIN / MAX / AVG для давления (в мм рт. ст.)
    compute_stats_i16(mm, count, mn, mx, avg); // Считаем статистику по массиву mm[]

    int16_t d = mx - mn; // Диапазон давления
    if (d < 4)
        d = 4; // Минимальная "толщина" диапазона

    int32_t yMin = mn - d / 4;                                      // Нижняя граница оси Y
    int32_t yMax = mx + d / 4;                                      // Верхняя граница оси Y
    lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, yMin, yMax); // Применяем диапазон

    // Лейблы внутри графика: MAX/AVG/MIN слева столбиком
    ensure_stats_labels_in_chart(chart, &g_press_min, &g_press_avg, &g_press_max);

    char buf[16]; // Буфер для вывода чисел

    // ВЕРХ — MAX
    snprintf(buf, sizeof(buf), "%d", (int)mx); // Максимальное значение давления
    lv_label_set_text(g_press_max, buf);       // Текст лейбла MAX

    // СЕРЕДИНА — AVG
    snprintf(buf, sizeof(buf), "%d", (int)avg); // Среднее значение давления
    lv_label_set_text(g_press_avg, buf);        // Текст лейбла AVG

    // НИЗ — MIN
    snprintf(buf, sizeof(buf), "%d", (int)mn); // Минимальное значение давления
    lv_label_set_text(g_press_min, buf);       // Текст лейбла MIN
}

// ==========================================================
//   ОСАДКИ: ДОЖДЬ + СНЕГ (ММ ЗА 3 ЧАСА)
//   MIN / AVG / MAX, НА ЭКРАН — ТОЛЬКО ЦИФРЫ С ОДНОЙ ЦИФРОЙ ПОСЛЕ ТОЧКИ
//   ДЛЯ АВТОМАСШТАБА Y ПЕРЕВОДИМ В 0.1 ММ И ИСПОЛЬЗУЕМ int16_t
// ==========================================================
// ==========================================================
//   ОСАДКИ: ДОЖДЬ + СНЕГ (ММ ЗА 3 ЧАСА)
//   MIN / AVG / MAX, НА ЭКРАН — ТОЛЬКО ЦИФРЫ С ОДНОЙ ЦИФРОЙ ПОСЛЕ ТОЧКИ
//   ДЛЯ АВТОМАСШТАБА Y:
//      - НИЖНЯЯ ГРАНИЦА ВСЕГДА 0 (0.0 ММ)
//      - ВЕРХНЯЯ ГРАНИЦА ПО ДАННЫМ (С НЕМНОГО ЗАПАСОМ)
// ==========================================================
static void update_rain_stats_labels(lv_obj_t *chart,
                                     const float *rain_mm,   // массив дождя, мм
                                     const float *snow_mm,   // массив снега, мм
                                     uint8_t count)          // количество точек
{
    if (!chart || !rain_mm || !snow_mm || count == 0)
        return; // Защита от мусорных параметров

    const uint8_t MAX_LOCAL = 40;       // Максимальное количество точек для локальных массивов
    if (count > MAX_LOCAL)
        count = MAX_LOCAL;              // Обрезаем count до безопасного лимита

    float total[MAX_LOCAL];             // Суммарные осадки (дождь + снег) в мм

    // 1) Складываем дождь и снег по каждой точке
    for (uint8_t i = 0; i < count; ++i)
    {
        total[i] = rain_mm[i] + snow_mm[i]; // total[i] = дождь + снег в мм
    }

    // 2) Считаем min / max / avg по float (для красивых лейблов X.Y)
    float mn = total[0];  // Начальный минимум — первая точка
    float mx = total[0];  // Начальный максимум — первая точка
    float sum = total[0]; // Сумма для среднего — начинаем с первой точки

    for (uint8_t i = 1; i < count; ++i)
    {
        float v = total[i]; // Текущее значение осадков
        if (v < mn)
            mn = v;         // Обновляем минимум
        if (v > mx)
            mx = v;         // Обновляем максимум
        sum += v;           // Добавляем к сумме
    }

    float avg = sum / count; // Среднее значение осадков (float, мм)

    // 3) Для автодиапазона Y используем значения в 0.1 мм как int16_t
    int16_t tmp10[MAX_LOCAL]; // Локальный массив осадков в десятых долях мм

    for (uint8_t i = 0; i < count; ++i)
    {
        tmp10[i] = (int16_t)lroundf(total[i] * 10.0f); // мм → 0.1 мм (умножаем на 10 и округляем)
    }

    int16_t mn10, mx10, avg10;
    compute_stats_i16(tmp10, count, mn10, mx10, avg10); // Считаем MIN / MAX / AVG в "тиках" (0.1 мм)

    int16_t d = mx10 - mn10; // Диапазон в десятых долях мм
    if (d < 4)
        d = 4;               // Минимальная "толщина" диапазона (чтобы график не слипался)

    // 4) ВАЖНОЕ ИЗМЕНЕНИЕ:
    //    НИЖНЯЯ ГРАНИЦА ОСИ Y ВСЕГДА 0 (0.0 ММ),
    //    А ВЕРХНЯЯ ГРАНИЦА = max(данные) + небольшой запас.
    int32_t yMin = 0;
    int32_t yMax = mx10;
    if (yMax <= 0)       yMax = 100;        // 10.0 мм — минимальная шкала
    else if (yMax <= 100) yMax = 100;       // 10.0 мм
    else if (yMax <= 200) yMax = 200;       // 20.0 мм
    else if (yMax <= 300) yMax = 300;       // 30.0 мм
    else if (yMax <= 500) yMax = 500;       // 50.0 мм
    else if (yMax <= 1000) yMax = 1000;     // 100.0 мм
    else yMax = ((yMax + 499) / 500) * 500; // шаг 50.0 мм

    // Применяем диапазон (ось Y в десятых долях мм)
    lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, yMin, yMax);

    // 5) Обеспечиваем наличие и выравнивание лейблов в графике
    ensure_stats_labels_in_chart(chart, &g_rain_min, &g_rain_avg, &g_rain_max);

    char buf[16]; // Буфер для форматирования строк

    // ВЕРХ — MAX (формат X.Y, только цифры без "мм")
    snprintf(buf, sizeof(buf), "%.1f", (double)mx); // максимум осадков в мм
    lv_label_set_text(g_rain_max, buf);

    // СЕРЕДИНА — AVG
    snprintf(buf, sizeof(buf), "%.1f", (double)avg); // среднее осадков в мм
    lv_label_set_text(g_rain_avg, buf);

    // НИЗ — MIN
    snprintf(buf, sizeof(buf), "%.1f", (double)mn);  // минимум осадков в мм
    lv_label_set_text(g_rain_min, buf);
}


// ==========================================================
//   РАЗМЕТКА ВСЕХ МАЛЫХ ГРАФИКОВ (ТОЛЬКО СЕТКА + ЦИФРЫ MIN/AVG/MAX):
//   - objects.chart_temperature
//   - objects.chart_himidity
//   - objects.chart_pressure
//   - objects.chart_rain
//   ГРАФИКИ ПОКА БЕЗ ЛИНИЙ, ТОЛЬКО ДИАПАЗОНЫ И ПОДПИСИ
// ==========================================================
void charts_layout_small_all()
{
    uint8_t used = 0; // Число точек, которые реально будем использовать

    if (gFcCount <= 0)
    {           // Если прогноза нет (0 точек) —
        return; // — ничего не размечаем и выходим
    }
    else if (gFcCount >= CHART_POINTS_MAX)
    {                            // Если точек больше либо равно 24,
        used = CHART_POINTS_MAX; // — берём первые 24 (3 суток)
    }
    else
    {
        used = (uint8_t)gFcCount; // Иначе берём столько точек, сколько есть (меньше 24)
    }

    // ---------- МАЛЫЙ ГРАФИК ТЕМПЕРАТУРЫ ----------
    update_temp_stats_labels(objects.chart_temperature, // Указатель на маленький график температуры
                             gFc_temp,                  // Массив температур, °C
                             used);                     // Количество точек для расчёта

    // ---------- МАЛЫЙ ГРАФИК ВЛАЖНОСТИ ----------
    update_hum_stats_labels(objects.chart_himidity, // Указатель на маленький график влажности
                            gFc_humidity,           // Массив влажности, %
                            used);                  // Количество точек

    // ---------- МАЛЫЙ ГРАФИК ДАВЛЕНИЯ ----------
    update_press_stats_labels(objects.chart_pressure, // Указатель на маленький график давления
                              gFc_pressure,           // Массив давления, hPa
                              used);                  // Количество точек

    // ---------- МАЛЫЙ ГРАФИК ОСАДКОВ ----------
    update_rain_stats_labels(objects.chart_rain, // Указатель на маленький график осадков
                             gFc_rainMM,         // Массив дождя, мм
                             gFc_snowMM,         // Массив снега, мм
                             used);              // Количество точек
}

// ==========================================================
//   ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ: СОЗДАТЬ ОДНУ СЕРИЮ В МАЛОМ ГРАФИКЕ
//   - Полностью очищает старые серии
//   - Выставляет нужное количество точек
//   - Создаёт одну линию указанного цвета
//   Возвращает указатель на созданную серию (или nullptr при ошибке)
// ==========================================================
static lv_chart_series_t *create_small_single_series(lv_obj_t *ch,
                                                     uint8_t pointCount,
                                                     lv_color_t color)
{
    if (!ch)            // Если указатель на график нулевой —
        return nullptr; // выходим и возвращаем nullptr

    // 1) Удаляем все старые серии в данном графике
    lv_chart_series_t *ser = lv_chart_get_series_next(ch, nullptr); // Получаем первую серию (если есть)
    while (ser)                                                     // Пока серия существует
    {
        lv_chart_series_t *next = lv_chart_get_series_next(ch, ser); // Сохраняем указатель на следующую серию
        lv_chart_remove_series(ch, ser);                             // Удаляем текущую серию из графика
        ser = next;                                                  // Переходим к следующей
    }

    // 2) Выставляем количество точек в графике
    lv_chart_set_point_count(ch, pointCount); // Теперь у графика будет pointCount точек по X

    // 3) Добавляем одну новую серию нужного цвета
    lv_chart_series_t *newSer = lv_chart_add_series(
        ch,                       // В этот график
        color,                    // Цвет линии
        LV_CHART_AXIS_PRIMARY_Y); // Привязка к основной оси Y

    return newSer; // Возвращаем указатель на новую серию (или nullptr, если LVGL не смог создать)
}

// ==========================================================
//   МАЛЫЙ ГРАФИК ТЕМПЕРАТУРЫ: ЛИНИЯ ДАННЫХ
//   - Используем gFc_temp[] (°C)
//   - Диапазон по Y уже настроен в update_temp_stats_labels()
// ==========================================================
static void fill_small_temperature_chart(uint8_t used)
{
    lv_obj_t *ch = objects.chart_temperature; // Берём указатель на маленький график температуры
    if (!ch)
        return; // Если график ещё не создан — выходим
    if (used == 0)
        return; // Если нет точек для рисования — выходим

    // Создаём одну серию нужного цвета (например, красный)
    lv_chart_series_t *ser = create_small_single_series(
        ch,                      // В этот график
        used,                    // Столько точек по X
        lv_color_hex(0xFF0000)); // Цвет линии (красный, можно заменить при желании)

    if (!ser)
        return; // Если серию создать не удалось — выходим

    // Заполняем серию значениями температуры
    for (uint8_t i = 0; i < used; ++i) // Проходим по всем точкам от 0 до used-1
    {
        int16_t v = (int16_t)lroundf(gFc_temp[i]); // Округляем температуру до целого значения (°C)
        lv_chart_set_value_by_id(ch, ser, i, v);   // Устанавливаем значение точки с индексом i
    }
}

// ==========================================================
//   МАЛЫЙ ГРАФИК ВЛАЖНОСТИ: ЛИНИЯ ДАННЫХ
//   - Используем gFc_humidity[] (%)
//   - Диапазон по Y (0..100 или с авто-отступами) уже задан
// ==========================================================
static void fill_small_humidity_chart(uint8_t used)
{
    lv_obj_t *ch = objects.chart_himidity; // Малый график влажности (орфография himidity из EEZ)
    if (!ch)
        return; // Если график не существует — выходим
    if (used == 0)
        return; // Нет точек — нечего рисовать

    // Создаём одну серию, например, синего цвета
    lv_chart_series_t *ser = create_small_single_series(
        ch,
        used,
        lv_color_hex(0x0080FF)); // Синий оттенок (можно подстроить)

    if (!ser)
        return; // Если серия не создалась — выходим

    for (uint8_t i = 0; i < used; ++i) // Цикл по всем точкам
    {
        int16_t v = (int16_t)gFc_humidity[i];    // Влажность уже целая (0..100), просто приводим к int16_t
        lv_chart_set_value_by_id(ch, ser, i, v); // Записываем точку в серию
    }
}

// ==========================================================
//   МАЛЫЙ ГРАФИК ДАВЛЕНИЯ: ЛИНИЯ В ММ РТ. СТ.
//   - gFc_pressure[] приходит в hPa
//   - Для графика и статистики переводим в мм рт. ст. по тому же коэффициенту
// ==========================================================
static void fill_small_pressure_chart(uint8_t used)
{
    lv_obj_t *ch = objects.chart_pressure; // Малый график давления
    if (!ch)
        return; // Нет графика — выходим
    if (used == 0)
        return; // Нет точек — выходим

    // Локальный буфер для давления в мм рт. ст.
    int16_t mm[CHART_POINTS_MAX]; // Можно использовать тот же максимум, что и для малых графиков

    for (uint8_t i = 0; i < used; ++i) // Перебираем точки
    {
        double v_hpa = (double)gFc_pressure[i];    // Давление в hPa в double
        double v_mmhg = v_hpa * HPA_TO_MMHG_LOCAL; // Переводим в мм рт. ст.
        mm[i] = (int16_t)lround(v_mmhg);           // Округляем до целого и сохраняем
    }

    // Создаём серию, например, оранжевого цвета
    lv_chart_series_t *ser = create_small_single_series(
        ch,
        used,
        lv_color_hex(0xFFA000)); // Оранжевый тон

    if (!ser)
        return; // Не создали серию — выходим

    for (uint8_t i = 0; i < used; ++i) // Записываем все точки в серию
    {
        lv_chart_set_value_by_id(ch, ser, i, mm[i]); // Каждое значение — давление в мм рт. ст.
    }
}

// ==========================================================
//   МАЛЫЙ ГРАФИК ОСАДКОВ: ДВЕ ЛИНИИ (ДОЖДЬ И СНЕГ)
//   - gFc_rainMM[]  + gFc_snowMM[]
//   - Для оси Y используем десятые доли мм (×10), как и в статистике
//   - Цвета:
//       дождь — индиго (0x4B0082)
//       снег  — белый  (0xFFFFFF)
// ==========================================================
static void fill_small_rain_chart(uint8_t used)
{
    lv_obj_t *ch = objects.chart_rain; // Малый график осадков
    if (!ch)
        return; // Нет графика — выходим
    if (used == 0)
        return; // Нет данных — выходим

    // 1) Очищаем серии, но создадим сейчас ДВЕ серии вместо одной.
    //    Поэтому не используем create_small_single_series(),
    //    а сделаем частичную копию логики.

    // Удаляем все старые серии
    lv_chart_series_t *ser = lv_chart_get_series_next(ch, nullptr);
    while (ser)
    {
        lv_chart_series_t *next = lv_chart_get_series_next(ch, ser);
        lv_chart_remove_series(ch, ser);
        ser = next;
    }

    // Выставляем количество точек
    lv_chart_set_point_count(ch, used);

    // 2) Добавляем две серии:
    //    - серию для дождя
    //    - серию для снега
    lv_chart_series_t *ser_rain = lv_chart_add_series(
        ch,
        lv_color_hex(0x4B0082), // Индиго для дождя
        LV_CHART_AXIS_PRIMARY_Y);

    lv_chart_series_t *ser_snow = lv_chart_add_series(
        ch,
        lv_color_hex(0xFFFFFF), // Белый для снега
        LV_CHART_AXIS_PRIMARY_Y);

    if (!ser_rain || !ser_snow) // Если хотя бы одну серию не смогли создать —
        return;                 // выходим

    // 3) Заполняем обе серии в тех же единицах, что и ось Y: 0.1 мм
    for (uint8_t i = 0; i < used; ++i)
    {
        float r = gFc_rainMM[i]; // Дождь в мм
        float s = gFc_snowMM[i]; // Снег в мм

        int16_t r10 = (int16_t)lroundf(r * 10.0f); // Дождь в десятых долях мм
        int16_t s10 = (int16_t)lroundf(s * 10.0f); // Снег в десятых долях мм

        lv_chart_set_value_by_id(ch, ser_rain, i, r10); // Точка дождя
        lv_chart_set_value_by_id(ch, ser_snow, i, s10); // Точка снега
    }
}

// ==========================================================
//   ПРОРИСОВКА ВСЕХ МАЛЫХ ГРАФИКОВ (ЛИНИИ ДАННЫХ)
//   - Использует текущие gFc_* (до 24 точек)
//   - Предполагается, что диапазоны и MIN/AVG/MAX уже расставлены
// ==========================================================
static void charts_fill_small_all()
{
    if (gFcCount <= 0) // Если вообще нет данных прогноза —
        return;        // выходим

    uint8_t used = 0; // Число реально используемых точек

    if (gFcCount >= CHART_POINTS_MAX) // Если точек больше либо равно 24
        used = CHART_POINTS_MAX;      // берём только первые 24
    else
        used = (uint8_t)gFcCount; // иначе берём всё, что есть

    // --- Температура ---
    fill_small_temperature_chart(used); // Рисуем линию температуры

    // --- Влажность ---
    fill_small_humidity_chart(used); // Рисуем линию влажности

    // --- Давление ---
    fill_small_pressure_chart(used); // Рисуем линию давления (мм рт. ст.)

    // --- Осадки ---
    fill_small_rain_chart(used); // Рисуем две линии: дождь (индиго) и снег (белый)
}

// ==========================================================
//   ИНИЦИАЛИЗАЦИЯ МАЛЫХ ГРАФИКОВ (ВЫЗЫВАЕТСЯ ИЗ waveshare.cpp)
//   ТОЛЬКО 3-ДНЕВЫЕ МАЛЫЕ ГРАФИКИ НА ГЛАВНОМ ЭКРАНЕ
// ==========================================================
void charts_begin_and_fill_once()
{
    // 1) Разметка всех малых графиков:
    //   - считаем min/avg/max по массивам gFc_* (3 дня, до 24 точек),
    //   - настраиваем диапазон по Y,
    //   - выводим цифры MAX/AVG/MIN слева внутри графика.
    charts_layout_small_all();

    // 2) Прорисовка самих линий данных (температура, влажность, давление, дождь/снег)
    charts_fill_small_all();
}
