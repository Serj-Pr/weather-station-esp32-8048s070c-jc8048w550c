#pragma once                           // Защитить заголовок от повторного включения
#include <stdint.h>                    // Базовые целочисленные типы

#ifdef __cplusplus
extern "C" {                           // Экспорт в Си для вызова из EEZ Flow
#endif

// === Публичные функции для EEZ Studio (Call C Function) ===
void charts_begin_and_fill_once(); // Инициализация серий, сетка, первая перерисовка «малых»

#ifdef __cplusplus
}
#endif
