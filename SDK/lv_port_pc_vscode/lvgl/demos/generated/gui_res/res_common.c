/*Generate Code, Do NOT Edit!*/
#include "../gui_guider.h"
#include <stdlib.h>
#include <string.h>
#if LV_USE_GUIBUILDER_SIMULATOR
#include <stdio.h>
#endif

#if !LV_USE_GUIBUILDER_SIMULATOR
#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MAX3(a, b, c) MAX2(MAX2(a, b), c)
#define MAX4(a, b, c, d) MAX2(MAX3(a, b, c), d)
#define MAX5(a, b, c, d, e) MAX2(MAX4(a, b, c, d), e)
#define MAX6(a, b, c, d, e, f) MAX2(MAX5(a, b, c, d, e), f)
#define MAX7(a, b, c, d, e, f, g) MAX2(MAX6(a, b, c, d, e, f), g)
#define MAX8(a, b, c, d, e, f, g, h) MAX2(MAX7(a, b, c, d, e, f, g), h)

const char flash_dir[] = "storage/virfat_flash/C/lv_res/";
const char sd_dir[] = "S:/";
const char flash_only_read_dir[] = "storage/res_nor_mode/C/lv_res/";
char path_buf[MAX3(sizeof(flash_dir), sizeof(sd_dir), sizeof(flash_only_read_dir)) + 20];
#endif

