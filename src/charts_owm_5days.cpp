
#include "vars.h"          // глобальные массивы прогноза: gFc_temp[], gFcCount и др.
#include "ui/screens.h"    // структура objects.* с указателями на виджеты
#include "ui/ui.h"         // корневые объекты интерфейса EEZ Studio
#include <lvgl.h>          // виджеты LVGL
#include <Arduino.h>       // для типов Arduino / отладочного вывода
#include <math.h>          // floorf / ceilf / lroundf
#include <stdlib.h>
#include <stdio.h>         // snprintf
#include <time.h>          // struct tm, localtime_r

#include "charts_owm_5days.h"   // наш заголовок
#include "ui/fonts.h"           // ui_font_monomakh

// --------------------------
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
// --------------------------

// ======================================================================
//  ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ: СТУПЕНЧАТАЯ ШКАЛА ТЕМПЕРАТУРЫ
// ----------------------------------------------------------------------
//  Возвращает верхний предел шкалы ПО МОДУЛЮ.
//  Примеры:
//    до 10  → 10
//    до 20  → 20
//    до 30  → 30
//    до 50  → 50
//    дальше → округление вверх по 10
// ======================================================================
static int16_t pick_temp_axis_abs_max_5d(int16_t absMax) {
    if (absMax <= 10) return 10;   // -10 .. +10
    if (absMax <= 20) return 20;   // -20 .. +20
    if (absMax <= 30) return 30;   // -30 .. +30
    if (absMax <= 50) return 50;   // -50 .. +50

    return (int16_t)(((absMax + 9) / 10) * 10); // дальше шаг 10 градусов
}

// ======================================================================
//  ФУНКЦИЯ ВЫЧИСЛЕНИЯ ДИАПАЗОНА ТЕМПЕРАТУРЫ ДЛЯ БОЛЬШОГО ГРАФИКА НА 5 ДНЕЙ
// ----------------------------------------------------------------------
//  Аккуратно вычисляем минимальную и максимальную температуру,
//  чтобы подобрать диапазон оси Y под все 5 дней так, чтобы линия
//  доходила до нижней и верхней границы графика.
//
//  Важно:
//  - Температуру сначала округляем до целого (как в точках графика),
//    и уже по этим значениям ищем min/max.
//  - Если все точки одинаковые, принудительно расширяем диапазон
//    на 1 градус, чтобы график не превратился в прямую.
// ======================================================================
// ======================================================================
//  ФУНКЦИЯ ВЫЧИСЛЕНИЯ ДИАПАЗОНА ТЕМПЕРАТУРЫ ДЛЯ БОЛЬШОГО ГРАФИКА НА 5 ДНЕЙ
// ----------------------------------------------------------------------
//  Новая логика без добавления новых UI-объектов:
//  - Температуру сначала округляем до целого (как в точках графика).
//  - Ищем максимальное отклонение от нуля по модулю.
//  - Ось Y делаем симметричной относительно нуля.
//  - Верх/низ выбираем ступенчато: ±10, ±20, ±30, ±50, дальше шаг 10.
// ======================================================================
static void find_temp_range_5d(int16_t &out_min, int16_t &out_max) {
    // Если данных нет — ставим безопасный симметричный диапазон -10..+10
    if (gFcCount == 0) {
        out_min = -10;
        out_max = 10;
        return;
    }

    // Ограничиваемся максимум 40 точками (5 суток по 8 шагов по 3 часа)
    uint16_t used = gFcCount;
    if (used > 40) {
        used = 40;
    }

    // Стартовые min/max берём из ПЕРВОЙ точки, уже после округления до °C
    int16_t mn = (int16_t)lroundf(gFc_temp[0]);  // ближайший целый градус
    int16_t mx = mn;

    // Перебираем все точки и ищем min/max уже в целых значениях
    for (uint16_t i = 1; i < used; ++i) {
        int16_t v = (int16_t)lroundf(gFc_temp[i]);  // округляем температуру
        if (v < mn) mn = v;
        if (v > mx) mx = v;
    }

    // Ищем максимальное отклонение от нуля по модулю
    int16_t abs_mn = (mn < 0) ? (int16_t)(-mn) : mn;
    int16_t abs_mx = (mx < 0) ? (int16_t)(-mx) : mx;
    int16_t abs_max = (abs_mn > abs_mx) ? abs_mn : abs_mx;

    // Подбираем ступень шкалы
    int16_t axis_abs_max = pick_temp_axis_abs_max_5d(abs_max);

    out_min = (int16_t)(-axis_abs_max);   // нижняя граница оси Y
    out_max = axis_abs_max;               // верхняя граница оси Y
}

// ======================================================================
//  ОБНОВЛЕНИЕ ПОДПИСЕЙ УРОВНЕЙ ТЕМПЕРАТУРЫ (level_1..level_10)
// ----------------------------------------------------------------------
//  level_1 — самый нижний уровень (y_min),
//  level_10 — самый верхний уровень (y_max).
//  Между ними равномерно распределяем значения.
// ======================================================================
static void update_temp_level_labels_5d(int16_t y_min, int16_t y_max) {
    // Если хотя бы нижней подписи нет — считаем, что экран ещё не создан
    if (!objects.level_1) {
        return;
    }

    // 10 подписей → 9 интервалов между ними
    const int levels = 10;
    float step = (float)(y_max - y_min) / (float)(levels - 1);

    char buf[16];

    for (int i = 0; i < levels; ++i) {
        // Вычисляем значение для данного уровня
        float v = (float)y_min + step * (float)i;
        int val = (int)lroundf(v);

        // Форматируем строку вида "12°C"
        snprintf(buf, sizeof(buf), "%d%cC", val, 0xB0);  // 0xB0 — символ "°"

        lv_obj_t *lbl = nullptr;
        switch (i) {
            case 0: lbl = objects.level_1;  break;
            case 1: lbl = objects.level_2;  break;
            case 2: lbl = objects.level_3;  break;
            case 3: lbl = objects.level_4;  break;
            case 4: lbl = objects.level_5;  break;
            case 5: lbl = objects.level_6;  break;
            case 6: lbl = objects.level_7;  break;
            case 7: lbl = objects.level_8;  break;
            case 8: lbl = objects.level_9;  break;
            case 9: lbl = objects.level_10; break;
        }

        if (lbl) {
            lv_label_set_text(lbl, buf);
        }
    }
}

