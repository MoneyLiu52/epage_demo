#include "lvgl.h"
#if LV_USE_GUIBUILDER_SIMULATOR
#include <stdio.h>
#endif
#include "./gui_fonts.h"
#include "../common.h"

lv_font_t lv_font_montserratMedium_12;
lv_font_t * lv_font_montserratMedium_12_ptr;
void lv_font_montserratMedium_12_file()
{
  if (lv_font_montserratMedium_12_ptr != NULL) {
    lv_font_free_bin(lv_font_montserratMedium_12_ptr);
    lv_font_montserratMedium_12_ptr = NULL;
    lv_memset(&lv_font_montserratMedium_12, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_montserratMedium_12_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000000.bin");
#else
  lv_font_montserratMedium_12_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_MONTSERRATMEDIUM_12_BIN_FLASH));
#endif
  if (lv_font_montserratMedium_12_ptr != NULL) {
    lv_font_montserratMedium_12 = *lv_font_montserratMedium_12_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000000.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_MONTSERRATMEDIUM_12_BIN_FLASH));
#endif
    lv_font_montserratMedium_12 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_montserratMedium_16;
lv_font_t * lv_font_montserratMedium_16_ptr;
void lv_font_montserratMedium_16_file()
{
  if (lv_font_montserratMedium_16_ptr != NULL) {
    lv_font_free_bin(lv_font_montserratMedium_16_ptr);
    lv_font_montserratMedium_16_ptr = NULL;
    lv_memset(&lv_font_montserratMedium_16, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_montserratMedium_16_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000001.bin");
#else
  lv_font_montserratMedium_16_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_MONTSERRATMEDIUM_16_BIN_FLASH));
#endif
  if (lv_font_montserratMedium_16_ptr != NULL) {
    lv_font_montserratMedium_16 = *lv_font_montserratMedium_16_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000001.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_MONTSERRATMEDIUM_16_BIN_FLASH));
#endif
    lv_font_montserratMedium_16 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simsun_12;
lv_font_t * lv_font_simsun_12_ptr;
void lv_font_simsun_12_file()
{
  if (lv_font_simsun_12_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_12_ptr);
    lv_font_simsun_12_ptr = NULL;
    lv_memset(&lv_font_simsun_12, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simsun_12_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000002.bin");
#else
  lv_font_simsun_12_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMSUN_12_BIN_FLASH));
#endif
  if (lv_font_simsun_12_ptr != NULL) {
    lv_font_simsun_12 = *lv_font_simsun_12_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000002.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMSUN_12_BIN_FLASH));
#endif
    lv_font_simsun_12 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simhei_16;
lv_font_t * lv_font_simhei_16_ptr;
void lv_font_simhei_16_file()
{
  if (lv_font_simhei_16_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_16_ptr);
    lv_font_simhei_16_ptr = NULL;
    lv_memset(&lv_font_simhei_16, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simhei_16_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000003.bin");
#else
  lv_font_simhei_16_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMHEI_16_BIN_FLASH));
#endif
  if (lv_font_simhei_16_ptr != NULL) {
    lv_font_simhei_16 = *lv_font_simhei_16_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000003.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMHEI_16_BIN_FLASH));
#endif
    lv_font_simhei_16 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simhei_10;
lv_font_t * lv_font_simhei_10_ptr;
void lv_font_simhei_10_file()
{
  if (lv_font_simhei_10_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_10_ptr);
    lv_font_simhei_10_ptr = NULL;
    lv_memset(&lv_font_simhei_10, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simhei_10_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000004.bin");
#else
  lv_font_simhei_10_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMHEI_10_BIN_FLASH));
#endif
  if (lv_font_simhei_10_ptr != NULL) {
    lv_font_simhei_10 = *lv_font_simhei_10_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000004.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMHEI_10_BIN_FLASH));
#endif
    lv_font_simhei_10 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simhei_12;
lv_font_t * lv_font_simhei_12_ptr;
void lv_font_simhei_12_file()
{
  if (lv_font_simhei_12_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_12_ptr);
    lv_font_simhei_12_ptr = NULL;
    lv_memset(&lv_font_simhei_12, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simhei_12_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000005.bin");
#else
  lv_font_simhei_12_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMHEI_12_BIN_FLASH));
#endif
  if (lv_font_simhei_12_ptr != NULL) {
    lv_font_simhei_12 = *lv_font_simhei_12_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000005.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMHEI_12_BIN_FLASH));
#endif
    lv_font_simhei_12 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_arial_unicode_ms_11;