char * gui_get_res_path(int32_t id)
{
#if LV_USE_GUIBUILDER_SIMULATOR
	switch (id) {
		case GUI_RES_MONTSERRATMEDIUM_12_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000000.bin";
		case GUI_RES_MONTSERRATMEDIUM_16_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000001.bin";
		case GUI_RES_SIMSUN_12_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000002.bin";
		case GUI_RES_SIMHEI_16_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000003.bin";
		case GUI_RES_SIMHEI_10_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000004.bin";
		case GUI_RES_SIMHEI_12_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000005.bin";
		case GUI_RES_ARIAL_UNICODE_MS_11_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000006.bin";
		case GUI_RES_ARIAL_UNICODE_MS_10_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000007.bin";
		case GUI_RES_ARIAL_UNICODE_MS_12_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000008.bin";
		case GUI_RES_CALIBRI_16_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000009.bin";
		case GUI_RES_SIMSUN_11_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000a.bin";
		case GUI_RES_SIMSUN_10_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000b.bin";
		case GUI_RES_SIMSUN_16_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000c.bin";
		case GUI_RES_BATANGCHE_10_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000d.bin";
		case GUI_RES_BATANGCHE_12_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000e.bin";
		case GUI_RES_BATANGCHE_16_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\3400000f.bin";
		case GUI_RES_TAHOMA_10_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000010.bin";
		case GUI_RES_TAHOMA_12_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000011.bin";
		case GUI_RES_TAHOMA_16_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000012.bin";
		case GUI_RES_SIMHEI_14_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000013.bin";
		case GUI_RES_SIMSUN_22_BIN_FLASH: return "D:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\SDK\\cpu\\br35\\tools\\JieliGuiBuilder_resource\\flash\\bin\\font\\34000014.bin";
		case GUI_RES_T_PNG: return "A:\\JieLi_FAE_Agents\\AC707N\\AC707N_SDK\\PublicTemplateSDK\\ebadge\\AC707_WATCH_LV8_EBAGE\\707-watch-standard-lv8-e_badge\\JieliGuiBuilder_project\\ebadge\\import\\image\\ebadge\\t.png";
		default: return NULL;
	}
#else
	memset(path_buf, 0, sizeof(path_buf));
	if (id >= 0x30000000 && id < 0x30100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "ttf");
	} else if (id >= 0x30100000 && id < 0x30200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "ttf");
	} else if (id >= 0x30200000 && id < 0x30300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "ttf");
	} else if (id >= 0x31000000 && id < 0x31100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "woff");
	} else if (id >= 0x31100000 && id < 0x31200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "woff");
	} else if (id >= 0x31200000 && id < 0x31300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "woff");
	} else if (id >= 0x32000000 && id < 0x32100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "woff2");
	} else if (id >= 0x32100000 && id < 0x32200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "woff2");
	} else if (id >= 0x32200000 && id < 0x32300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "woff2");
	} else if (id >= 0x33000000 && id < 0x33100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "otf");
	} else if (id >= 0x33100000 && id < 0x33200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "otf");
	} else if (id >= 0x33200000 && id < 0x33300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "otf");
	} else if (id >= 0x34000000 && id < 0x34100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "bin");
	} else if (id >= 0x34100000 && id < 0x34200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "bin");
	} else if (id >= 0x34200000 && id < 0x34300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "bin");
	} else if (id >= 0x35000000 && id < 0x35100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "rle");
	} else if (id >= 0x35100000 && id < 0x35200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "rle");
	} else if (id >= 0x35200000 && id < 0x35300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "rle");
	} else if (id >= 0x36000000 && id < 0x36100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "fnt");
	} else if (id >= 0x36100000 && id < 0x36200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "fnt");
	} else if (id >= 0x36200000 && id < 0x36300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "fnt");
	} else if (id >= 0x37000000 && id < 0x37100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "lzw");
	} else if (id >= 0x37100000 && id < 0x37200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "lzw");
	} else if (id >= 0x37200000 && id < 0x37300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "lzw");
	} else if (id >= 0x39000000 && id < 0x39100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "json");
	} else if (id >= 0x39100000 && id < 0x39200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "json");
	} else if (id >= 0x39200000 && id < 0x39300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "json");
	} else if (id >= 0x3A000000 && id < 0x3A100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "bin");
	} else if (id >= 0x3A100000 && id < 0x3A200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "bin");
	} else if (id >= 0x3A200000 && id < 0x3A300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "bin");
	} else if (id >= 0x3B000000 && id < 0x3B100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "rle");
	} else if (id >= 0x3B100000 && id < 0x3B200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "rle");
	} else if (id >= 0x3B200000 && id < 0x3B300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "rle");
	} else if (id >= 0x3D000000 && id < 0x3D100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "mp4");
	} else if (id >= 0x3D100000 && id < 0x3D200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "mp4");
	} else if (id >= 0x3D200000 && id < 0x3D300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "mp4");
	} else if (id >= 0x3E000000 && id < 0x3E100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "avi");
	} else if (id >= 0x3E100000 && id < 0x3E200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "avi");
	} else if (id >= 0x3E200000 && id < 0x3E300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "avi");
	} else if (id >= 0x3F000000 && id < 0x3F100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "bin");
	} else if (id >= 0x3F100000 && id < 0x3F200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "bin");
	} else if (id >= 0x3F200000 && id < 0x3F300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "bin");
	} else if (id >= 0x40000000 && id < 0x40100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "rle");
	} else if (id >= 0x40100000 && id < 0x40200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "rle");
	} else if (id >= 0x40200000 && id < 0x40300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "rle");
	} else if (id >= 0x42000000 && id < 0x42100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "gif");
	} else if (id >= 0x42100000 && id < 0x42200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "gif");
	} else if (id >= 0x42200000 && id < 0x42300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "gif");
	} else if (id >= 0x43000000 && id < 0x43100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "zip");
	} else if (id >= 0x43100000 && id < 0x43200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "zip");
	} else if (id >= 0x43200000 && id < 0x43300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "zip");
	} else if (id >= 0x46000000 && id < 0x46100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "png");
	} else if (id >= 0x46100000 && id < 0x46200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "png");
	} else if (id >= 0x46200000 && id < 0x46300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "png");
	} else if (id >= 0x47000000 && id < 0x47100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "jpg");
	} else if (id >= 0x47100000 && id < 0x47200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "jpg");
	} else if (id >= 0x47200000 && id < 0x47300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "jpg");
	} else if (id >= 0x48000000 && id < 0x48100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "jpeg");
	} else if (id >= 0x48100000 && id < 0x48200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "jpeg");
	} else if (id >= 0x48200000 && id < 0x48300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "jpeg");
	} else if (id >= 0x49000000 && id < 0x49100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "bmp");
	} else if (id >= 0x49100000 && id < 0x49200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "bmp");
	} else if (id >= 0x49200000 && id < 0x49300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "bmp");
	} else if (id >= 0x4A000000 && id < 0x4A100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "svg");
	} else if (id >= 0x4A100000 && id < 0x4A200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "svg");
	} else if (id >= 0x4A200000 && id < 0x4A300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "svg");
	} else if (id >= 0x4B000000 && id < 0x4B100000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_dir, id, "zip");
	} else if (id >= 0x4B100000 && id < 0x4B200000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", sd_dir, id, "zip");
	} else if (id >= 0x4B200000 && id < 0x4B300000) {
		snprintf(path_buf, sizeof(path_buf), "%s%x.%s", flash_only_read_dir, id, "zip");
	} else {
		return NULL;
	}
	return path_buf;
#endif
}