// ======================================================================
//  КОРОТКИЕ РУССКИЕ НАЗВАНИЯ ДНЕЙ НЕДЕЛИ ДЛЯ ВЕРХНИХ ПОДПИСЕЙ
// ----------------------------------------------------------------------
//  tm_wday: 0 = воскресенье, 1 = понедельник, ... 6 = суббота
// ======================================================================
static const char *SHORT_WDAY_RU[7] = {
    "вс", "пн", "вт", "ср", "чт", "пт", "сб"
};

// Очистка подписей дней (day_1..day_5)
static void clear_day_labels_5d() {
    if (objects.day_1) lv_label_set_text(objects.day_1, "");
    if (objects.day_2) lv_label_set_text(objects.day_2, "");
    if (objects.day_3) lv_label_set_text(objects.day_3, "");
    if (objects.day_4) lv_label_set_text(objects.day_4, "");
    if (objects.day_5) lv_label_set_text(objects.day_5, "");
}

// ======================================================================
//  ОБНОВЛЕНИЕ ВЕРХНИХ ПОДПИСЕЙ ДНЕЙ (day_1..day_5) ПО gFc_dt[]
// ----------------------------------------------------------------------
//  Берём массив временных меток прогноза, ищем уникальные календарные дни
//  и заполняем day_1..day_5 строками вида "04 пт".
// ======================================================================
static void update_day_labels_5d() {
    // Если нет хотя бы первой подписи — экран ещё не создан
    if (!objects.day_1) return;

    // Если нет данных — чистим подписи и выходим
    if (gFcCount <= 0) {
        clear_day_labels_5d();
        return;
    }

    // Ограничиваемся максимум 40 точками (5 дней по 8 трёхчасовых шагов)
    uint16_t used = gFcCount;
    if (used > 40) used = 40;

    int last_day = -1;   // предыдущий календарный день месяца
    int label_idx = 0;   // 0..4 → day_1..day_5

    char buf[16];

    for (uint16_t i = 0; i < used && label_idx < 5; ++i) {
        // Время точки прогноза в UNIX
        time_t t = (time_t)gFc_dt[i];

        // Переводим в локальное время (таймзона уже настроена через configTime)
        struct tm tm_local;
        localtime_r(&t, &tm_local);

        int day = tm_local.tm_mday;

        // Если день не изменился — пропускаем (это всё ещё тот же день)
        if (day == last_day) continue;
        last_day = day;

        // Формируем подпись вида "04 пт"
        const char *wname = SHORT_WDAY_RU[tm_local.tm_wday];
        snprintf(buf, sizeof(buf), "%02d %s", day, wname);

        // Выбираем нужный label по индексу
        lv_obj_t *lbl = nullptr;
        switch (label_idx) {
            case 0: lbl = objects.day_1; break;
            case 1: lbl = objects.day_2; break;
            case 2: lbl = objects.day_3; break;
            case 3: lbl = objects.day_4; break;
            case 4: lbl = objects.day_5; break;
        }

        if (lbl) {
            lv_label_set_text(lbl, buf);
        }

        ++label_idx;
    }

    // Если дней оказалось меньше 5 — оставшиеся подписи чистим
    while (label_idx < 5) {
        lv_obj_t *lbl = nullptr;
        switch (label_idx) {
            case 0: lbl = objects.day_1; break;
            case 1: lbl = objects.day_2; break;
            case 2: lbl = objects.day_3; break;
            case 3: lbl = objects.day_4; break;
            case 4: lbl = objects.day_5; break;
        }
        if (lbl) lv_label_set_text(lbl, "");
        ++label_idx;
    }
}


