lv_font_t * lv_font_arial_unicode_ms_11_ptr;
void lv_font_arial_unicode_ms_11_file()
{
  if (lv_font_arial_unicode_ms_11_ptr != NULL) {
    lv_font_free_bin(lv_font_arial_unicode_ms_11_ptr);
    lv_font_arial_unicode_ms_11_ptr = NULL;
    lv_memset(&lv_font_arial_unicode_ms_11, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_arial_unicode_ms_11_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000006.bin");
#else
  lv_font_arial_unicode_ms_11_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_ARIAL_UNICODE_MS_11_BIN_FLASH));
#endif
  if (lv_font_arial_unicode_ms_11_ptr != NULL) {
    lv_font_arial_unicode_ms_11 = *lv_font_arial_unicode_ms_11_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000006.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_ARIAL_UNICODE_MS_11_BIN_FLASH));
#endif
    lv_font_arial_unicode_ms_11 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_arial_unicode_ms_10;
lv_font_t * lv_font_arial_unicode_ms_10_ptr;
void lv_font_arial_unicode_ms_10_file()
{
  if (lv_font_arial_unicode_ms_10_ptr != NULL) {
    lv_font_free_bin(lv_font_arial_unicode_ms_10_ptr);
    lv_font_arial_unicode_ms_10_ptr = NULL;
    lv_memset(&lv_font_arial_unicode_ms_10, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_arial_unicode_ms_10_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000007.bin");
#else
  lv_font_arial_unicode_ms_10_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_ARIAL_UNICODE_MS_10_BIN_FLASH));
#endif
  if (lv_font_arial_unicode_ms_10_ptr != NULL) {
    lv_font_arial_unicode_ms_10 = *lv_font_arial_unicode_ms_10_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000007.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_ARIAL_UNICODE_MS_10_BIN_FLASH));
#endif
    lv_font_arial_unicode_ms_10 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_arial_unicode_ms_12;
lv_font_t * lv_font_arial_unicode_ms_12_ptr;
void lv_font_arial_unicode_ms_12_file()
{
  if (lv_font_arial_unicode_ms_12_ptr != NULL) {
    lv_font_free_bin(lv_font_arial_unicode_ms_12_ptr);
    lv_font_arial_unicode_ms_12_ptr = NULL;
    lv_memset(&lv_font_arial_unicode_ms_12, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_arial_unicode_ms_12_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000008.bin");
#else
  lv_font_arial_unicode_ms_12_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_ARIAL_UNICODE_MS_12_BIN_FLASH));
#endif
  if (lv_font_arial_unicode_ms_12_ptr != NULL) {
    lv_font_arial_unicode_ms_12 = *lv_font_arial_unicode_ms_12_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000008.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_ARIAL_UNICODE_MS_12_BIN_FLASH));
#endif
    lv_font_arial_unicode_ms_12 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_calibri_16;
lv_font_t * lv_font_calibri_16_ptr;
void lv_font_calibri_16_file()
{
  if (lv_font_calibri_16_ptr != NULL) {
    lv_font_free_bin(lv_font_calibri_16_ptr);
    lv_font_calibri_16_ptr = NULL;
    lv_memset(&lv_font_calibri_16, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_calibri_16_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000009.bin");
#else
  lv_font_calibri_16_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_CALIBRI_16_BIN_FLASH));
#endif
  if (lv_font_calibri_16_ptr != NULL) {
    lv_font_calibri_16 = *lv_font_calibri_16_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000009.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_CALIBRI_16_BIN_FLASH));
#endif
    lv_font_calibri_16 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simsun_11;
lv_font_t * lv_font_simsun_11_ptr;
void lv_font_simsun_11_file()
{
  if (lv_font_simsun_11_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_11_ptr);
    lv_font_simsun_11_ptr = NULL;
    lv_memset(&lv_font_simsun_11, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simsun_11_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000a.bin");
#else
  lv_font_simsun_11_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMSUN_11_BIN_FLASH));
#endif
  if (lv_font_simsun_11_ptr != NULL) {
    lv_font_simsun_11 = *lv_font_simsun_11_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000a.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMSUN_11_BIN_FLASH));
#endif
    lv_font_simsun_11 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simsun_10;
lv_font_t * lv_font_simsun_10_ptr;
void lv_font_simsun_10_file()
{
  if (lv_font_simsun_10_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_10_ptr);
    lv_font_simsun_10_ptr = NULL;
    lv_memset(&lv_font_simsun_10, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simsun_10_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000b.bin");
#else
  lv_font_simsun_10_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMSUN_10_BIN_FLASH));
