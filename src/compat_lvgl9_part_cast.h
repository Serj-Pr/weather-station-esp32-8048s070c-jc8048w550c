// src/compat_lvgl9_part_cast.h
#pragma once
#include <lvgl.h>

// зовём "настоящую" функцию без макроса
static inline lv_opa_t __lv_obj_get_style_opa_alias(const lv_obj_t *obj, lv_part_t part) {
    return lv_obj_get_style_opa(obj, part);
}

// Перекрываем токены в исходниках после этого инклуда.
// Любой второй аргумент (включая 0) принудительно приводим к lv_part_t.
#ifdef lv_obj_get_style_opa
#undef lv_obj_get_style_opa
#endif
#define lv_obj_get_style_opa(obj, part) __lv_obj_get_style_opa_alias((obj), (lv_part_t)(part))