// ------------------------------------------
// ОСНОВНАЯ ФУНКЦИЯ: ГРАФИК ТЕМПЕРАТУРЫ НА 5 ДНЕЙ (40 ТОЧЕК)
// ------------------------------------------
//  - По X: 5 дней × 8 трёхчасовок = 40 слотов.
//  - Мы НЕ растягиваемся на 120 точек.
//  - Первая точка ставится с учётом времени:
//        hour0 = час первой точки (0..23)
//        offset40 = hour0 / 3  (0..7)
//    Если первый прогноз на 17:00 → hour0=17 → offset40=5,
//    и первая точка идёт в слот 5, дальше подряд: 6,7,8...
//    пока не кончатся данные или 40 слотов.
// ------------------------------------------
void chart_temperature() {
    // 1) Берём общий большой график с экрана "screen_chart"
    lv_obj_t *ch = objects.chart_big;            // единый большой график
    if (!ch) {                                   // если экран ещё не создан —
        return;                                  // тихо выходим
    }

    // 2) Удаляем старые серии графика (если что-то уже рисовали)
    lv_chart_series_t *ser = lv_chart_get_series_next(ch, NULL);  // первая серия
    while (ser) {                                                 // пока есть серия
        lv_chart_series_t *next = lv_chart_get_series_next(ch, ser); // запоминаем следующую
        lv_chart_remove_series(ch, ser);                          // удаляем текущую
        ser = next;                                               // переходим к следующей
    }

    // 3) Настройка графика: линейный график + видимая линия
    lv_chart_set_type(ch, LV_CHART_TYPE_LINE);   // рисуем линейный график

    // Толщина линии, чтобы не было "одни точки"
    lv_obj_set_style_line_width(
        ch,                                      // объект графика
        4,                                       // толщина линии (4 px)
        LV_PART_ITEMS | LV_STATE_DEFAULT
    );

    // Линия полностью непрозрачная
    lv_obj_set_style_line_opa(
        ch,                                      // объект графика
        LV_OPA_COVER,                            // полная непрозрачность
        LV_PART_ITEMS | LV_STATE_DEFAULT
    );

    // 10 горизонтальных линий (температура),
    // 6 вертикальных линий → 5 «столбцов» по дням
    lv_chart_set_div_line_count(
        ch,
        10,                                      // горизонтальные
        6                                        // вертикальные
    );

    // 4) Проверяем количество точек прогноза
    uint16_t used = gFcCount;                    // фактическое количество точек
    if (used == 0) {                             // нет данных —
        return;                                  // выходим
    }
    if (used > 40) {                             // максимум 40 точек (5×8)
        used = 40;
    }

    // 5) Диапазон по Y
    int16_t y_min = 0;
    int16_t y_max = 1;
    find_temp_range_5d(y_min, y_max);            // аккуратно считаем min/max

    lv_chart_set_range(                          // задаём ось Y
        ch,
        LV_CHART_AXIS_PRIMARY_Y,
        y_min,
        y_max
    );

    // 6) Обновляем подписи уровней слева
    update_temp_level_labels_5d(y_min, y_max);

    // 7) Обновляем подписи дней сверху
    update_day_labels_5d();

    // 8) Ось X: фиксированные 40 слотов
    const int TOTAL_POINTS = 40;
    lv_chart_set_point_count(ch, TOTAL_POINTS);  // говорим графику «40 точек»

    // 9) Создаём новую серию для температуры
    ser = lv_chart_add_series(
        ch,                                      // график
        lv_palette_main(LV_PALETTE_RED),         // цвет линии
        LV_CHART_AXIS_PRIMARY_Y                  // основная ось Y
    );

    // 10) Изначально везде «нет данных»
    for (int i = 0; i < TOTAL_POINTS; ++i) {
        ser->y_points[i] = LV_CHART_POINT_NONE;
    }

    // 11) Смещение первой точки в 40-слотовой сетке
    int offset40 = 0;                            // 0..7
    if (gFcCount > 0) {
        time_t t0 = gFc_dt[0];                   // время первой точки
        struct tm tm0;
        localtime_r(&t0, &tm0);                  // локальное время

        int hour = tm0.tm_hour;                  // час 0..23 (OWM даёт 0,3,6,...,21)
        offset40 = hour / 3;                     // 8 трёхчасовок: 0..7

        if (offset40 < 0) offset40 = 0;
        if (offset40 > 7) offset40 = 7;
    }

    // 12) Заполняем слоты 0..39 данными, начиная с offset40
    for (uint16_t i = 0; i < used; ++i) {
        int idx = offset40 + (int)i;             // позиция точки на оси X

        // Если вышли за пределы 40 — дальше не рисуем
        if (idx >= TOTAL_POINTS) break;

        // Округляем температуру до целого
        int16_t temp_i = (int16_t)lroundf(gFc_temp[i]);

        // Сохраняем в нужный слот
        ser->y_points[idx] = (lv_coord_t)temp_i;
    }

    // 13) Обновляем график
    lv_chart_refresh(ch);
}


















/// ======================================================================
//  ОБНОВЛЕНИЕ ПОДПИСЕЙ УРОВНЕЙ ДЛЯ ВЛАЖНОСТИ (0..100 %)
// ----------------------------------------------------------------------
//  level_1  — нижний уровень (около 0%)
//  level_10 — верхний уровень (около 100%)
//  Между ними равномерно распределяем значения.
// ======================================================================
static void update_hum_level_labels_5d(int16_t y_min, int16_t y_max) {
    // проверяем, есть ли вообще первый лейбл; если его нет — считаем, что экран не создан
    if (!objects.level_1) return;                        // выходим, чтобы не ловить крэши

    const int levels = 10;                               // всего 10 уровней (level_1..level_10)

    // шаг между уровнями по значению (в процентах)
    float step = 0.0f;                                   // сюда запишем шаг
    if (levels > 1) {                                    // защита от деления на ноль
        step = (float)(y_max - y_min) / (float)(levels - 1);
    }

    char buf[16];                                        // буфер под текст "NN%"

    // пробегаем по всем уровням 0..9
    for (int i = 0; i < levels; ++i) {
        // вычисляем значение в процентах для текущего уровня
        float v = (float)y_min + step * (float)i;        // значение в плавающей точке
        int val = (int)lroundf(v);                       // округляем до целого

        // на всякий случай ограничиваем 0..100
        if (val < 0)   val = 0;                          // ниже 0 не даём уйти
        if (val > 100) val = 100;                        // выше 100 тоже не даём

        // формируем строку "NN%"
        snprintf(buf, sizeof(buf), "%d%%", val);         // записываем текст в buf

        lv_obj_t *lbl = nullptr;                         // сюда выберем нужный label

        // выбираем конкретный lv_label по индексу i
        switch (i) {
            case 0: lbl = objects.level_1;  break;       // самый нижний
            case 1: lbl = objects.level_2;  break;
            case 2: lbl = objects.level_3;  break;
            case 3: lbl = objects.level_4;  break;
            case 4: lbl = objects.level_5;  break;
            case 5: lbl = objects.level_6;  break;
            case 6: lbl = objects.level_7;  break;
            case 7: lbl = objects.level_8;  break;
            case 8: lbl = objects.level_9;  break;
            case 9: lbl = objects.level_10; break;       // самый верхний
        }

        // если этот label реально существует — обновляем текст
        if (lbl) {
            lv_label_set_text(lbl, buf);                 // ставим строку "NN%"
        }
    }
}

