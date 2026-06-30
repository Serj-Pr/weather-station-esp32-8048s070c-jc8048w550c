#ifndef EEZ_LVGL_UI_IMAGES_H
#define EEZ_LVGL_UI_IMAGES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_img_dsc_t img_img_w_01d;
extern const lv_img_dsc_t img_img_w_01n;
extern const lv_img_dsc_t img_img_w_02d;
extern const lv_img_dsc_t img_img_w_02n;
extern const lv_img_dsc_t img_img_w_03d;
extern const lv_img_dsc_t img_img_w_03n;
extern const lv_img_dsc_t img_img_w_04d;
extern const lv_img_dsc_t img_img_w_04n;
extern const lv_img_dsc_t img_img_w_09d;
extern const lv_img_dsc_t img_img_w_09n;
extern const lv_img_dsc_t img_img_w_10d;
extern const lv_img_dsc_t img_img_w_10n;
extern const lv_img_dsc_t img_img_w_11d;
extern const lv_img_dsc_t img_img_w_11n;
extern const lv_img_dsc_t img_img_w_13d;
extern const lv_img_dsc_t img_img_w_13n;
extern const lv_img_dsc_t img_img_w_50d;
extern const lv_img_dsc_t img_img_w_50n;
extern const lv_img_dsc_t img_1_t2_1;
extern const lv_img_dsc_t img_im_test;
extern const lv_img_dsc_t img_img_l_01d;
extern const lv_img_dsc_t img_img_l_01n;
extern const lv_img_dsc_t img_img_l_02d;
extern const lv_img_dsc_t img_img_l_02n;
extern const lv_img_dsc_t img_img_l_03d;
extern const lv_img_dsc_t img_img_l_03n;
extern const lv_img_dsc_t img_img_l_04d;
extern const lv_img_dsc_t img_img_l_04n;
extern const lv_img_dsc_t img_img_l_09d;
extern const lv_img_dsc_t img_img_l_09n;
extern const lv_img_dsc_t img_img_l_10d;
extern const lv_img_dsc_t img_img_l_10n;
extern const lv_img_dsc_t img_img_l_11d;
extern const lv_img_dsc_t img_img_l_11n;
extern const lv_img_dsc_t img_img_l_13d;
extern const lv_img_dsc_t img_img_l_13n;
extern const lv_img_dsc_t img_img_l_50d;
extern const lv_img_dsc_t img_img_l_50n;
extern const lv_img_dsc_t img_icon_wifi_0;
extern const lv_img_dsc_t img_icon_wifi_1;
extern const lv_img_dsc_t img_icon_wifi_2;
extern const lv_img_dsc_t img_icon_wifi_3;
extern const lv_img_dsc_t img_icon_wifi_4;
extern const lv_img_dsc_t img_co_1;
extern const lv_img_dsc_t img_co_2;
extern const lv_img_dsc_t img_co_3;
extern const lv_img_dsc_t img_co_4;
extern const lv_img_dsc_t img_co_5;
extern const lv_img_dsc_t img_img_;
extern const lv_img_dsc_t img_bask;
extern const lv_img_dsc_t img_bask_f;
extern const lv_img_dsc_t img_bask_n;

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T
typedef struct _ext_img_desc_t {
    const char *name;
    const lv_img_dsc_t *img_dsc;
} ext_img_desc_t;
#endif

extern const ext_img_desc_t images[52];

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_IMAGES_H*/