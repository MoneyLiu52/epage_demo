/*Generate Code, Do NOT Edit!*/
#ifndef __RES_COMMON_H__
#define __RES_COMMON_H__
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

#if LV_USE_GUIBUILDER_SIMULATOR
	#define GUI_WEAKREF __attribute__((weakref))
	#define GUI_WEAK __attribute__((weak))
#else
	#define GUI_WEAKREF
	#define GUI_WEAK __attribute__((weak))
#endif

#define CONV_RES_ID(id) (((id) >> 24) | ((id) & 0x00FFFFFF) << 8)
typedef enum {
	GUI_RES_MONTSERRATMEDIUM_12_BIN_FLASH = 0x34000000,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000000.bin
	GUI_RES_MONTSERRATMEDIUM_16_BIN_FLASH = 0x34000001,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000001.bin
	GUI_RES_SIMSUN_12_BIN_FLASH = 0x34000002,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000002.bin
	GUI_RES_SIMHEI_16_BIN_FLASH = 0x34000003,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000003.bin
	GUI_RES_SIMHEI_10_BIN_FLASH = 0x34000004,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000004.bin
	GUI_RES_SIMHEI_12_BIN_FLASH = 0x34000005,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000005.bin
	GUI_RES_ARIAL_UNICODE_MS_11_BIN_FLASH = 0x34000006,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000006.bin
	GUI_RES_ARIAL_UNICODE_MS_10_BIN_FLASH = 0x34000007,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000007.bin
	GUI_RES_ARIAL_UNICODE_MS_12_BIN_FLASH = 0x34000008,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000008.bin
	GUI_RES_CALIBRI_16_BIN_FLASH = 0x34000009,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000009.bin
	GUI_RES_SIMSUN_11_BIN_FLASH = 0x3400000A,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\3400000a.bin
	GUI_RES_SIMSUN_10_BIN_FLASH = 0x3400000B,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\3400000b.bin
	GUI_RES_SIMSUN_16_BIN_FLASH = 0x3400000C,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\3400000c.bin
	GUI_RES_BATANGCHE_10_BIN_FLASH = 0x3400000D,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\3400000d.bin
	GUI_RES_BATANGCHE_12_BIN_FLASH = 0x3400000E,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\3400000e.bin
	GUI_RES_BATANGCHE_16_BIN_FLASH = 0x3400000F,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\3400000f.bin
	GUI_RES_TAHOMA_10_BIN_FLASH = 0x34000010,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000010.bin
	GUI_RES_TAHOMA_12_BIN_FLASH = 0x34000011,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000011.bin
	GUI_RES_TAHOMA_16_BIN_FLASH = 0x34000012,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000012.bin
	GUI_RES_SIMHEI_14_BIN_FLASH = 0x34000013,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000013.bin
	GUI_RES_SIMSUN_22_BIN_FLASH = 0x34000014,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\SDK\cpu\br35\tools\JieliGuiBuilder_resource\flash\bin\font\34000014.bin

	GUI_RES_T_PNG = 0x4B000015,   //D:\JieLi_FAE_Agents\AC707N\AC707N_SDK\PublicTemplateSDK\ebadge\AC707_WATCH_LV8_EBAGE\707-watch-standard-lv8-e_badge\JieliGuiBuilder_project\ebadge\import\image\ebadge\t.png
} GUI_RES_ID;

extern char * gui_get_res_path(int32_t id);

#ifdef __cplusplus
}
#endif
#endif