// ------------------------------------------
//  ГЛАВНАЯ ФУНКЦИЯ: ГРАФИК ВЛАЖНОСТИ НА 5 ДНЕЙ (40 ТОЧЕК)
// ------------------------------------------
//  ВАЖНО:
//  - Ось Y всегда 0..100 % (никакого автоподбора).
//  - По X — 5 дней × 8 трёхчасовок = 40 слотов.
//  - Смещение первой точки зависит от часа первой метки gFc_dt[0].
// ------------------------------------------
void chart_humidity() {
    // 1) Берём общий большой график, который уже есть на экране
    lv_obj_t *ch = objects.chart_big;                    // указатель на lv_chart
    if (!ch) return;                                     // если экран ещё не создан — выходим

    // 2) Удаляем все старые серии из графика, чтобы не смешивались режимы
    lv_chart_series_t *ser = lv_chart_get_series_next(ch, NULL); // берём первую серию
    while (ser) {                                        // пока серии ещё есть
        lv_chart_series_t *next = lv_chart_get_series_next(ch, ser); // запоминаем следующую
        lv_chart_remove_series(ch, ser);                 // удаляем текущую серию
        ser = next;                                      // переходим к следующей
    }

    // 3) Настраиваем тип графика и стиль линий
    lv_chart_set_type(ch, LV_CHART_TYPE_LINE);           // используем линейный график

    // Толщина линии (чтобы линия была хорошо видна)
    lv_obj_set_style_line_width(
        ch,                                              // объект графика
        4,                                               // толщина линии 4 пикселя
        LV_PART_ITEMS | LV_STATE_DEFAULT                 // стиль применяется к линиям точек
    );

    // Полная непрозрачность линии
    lv_obj_set_style_line_opa(
        ch,                                              // объект графика
        LV_OPA_COVER,                                    // линия полностью непрозрачная
        LV_PART_ITEMS | LV_STATE_DEFAULT
    );

    // Количество линий сетки: 10 горизонтальных, 6 вертикальных
    lv_chart_set_div_line_count(
        ch,
        10,                                              // 10 горизонтальных линий (по влажности)
        6                                                // 6 вертикальных (5 столбцов по дням)
    );

    // 4) Проверяем, есть ли вообще точки прогноза
    uint16_t used = gFcCount;                            // фактическое количество точек
    if (used == 0) return;                               // если данных нет — выходим
    if (used > 40) used = 40;                            // ограничиваем максимумом 40 точек

    // 5) Фиксированный диапазон по Y для влажности: 0..100 %
    const int16_t y_min = 0;                             // нижняя граница шкалы
    const int16_t y_max = 100;                           // верхняя граница шкалы

    // Задаём этот диапазон графику
    lv_chart_set_range(
        ch,
        LV_CHART_AXIS_PRIMARY_Y,                         // основная ось Y
        y_min,
        y_max
    );

    // 6) Обновляем подписи уровней слева (level_1..level_10) в процентах
    update_hum_level_labels_5d(y_min, y_max);            // делаем шкалу 0..100 %

    // 7) Обновляем верхние подписи дней (day_1..day_5) по gFc_dt[]
    update_day_labels_5d();                              // дни недели и числа наверху

    // 8) По оси X мы жёстко работаем с 40 слотами
    const int TOTAL_POINTS = 40;                         // 5 дней × 8 шагов по 3 часа
    lv_chart_set_point_count(
        ch,
        TOTAL_POINTS                                     // говорим графику: "у тебя 40 точек"
    );

    // 9) Создаём новую серию для влажности
    ser = lv_chart_add_series(
        ch,                                              // в этом графике
        lv_palette_main(LV_PALETTE_TEAL),                // бирюзовый цвет линии влажности
        LV_CHART_AXIS_PRIMARY_Y                          // привязываем к основной оси Y
    );

    // 10) Сначала помечаем все 40 слотов как "нет данных"
    for (int i = 0; i < TOTAL_POINTS; ++i) {
        ser->y_points[i] = LV_CHART_POINT_NONE;          // специальное значение LVGL "нет точки"
    }

    // 11) Вычисляем смещение первой точки по времени (чтобы совпадать с температурой)
    int offset40 = 0;                                    // смещение слева (0..7)
    if (gFcCount > 0) {                                  // если есть хотя бы одна точка
        time_t t0 = gFc_dt[0];                           // берём время первой точки прогноза
        struct tm tm0;                                   // структура для локального времени
        localtime_r(&t0, &tm0);                          // переводим UNIX-время в локальное

        int hour = tm0.tm_hour;                          // час 0..23 (OWM даёт 0,3,6,...,21)
        offset40 = hour / 3;                             // делим на 3 часа → 0..7 слотов

        if (offset40 < 0) offset40 = 0;                  // защита: ниже 0 не даём
        if (offset40 > 7) offset40 = 7;                  // защита: выше 7 не даём
    }

    // 12) Заполняем реальные точки влажности в 40-слотовую сетку
    for (uint16_t i = 0; i < used; ++i) {                // перебираем все доступные точки прогноза
        int idx = offset40 + (int)i;                     // вычисляем индекс слота 0..39

        if (idx >= TOTAL_POINTS) break;                  // если вышли за 40 — прекращаем

        // берём влажность из массива прогноза (0..100 %)
        int16_t hum_i = (int16_t)gFc_humidity[i];        // приводим к int16_t

        // на всякий случай ограничиваем в пределах 0..100
        if (hum_i < 0)   hum_i = 0;                      // не ниже 0 %
        if (hum_i > 100) hum_i = 100;                    // не выше 100 %

        // записываем точку в нужный слот
        ser->y_points[idx] = (lv_coord_t)hum_i;          // сохраняем значение во внутренний буфер графика
    }

    // 13) Обновляем график, чтобы все изменения отрисовались на экране
    lv_chart_refresh(ch);                                // перерисовка графика
}