#endif
  if (lv_font_simsun_10_ptr != NULL) {
    lv_font_simsun_10 = *lv_font_simsun_10_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000b.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMSUN_10_BIN_FLASH));
#endif
    lv_font_simsun_10 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simsun_16;
lv_font_t * lv_font_simsun_16_ptr;
void lv_font_simsun_16_file()
{
  if (lv_font_simsun_16_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_16_ptr);
    lv_font_simsun_16_ptr = NULL;
    lv_memset(&lv_font_simsun_16, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simsun_16_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000c.bin");
#else
  lv_font_simsun_16_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMSUN_16_BIN_FLASH));
#endif
  if (lv_font_simsun_16_ptr != NULL) {
    lv_font_simsun_16 = *lv_font_simsun_16_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000c.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMSUN_16_BIN_FLASH));
#endif
    lv_font_simsun_16 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_batangche_10;
lv_font_t * lv_font_batangche_10_ptr;
void lv_font_batangche_10_file()
{
  if (lv_font_batangche_10_ptr != NULL) {
    lv_font_free_bin(lv_font_batangche_10_ptr);
    lv_font_batangche_10_ptr = NULL;
    lv_memset(&lv_font_batangche_10, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_batangche_10_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000d.bin");
#else
  lv_font_batangche_10_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_BATANGCHE_10_BIN_FLASH));
#endif
  if (lv_font_batangche_10_ptr != NULL) {
    lv_font_batangche_10 = *lv_font_batangche_10_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000d.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_BATANGCHE_10_BIN_FLASH));
#endif
    lv_font_batangche_10 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_batangche_12;
lv_font_t * lv_font_batangche_12_ptr;
void lv_font_batangche_12_file()
{
  if (lv_font_batangche_12_ptr != NULL) {
    lv_font_free_bin(lv_font_batangche_12_ptr);
    lv_font_batangche_12_ptr = NULL;
    lv_memset(&lv_font_batangche_12, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_batangche_12_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000e.bin");
#else
  lv_font_batangche_12_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_BATANGCHE_12_BIN_FLASH));
#endif
  if (lv_font_batangche_12_ptr != NULL) {
    lv_font_batangche_12 = *lv_font_batangche_12_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000e.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_BATANGCHE_12_BIN_FLASH));
#endif
    lv_font_batangche_12 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_batangche_16;
lv_font_t * lv_font_batangche_16_ptr;
void lv_font_batangche_16_file()
{
  if (lv_font_batangche_16_ptr != NULL) {
    lv_font_free_bin(lv_font_batangche_16_ptr);
    lv_font_batangche_16_ptr = NULL;
    lv_memset(&lv_font_batangche_16, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_batangche_16_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000f.bin");
#else
  lv_font_batangche_16_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_BATANGCHE_16_BIN_FLASH));
#endif
  if (lv_font_batangche_16_ptr != NULL) {
    lv_font_batangche_16 = *lv_font_batangche_16_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000f.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_BATANGCHE_16_BIN_FLASH));
#endif
    lv_font_batangche_16 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_tahoma_10;
lv_font_t * lv_font_tahoma_10_ptr;
void lv_font_tahoma_10_file()
{
  if (lv_font_tahoma_10_ptr != NULL) {
    lv_font_free_bin(lv_font_tahoma_10_ptr);
    lv_font_tahoma_10_ptr = NULL;
    lv_memset(&lv_font_tahoma_10, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_tahoma_10_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000010.bin");
#else
  lv_font_tahoma_10_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_TAHOMA_10_BIN_FLASH));
#endif
  if (lv_font_tahoma_10_ptr != NULL) {
    lv_font_tahoma_10 = *lv_font_tahoma_10_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000010.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_TAHOMA_10_BIN_FLASH));
#endif
    lv_font_tahoma_10 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_tahoma_12;
lv_font_t * lv_font_tahoma_12_ptr;
void lv_font_tahoma_12_file()
{
  if (lv_font_tahoma_12_ptr != NULL) {
    lv_font_free_bin(lv_font_tahoma_12_ptr);
    lv_font_tahoma_12_ptr = NULL;
    lv_memset(&lv_font_tahoma_12, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_tahoma_12_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000011.bin");
#else
  lv_font_tahoma_12_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_TAHOMA_12_BIN_FLASH));
#endif
  if (lv_font_tahoma_12_ptr != NULL) {
    lv_font_tahoma_12 = *lv_font_tahoma_12_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000011.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_TAHOMA_12_BIN_FLASH));
#endif
    lv_font_tahoma_12 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_tahoma_16;
