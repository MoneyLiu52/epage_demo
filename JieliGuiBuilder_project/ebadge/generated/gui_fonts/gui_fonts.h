#ifndef GUIDER_FONTS_H
#define GUIDER_FONTS_H
#ifdef __cplusplus
extern "C" {
#endif

#if LVGL_VERSION_MAJOR == 7
#include "lv_font/lv_font.h"
#else
#include "src/font/lv_font.h"
#endif
#include "../common.h"

extern lv_font_t lv_font_montserratMedium_12;
extern lv_font_t lv_font_montserratMedium_16;
extern lv_font_t lv_font_simsun_12;
extern lv_font_t lv_font_simhei_16;
extern lv_font_t lv_font_simhei_10;
extern lv_font_t lv_font_simhei_12;
extern lv_font_t lv_font_arial_unicode_ms_11;
extern lv_font_t lv_font_arial_unicode_ms_10;
extern lv_font_t lv_font_arial_unicode_ms_12;
extern lv_font_t lv_font_calibri_16;
extern lv_font_t lv_font_simsun_11;
extern lv_font_t lv_font_simsun_10;
extern lv_font_t lv_font_simsun_16;
extern lv_font_t lv_font_batangche_10;
extern lv_font_t lv_font_batangche_12;
extern lv_font_t lv_font_batangche_16;
extern lv_font_t lv_font_tahoma_10;
extern lv_font_t lv_font_tahoma_12;
extern lv_font_t lv_font_tahoma_16;
extern lv_font_t lv_font_simhei_14;
extern lv_font_t lv_font_simsun_22;

#if LV_USE_GUIBUILDER_SIMULATOR && LV_USE_CUSTOM_FONT_FN
extern void init_gui_fonts();
extern void free_gui_fonts();
#else
extern GUI_WEAKREF void init_gui_fonts();
extern GUI_WEAKREF void free_gui_fonts();
#endif

#ifdef __cplusplus
}
#endif
#endif