// ======================================================================
//   ОБНОВЛЕНИЕ ПОДПИСЕЙ УРОВНЕЙ ДЛЯ ДАВЛЕНИЯ (мм рт. ст.)
// ----------------------------------------------------------------------
//   level_1  — нижняя граница (min)
//   level_10 — верхняя граница (max)
//   Значения равномерно распределяются между y_min и y_max (в мм рт. ст.).
// ======================================================================
static void update_press_level_labels_5d(int16_t y_min, int16_t y_max)
{
    // Если хотя бы нижнего лейбла нет — считаем, что экран ещё не создан
    if (!objects.level_1) return;

    const int levels = 10;                                  // всего 10 уровней
    float step = 0.0f;                                      // шаг между уровнями

    if (levels > 1) {
        step = (float)(y_max - y_min) / (float)(levels - 1);
    }

    char buf[20];                                           // буфер под строку "760"

    for (int i = 0; i < levels; ++i) {
        float v = (float)y_min + step * (float)i;           // значение в плавающей точке
        int   val = (int)lroundf(v);                        // округляем до целого (мм рт. ст.)

        snprintf(buf, sizeof(buf), "%d", val);              // "760"

        lv_obj_t *lbl = nullptr;                            // выбираем нужный label

        switch (i) {
            case 0: lbl = objects.level_1;  break;
            case 1: lbl = objects.level_2;  break;
            case 2: lbl = objects.level_3;  break;
            case 3: lbl = objects.level_4;  break;
            case 4: lbl = objects.level_5;  break;
            case 5: lbl = objects.level_6;  break;
            case 6: lbl = objects.level_7;  break;
            case 7: lbl = objects.level_8;  break;
            case 8: lbl = objects.level_9;  break;
            case 9: lbl = objects.level_10; break;
        }

        if (lbl) {
            lv_label_set_text(lbl, buf);                    // ставим текст на подпись
        }
    }
}

// ======================================================================
//   ПОИСК ДИАПАЗОНА ДАВЛЕНИЯ В ММ РТ. СТ. (как у температуры)
// ----------------------------------------------------------------------
//   gFc_pressure[] — в hPa, переводим в мм рт. ст. через HPA_TO_MMHG_LOCAL.
//   Работаем максимум с 40 точками (5 дней × 8 трёхчасовок).
// ======================================================================
static void find_press_range_5d(int16_t &out_min, int16_t &out_max)
{
    if (gFcCount == 0) {                                    // нет данных — безопасный диапазон
        out_min = 0;
        out_max = 1;
        return;
    }

    uint16_t used = gFcCount;                               // сколько точек реально
    if (used > 40) used = 40;                               // режем до 40

    // Старт: берём первую точку, сразу переводим из hPa → мм рт. ст.
    int16_t mn = (int16_t)lround(
        gFc_pressure[0] * HPA_TO_MMHG_LOCAL
    );
    int16_t mx = mn;

    for (uint16_t i = 1; i < used; ++i) {
        // Переводим каждую точку давления в мм рт. ст.
        int16_t v = (int16_t)lround(
            gFc_pressure[i] * HPA_TO_MMHG_LOCAL
        );

        if (v < mn) mn = v;
        if (v > mx) mx = v;
    }

    // Если всё давление одинаковое — слегка расширяем диапазон
    if (mn >= mx) {
        mx = mn + 1;
    }

    out_min = mn;                                           // нижняя граница (мм рт. ст.)
    out_max = mx;                                           // верхняя граница (мм рт. ст.)
}

// ======================================================================
//   ГЛАВНАЯ ФУНКЦИЯ: ГРАФИК ДАВЛЕНИЯ НА 5 ДНЕЙ (В ММ РТ. СТ.)
// ----------------------------------------------------------------------
//   - X: 5 дней × 8 трёхчасовок = 40 слотов.
//   - Y: авто-диапазон по данным, но в мм рт. ст.
//   - Смещение первой точки по времени — как у температуры.
// ======================================================================
void chart_pressure()
{
    lv_obj_t *ch = objects.chart_big;                       // общий большой график
    if (!ch) return;                                        // экран ещё не создан — выходим

    // 1) Удаляем все старые серии, чтобы не мешались режимы
    lv_chart_series_t *ser = lv_chart_get_series_next(ch, NULL);
    while (ser) {
        lv_chart_series_t *next = lv_chart_get_series_next(ch, ser);
        lv_chart_remove_series(ch, ser);
        ser = next;
    }

    // 2) Настраиваем тип графика и стиль линий
    lv_chart_set_type(ch, LV_CHART_TYPE_LINE);              // линейный график

    lv_obj_set_style_line_width(
        ch,
        4,                                                  // толщина линии 4 пикселя
        LV_PART_ITEMS | LV_STATE_DEFAULT
    );

    lv_obj_set_style_line_opa(
        ch,
        LV_OPA_COVER,                                       // линия полностью непрозрачная
        LV_PART_ITEMS | LV_STATE_DEFAULT
    );

    // Сетка: 10 горизонтальных (давление), 6 вертикальных (5 дней)
    lv_chart_set_div_line_count(
        ch,
        10,
        6
    );

    // 3) Проверяем наличие точек прогноза
    uint16_t used = gFcCount;
    if (used == 0) return;
    if (used > 40) used = 40;

    // 4) Считаем диапазон давления в мм рт. ст.
    int16_t y_min = 0;
    int16_t y_max = 1;
    find_press_range_5d(y_min, y_max);

    // Задаём диапазон по оси Y
    lv_chart_set_range(
        ch,
        LV_CHART_AXIS_PRIMARY_Y,
        y_min,
        y_max
    );

    // 5) Подписи слева (level_1..level_10) — в мм рт. ст.
    update_press_level_labels_5d(y_min, y_max);

    // 6) Верхние подписи дней (day_1..day_5)
    update_day_labels_5d();

    // 7) Ось X: фиксированные 40 слотов
    const int TOTAL_POINTS = 40;
    lv_chart_set_point_count(ch, TOTAL_POINTS);

    // 8) Добавляем серию давления (мм рт. ст.), цвет — INDIGO
    ser = lv_chart_add_series(
        ch,
        lv_palette_main(LV_PALETTE_INDIGO),
        LV_CHART_AXIS_PRIMARY_Y
    );

    // Изначально все точки помечаем как "нет данных"
    for (int i = 0; i < TOTAL_POINTS; ++i) {
        ser->y_points[i] = LV_CHART_POINT_NONE;
    }

    // 9) Смещение первой точки по времени (как у температуры)
    int offset40 = 0;
    if (gFcCount > 0) {
        time_t t0 = gFc_dt[0];                              // время первой точки
        struct tm tm0;
        localtime_r(&t0, &tm0);                             // в локальное время

        int hour = tm0.tm_hour;                             // час 0..23
        offset40 = hour / 3;                                // 3-часовые слоты → 0..7

        if (offset40 < 0) offset40 = 0;
        if (offset40 > 7) offset40 = 7;
    }

    // 10) Заполняем реальные значения давления в мм рт. ст.
    for (uint16_t i = 0; i < used; ++i) {
        int idx = offset40 + (int)i;                        // позиция на оси X
        if (idx >= TOTAL_POINTS) break;                     // вышли за 40 — стоп

        // Давление из OWM в hPa → переводим в мм рт. ст.
        float   p_hpa = (float)gFc_pressure[i];
        int16_t p_mm  = (int16_t)lround(
            p_hpa * (float)HPA_TO_MMHG_LOCAL
        );

        ser->y_points[idx] = (lv_coord_t)p_mm;              // записываем точку в серию
    }

    // 11) Перерисовываем график
    lv_chart_refresh(ch);
}