lv_font_t * lv_font_tahoma_16_ptr;
void lv_font_tahoma_16_file()
{
  if (lv_font_tahoma_16_ptr != NULL) {
    lv_font_free_bin(lv_font_tahoma_16_ptr);
    lv_font_tahoma_16_ptr = NULL;
    lv_memset(&lv_font_tahoma_16, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_tahoma_16_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000012.bin");
#else
  lv_font_tahoma_16_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_TAHOMA_16_BIN_FLASH));
#endif
  if (lv_font_tahoma_16_ptr != NULL) {
    lv_font_tahoma_16 = *lv_font_tahoma_16_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000012.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_TAHOMA_16_BIN_FLASH));
#endif
    lv_font_tahoma_16 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simhei_14;
lv_font_t * lv_font_simhei_14_ptr;
void lv_font_simhei_14_file()
{
  if (lv_font_simhei_14_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_14_ptr);
    lv_font_simhei_14_ptr = NULL;
    lv_memset(&lv_font_simhei_14, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simhei_14_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000013.bin");
#else
  lv_font_simhei_14_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMHEI_14_BIN_FLASH));
#endif
  if (lv_font_simhei_14_ptr != NULL) {
    lv_font_simhei_14 = *lv_font_simhei_14_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000013.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMHEI_14_BIN_FLASH));
#endif
    lv_font_simhei_14 = *LV_FONT_DEFAULT;
  }
}
lv_font_t lv_font_simsun_22;
lv_font_t * lv_font_simsun_22_ptr;
void lv_font_simsun_22_file()
{
  if (lv_font_simsun_22_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_22_ptr);
    lv_font_simsun_22_ptr = NULL;
    lv_memset(&lv_font_simsun_22, 0, sizeof(lv_font_t));
  }
#if LV_USE_GUIBUILDER_SIMULATOR
  lv_font_simsun_22_ptr = lv_font_load_bin("A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000014.bin");
#else
  lv_font_simsun_22_ptr = lv_font_load_bin(gui_get_res_path(GUI_RES_SIMSUN_22_BIN_FLASH));
#endif
  if (lv_font_simsun_22_ptr != NULL) {
    lv_font_simsun_22 = *lv_font_simsun_22_ptr;
  } else {
#if LV_USE_GUIBUILDER_SIMULATOR
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000014.bin");
#else
    LV_LOG_ERROR("Load Fnt Font Failed %s\n", gui_get_res_path(GUI_RES_SIMSUN_22_BIN_FLASH));
#endif
    lv_font_simsun_22 = *LV_FONT_DEFAULT;
  }
}

GUI_WEAK void init_gui_fonts()
{
  lv_font_montserratMedium_12_file();
  lv_font_montserratMedium_16_file();
  lv_font_simsun_12_file();
  lv_font_simhei_16_file();
  lv_font_simhei_10_file();
  lv_font_simhei_12_file();
  lv_font_arial_unicode_ms_11_file();
  lv_font_arial_unicode_ms_10_file();
  lv_font_arial_unicode_ms_12_file();
  lv_font_calibri_16_file();
  lv_font_simsun_11_file();
  lv_font_simsun_10_file();
  lv_font_simsun_16_file();
  lv_font_batangche_10_file();
  lv_font_batangche_12_file();
  lv_font_batangche_16_file();
  lv_font_tahoma_10_file();
  lv_font_tahoma_12_file();
  lv_font_tahoma_16_file();
  lv_font_simhei_14_file();
  lv_font_simsun_22_file();


}