// ======================================================================
//  ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ: СТУПЕНЧАТАЯ ШКАЛА ОСАДКОВ
// ----------------------------------------------------------------------
//  Работаем в десятых долях мм (0.1 мм).
//  Примеры:
//    <= 10.0 мм  → 10.0 мм
//    <= 20.0 мм  → 20.0 мм
//    <= 50.0 мм  → 50.0 мм
//    <= 100.0 мм → 100.0 мм
//    дальше      → округление вверх шагом 50.0 мм
// ======================================================================
static int16_t pick_precip_axis_max10_5d(int16_t mx10)
{
    if (mx10 <= 0)    return 100;   // минимальная шкала = 10.0 мм
    if (mx10 <= 100)  return 100;   // 10.0 мм
    if (mx10 <= 200)  return 200;   // 20.0 мм
    if (mx10 <= 300)  return 300;   // 30.0 мм
    if (mx10 <= 500)  return 500;   // 50.0 мм
    if (mx10 <= 1000) return 1000;  // 100.0 мм

    return (int16_t)(((mx10 + 499) / 500) * 500); // дальше шаг 50.0 мм
}

// ======================================================================
//  ОБНОВЛЕНИЕ ПОДПИСЕЙ УРОВНЕЙ ДЛЯ ОСАДКОВ (RAIN+SNOW)
// ----------------------------------------------------------------------
//  Работает в десятых долях мм (0.1 мм) по оси Y.
//  На лейблах показываем мм с одной цифрой после запятой (например 0.0, 0.5, 1.0).
// ======================================================================
static void update_rain_level_labels_5d(int16_t y_min, int16_t y_max)
{
    // Если нет хотя бы нижнего лейбла — считаем, что экран ещё не создан
    if (!objects.level_1)
        return;

    const int levels = 10;                                  // всего 10 уровней (level_1..level_10)
    float step = 0.0f;                                      // шаг между уровнями в "сырых" единицах (0.1 мм)

    if (levels > 1)                                         // защита от деления на ноль
        step = (float)(y_max - y_min) / (float)(levels - 1);

    char buf[16];                                           // буфер под текст, например "1.2"

    for (int i = 0; i < levels; ++i)                        // пробегаем все уровни 0..9
    {
        float v_raw = (float)y_min + step * (float)i;       // значение в десятых долях мм (raw)
        int   v_i   = (int)lroundf(v_raw);                  // округляем до целого "тиков" (0.1 мм)

        if (v_i < 0)                                        // защита от отрицательных значений
            v_i = 0;

        float mm = (float)v_i / 10.0f;                      // переводим обратно в мм (с десятыми)

        // Формируем строку вида "1.2"
        snprintf(buf, sizeof(buf), "%.1f", (double)mm);

        lv_obj_t *lbl = nullptr;                            // сюда положим указатель нужного лейбла

        switch (i)                                          // выбираем label по индексу
        {
            case 0:  lbl = objects.level_1;  break;
            case 1:  lbl = objects.level_2;  break;
            case 2:  lbl = objects.level_3;  break;
            case 3:  lbl = objects.level_4;  break;
            case 4:  lbl = objects.level_5;  break;
            case 5:  lbl = objects.level_6;  break;
            case 6:  lbl = objects.level_7;  break;
            case 7:  lbl = objects.level_8;  break;
            case 8:  lbl = objects.level_9;  break;
            case 9:  lbl = objects.level_10; break;
        }

        if (lbl)                                            // если лейбл существует
            lv_label_set_text(lbl, buf);                    // ставим текст
    }
}






// ======================================================================
//  ПОИСК ДИАПАЗОНА ДЛЯ ОСАДКОВ НА 5 ДНЕЙ
// ----------------------------------------------------------------------
//  - Минимум всегда 0 (0.0 мм).
//  - Максимум ищем по данным дождя и снега, учитываем только те точки,
//    которые реально попадают в 40-слотовую сетку (с учётом offset).
//  - Единицы: десятые доли мм (0.1 мм).
// ======================================================================

// ======================================================================
//  ПРАВЫЕ ПОДПИСИ (СНЕГ) ДЛЯ ОСАДКОВ
// ----------------------------------------------------------------------
//  Создаёт label'ы справа от графика при первом вызове и обновляет текст.
//  Использует ту же шкалу, что и дождь (y_min/y_max в 0.1 мм).
//  При удалении экрана LV_EVENT_DELETE обнуляет статический массив.
// ======================================================================
static void _snow_labels_del_cb(lv_event_t *e)
{
    lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);
    lv_obj_t **arr = (lv_obj_t **)lv_event_get_user_data(e);
    for (int i = 0; i < 10; i++) {
        if (arr && arr[i] == obj) { arr[i] = NULL; break; }
    }
}

static void update_snow_level_labels_5d(int16_t y_min, int16_t y_max)
{
    const int levels = 10;
    float step = (levels > 1) ? (float)(y_max - y_min) / (float)(levels - 1) : 0.0f;

    static lv_obj_t *labels[10] = {};

    if (!labels[0]) {
        lv_obj_t *parent = lv_obj_get_parent(objects.chart_big);
        for (int i = 0; i < levels; ++i) {
            labels[i] = lv_label_create(parent);
            lv_obj_add_event(labels[i], _snow_labels_del_cb, LV_EVENT_DELETE, labels);
            lv_obj_set_style_text_align(labels[i], LV_TEXT_ALIGN_CENTER, 0);
            lv_obj_set_style_text_font(labels[i], &ui_font_monomakh, 0);
            int y = 463 - i * 48;
            if (y < 25) y = 25;
            lv_obj_set_pos(labels[i], 800, y);
            lv_obj_set_size(labels[i], 60, 17);
            lv_obj_set_style_text_color(labels[i], lv_color_hex(0xFFFFFF), 0);
        }
    }

    char buf[16];
    for (int i = 0; i < levels; ++i) {
        float v_raw = (float)y_min + step * (float)i;
        int   v_i   = (int)lroundf(v_raw);
        if (v_i < 0) v_i = 0;
        float mm = (float)v_i / 10.0f;
        snprintf(buf, sizeof(buf), "%.1f", (double)mm);
        lv_label_set_text(labels[i], buf);
    }
}


// ======================================================================
//  ПОИСК ДИАПАЗОНА ДЛЯ ОСАДКОВ НА 5 ДНЕЙ
// ----------------------------------------------------------------------
//  - Минимум всегда 0 (0.0 мм).
//  - Максимум ищем по максимуму из дождя и снега.
//  - Учитываем только те точки, которые реально попадают в 40-слотовую сетку.
//  - Возвращаем флаги наличия дождя и снега, чтобы не рисовать нулевые серии.
//  - Верхняя граница выбирается ступенчато, чтобы одна капля не выглядела потопом.
// ======================================================================
static void find_rain_range_5d(int16_t &out_min,
                               int16_t &out_max,
                               bool &out_has_rain,
                               bool &out_has_snow)
{
    out_min = 0;                                            // минимум по осадкам — всегда 0 (0.0 мм)
    out_max = 10;                                           // базовый максимум 10 "тиков" = 1.0 мм
    out_has_rain = false;                                   // пока считаем, что дождя нет
    out_has_snow = false;                                   // пока считаем, что снега нет

    if (gFcCount == 0)                                      // если данных нет — применяем минимальную шкалу
    {
        out_max = pick_precip_axis_max10_5d(0);
        return;
    }

    const int TOTAL_POINTS = 40;                            // по оси X всегда 40 слотов
    uint16_t used = gFcCount;                               // сколько точек всего
    if (used > 40)                                          // больше 40 нас не интересует
        used = 40;

    // Считаем смещение первой точки по времени (как в других графиках)
    int offset40 = 0;                                       // смещение 0..7
    {
        time_t t0 = gFc_dt[0];                              // время первой точки прогноза
        struct tm tm0;
        localtime_r(&t0, &tm0);                             // переводим в локальное время

        int hour = tm0.tm_hour;                             // час 0..23
        offset40 = hour / 3;                                // 3-часовые слоты → 0..7

        if (offset40 < 0) offset40 = 0;
        if (offset40 > 7) offset40 = 7;
    }

    int16_t max_tick = 0;                                   // максимум в десятых долях мм

    for (uint16_t i = 0; i < used; ++i)                     // перебираем точки прогноза
    {
        int idx = offset40 + (int)i;                        // индекс слота на оси X

        if (idx >= TOTAL_POINTS)                            // если вылезли за 40 слотов — дальше не имеет смысл
            break;

        int16_t r10 = (int16_t)lroundf(gFc_rainMM[i] * 10.0f); // дождь в 0.1 мм
        int16_t s10 = (int16_t)lroundf(gFc_snowMM[i] * 10.0f); // снег  в 0.1 мм

        if (r10 > 0)                                        // если есть ненулевой дождь
        {
            out_has_rain = true;                            // запоминаем, что дождь надо рисовать
            if (r10 > max_tick)
                max_tick = r10;                             // обновляем общий максимум шкалы
        }

        if (s10 > 0)                                        // если есть ненулевой снег
        {
            out_has_snow = true;                            // запоминаем, что снег надо рисовать
            if (s10 > max_tick)
                max_tick = s10;                             // обновляем общий максимум шкалы
        }
    }

    out_max = pick_precip_axis_max10_5d(max_tick);          // верхняя граница по оси Y (в десятых долях мм)
}