GUI_WEAK void free_gui_fonts()
{
  if (lv_font_montserratMedium_12_ptr != NULL) {
    lv_font_free_bin(lv_font_montserratMedium_12_ptr);
    lv_font_montserratMedium_12_ptr = NULL;
    lv_memset(&lv_font_montserratMedium_12, 0, sizeof(lv_font_t));
  }
  if (lv_font_montserratMedium_16_ptr != NULL) {
    lv_font_free_bin(lv_font_montserratMedium_16_ptr);
    lv_font_montserratMedium_16_ptr = NULL;
    lv_memset(&lv_font_montserratMedium_16, 0, sizeof(lv_font_t));
  }
  if (lv_font_simsun_12_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_12_ptr);
    lv_font_simsun_12_ptr = NULL;
    lv_memset(&lv_font_simsun_12, 0, sizeof(lv_font_t));
  }
  if (lv_font_simhei_16_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_16_ptr);
    lv_font_simhei_16_ptr = NULL;
    lv_memset(&lv_font_simhei_16, 0, sizeof(lv_font_t));
  }
  if (lv_font_simhei_10_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_10_ptr);
    lv_font_simhei_10_ptr = NULL;
    lv_memset(&lv_font_simhei_10, 0, sizeof(lv_font_t));
  }
  if (lv_font_simhei_12_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_12_ptr);
    lv_font_simhei_12_ptr = NULL;
    lv_memset(&lv_font_simhei_12, 0, sizeof(lv_font_t));
  }
  if (lv_font_arial_unicode_ms_11_ptr != NULL) {
    lv_font_free_bin(lv_font_arial_unicode_ms_11_ptr);
    lv_font_arial_unicode_ms_11_ptr = NULL;
    lv_memset(&lv_font_arial_unicode_ms_11, 0, sizeof(lv_font_t));
  }
  if (lv_font_arial_unicode_ms_10_ptr != NULL) {
    lv_font_free_bin(lv_font_arial_unicode_ms_10_ptr);
    lv_font_arial_unicode_ms_10_ptr = NULL;
    lv_memset(&lv_font_arial_unicode_ms_10, 0, sizeof(lv_font_t));
  }
  if (lv_font_arial_unicode_ms_12_ptr != NULL) {
    lv_font_free_bin(lv_font_arial_unicode_ms_12_ptr);
    lv_font_arial_unicode_ms_12_ptr = NULL;
    lv_memset(&lv_font_arial_unicode_ms_12, 0, sizeof(lv_font_t));
  }
  if (lv_font_calibri_16_ptr != NULL) {
    lv_font_free_bin(lv_font_calibri_16_ptr);
    lv_font_calibri_16_ptr = NULL;
    lv_memset(&lv_font_calibri_16, 0, sizeof(lv_font_t));
  }
  if (lv_font_simsun_11_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_11_ptr);
    lv_font_simsun_11_ptr = NULL;
    lv_memset(&lv_font_simsun_11, 0, sizeof(lv_font_t));
  }
  if (lv_font_simsun_10_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_10_ptr);
    lv_font_simsun_10_ptr = NULL;
    lv_memset(&lv_font_simsun_10, 0, sizeof(lv_font_t));
  }
  if (lv_font_simsun_16_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_16_ptr);
    lv_font_simsun_16_ptr = NULL;
    lv_memset(&lv_font_simsun_16, 0, sizeof(lv_font_t));
  }
  if (lv_font_batangche_10_ptr != NULL) {
    lv_font_free_bin(lv_font_batangche_10_ptr);
    lv_font_batangche_10_ptr = NULL;
    lv_memset(&lv_font_batangche_10, 0, sizeof(lv_font_t));
  }
  if (lv_font_batangche_12_ptr != NULL) {
    lv_font_free_bin(lv_font_batangche_12_ptr);
    lv_font_batangche_12_ptr = NULL;
    lv_memset(&lv_font_batangche_12, 0, sizeof(lv_font_t));
  }
  if (lv_font_batangche_16_ptr != NULL) {
    lv_font_free_bin(lv_font_batangche_16_ptr);
    lv_font_batangche_16_ptr = NULL;
    lv_memset(&lv_font_batangche_16, 0, sizeof(lv_font_t));
  }
  if (lv_font_tahoma_10_ptr != NULL) {
    lv_font_free_bin(lv_font_tahoma_10_ptr);
    lv_font_tahoma_10_ptr = NULL;
    lv_memset(&lv_font_tahoma_10, 0, sizeof(lv_font_t));
  }
  if (lv_font_tahoma_12_ptr != NULL) {
    lv_font_free_bin(lv_font_tahoma_12_ptr);
    lv_font_tahoma_12_ptr = NULL;
    lv_memset(&lv_font_tahoma_12, 0, sizeof(lv_font_t));
  }
  if (lv_font_tahoma_16_ptr != NULL) {
    lv_font_free_bin(lv_font_tahoma_16_ptr);
    lv_font_tahoma_16_ptr = NULL;
    lv_memset(&lv_font_tahoma_16, 0, sizeof(lv_font_t));
  }
  if (lv_font_simhei_14_ptr != NULL) {
    lv_font_free_bin(lv_font_simhei_14_ptr);
    lv_font_simhei_14_ptr = NULL;
    lv_memset(&lv_font_simhei_14, 0, sizeof(lv_font_t));
  }
  if (lv_font_simsun_22_ptr != NULL) {
    lv_font_free_bin(lv_font_simsun_22_ptr);
    lv_font_simsun_22_ptr = NULL;
    lv_memset(&lv_font_simsun_22, 0, sizeof(lv_font_t));
  }
}