// ======================================================================
//  ГЛАВНАЯ ФУНКЦИЯ: ГРАФИК ОСАДКОВ НА 5 ДНЕЙ (RAIN + SNOW)
// ----------------------------------------------------------------------
//  - По X: 5 дней × 8 трёхчасовок = 40 слотов.
//  - По Y: 0 .. max, где max найден по данным (в 0.1 мм).
//  - Две линии:
//      дождь — индиго,
//      снег  — белый.
// ======================================================================
// ======================================================================
//  ГЛАВНАЯ ФУНКЦИЯ: ГРАФИК ОСАДКОВ НА 5 ДНЕЙ (RAIN + SNOW)
// ----------------------------------------------------------------------
//  - По X: 5 дней × 8 трёхчасовок = 40 слотов.
//  - По Y: 0 .. max, где max выбирается ступенчато (в 0.1 мм).
//  - Две линии:
//      дождь — синий,
//      снег  — белый.
//  - Если дождя или снега нет, соответствующая серия НЕ создаётся.
//  - ВАЖНО: новых label'ов и новой правой шкалы здесь не создаём,
//    чтобы не ломать старую рабочую архитектуру большого графика.
// ======================================================================
void chart_rain()
{
    lv_obj_t *ch = objects.chart_big;                       // общий большой график
    if (!ch)                                                // если экран ещё не создан —
        return;                                             // тихо выходим

    // 1) Удаляем все старые серии (от температуры, давления и т.п.)
    lv_chart_series_t *ser = lv_chart_get_series_next(ch, NULL);
    while (ser)
    {
        lv_chart_series_t *next = lv_chart_get_series_next(ch, ser);
        lv_chart_remove_series(ch, ser);
        ser = next;
    }

    // 2) Тип графика и стиль линии
    lv_chart_set_type(ch, LV_CHART_TYPE_LINE);              // используем линейный график

    lv_obj_set_style_line_width(
        ch,
        4,                                                  // толщина линий 4 пикселя
        LV_PART_ITEMS | LV_STATE_DEFAULT
    );

    lv_obj_set_style_line_opa(
        ch,
        LV_OPA_COVER,                                       // линии полностью непрозрачные
        LV_PART_ITEMS | LV_STATE_DEFAULT
    );

    // 3) Сетка: 10 горизонтальных линий, 6 вертикальных (5 столбцов по дням)
    lv_chart_set_div_line_count(
        ch,
        10,
        6
    );

    // 4) Проверяем наличие данных прогноза
    if (gFcCount == 0)
        return;

    const int TOTAL_POINTS = 40;                            // по X всегда 40 слотов
    uint16_t used = gFcCount;                               // сколько точек реально
    if (used > 40)
        used = 40;

    // 5) Находим диапазон по осадкам: 0 .. max_tick (0.1 мм)
    int16_t y_min = 0;
    int16_t y_max = 10;
    bool hasRain = false;
    bool hasSnow = false;
    find_rain_range_5d(y_min, y_max, hasRain, hasSnow);     // минимум = 0, максимум ступенчатый

    // Задаём диапазон обеих осей Y (дождь — левая, снег — правая)
    lv_chart_set_range(ch, LV_CHART_AXIS_PRIMARY_Y,   y_min, y_max);
    lv_chart_set_range(ch, LV_CHART_AXIS_SECONDARY_Y, y_min, y_max);

    // 6) Обновляем подписи слева (дождь, мм) и справа (снег, мм)
    update_rain_level_labels_5d(y_min, y_max);
    update_snow_level_labels_5d(y_min, y_max);

    // 7) Обновляем верхние подписи дней (day_1..day_5)
    update_day_labels_5d();

    // 8) Готовим график на 40 точек по X
    lv_chart_set_point_count(ch, TOTAL_POINTS);

    // 9) Создаём серии только если по ним есть ненулевые данные
    lv_chart_series_t *ser_rain = nullptr;
    lv_chart_series_t *ser_snow = nullptr;

    if (hasRain)
    {
        ser_rain = lv_chart_add_series(
            ch,
            lv_color_hex(0x4B0082),                  // цвет дождя
            LV_CHART_AXIS_PRIMARY_Y
        );
    }

    if (hasSnow)
    {
        ser_snow = lv_chart_add_series(
            ch,
            lv_color_hex(0xFFFFFF),                  // цвет снега
            LV_CHART_AXIS_SECONDARY_Y               // снег — правая шкала
        );
    }

    // Если ни дождя, ни снега нет — просто обновляем пустой график
    if (!ser_rain && !ser_snow)
    {
        lv_chart_refresh(ch);
        return;
    }

    // 10) Инициализируем все слоты как "нет данных"
    if (ser_rain)
    {
        for (int i = 0; i < TOTAL_POINTS; ++i)
        {
            ser_rain->y_points[i] = LV_CHART_POINT_NONE;
        }
    }

    if (ser_snow)
    {
        for (int i = 0; i < TOTAL_POINTS; ++i)
        {
            ser_snow->y_points[i] = LV_CHART_POINT_NONE;
        }
    }

    // 11) Считаем смещение первой точки по времени (как в других графиках)
    int offset40 = 0;                                       // смещение 0..7
    {
        time_t t0 = gFc_dt[0];                              // время первой точки прогноза
        struct tm tm0;
        localtime_r(&t0, &tm0);                             // в локальное время

        int hour = tm0.tm_hour;                             // 0..23
        offset40 = hour / 3;                                // шаг 3 часа → 0..7

        if (offset40 < 0) offset40 = 0;
        if (offset40 > 7) offset40 = 7;
    }

    // 12) Заполняем значения дождя и снега (в десятых долях мм)
    for (uint16_t i = 0; i < used; ++i)
    {
        int idx = offset40 + (int)i;                        // индекс слота по X
        if (idx >= TOTAL_POINTS)                            // если вышли за 40 слотов —
            break;                                          // выходим из цикла

        int16_t r10 = (int16_t)lroundf(gFc_rainMM[i] * 10.0f); // дождь в 0.1 мм
        int16_t s10 = (int16_t)lroundf(gFc_snowMM[i] * 10.0f); // снег  в 0.1 мм

        if (ser_rain && r10 > 0)
            ser_rain->y_points[idx] = (lv_coord_t)r10;      // пишем дождь в нужный слот

        if (ser_snow && s10 > 0)
            ser_snow->y_points[idx] = (lv_coord_t)s10;      // пишем снег в нужный слот
    }

    // 13) Перерисовываем график
    lv_chart_refresh(ch);
}



