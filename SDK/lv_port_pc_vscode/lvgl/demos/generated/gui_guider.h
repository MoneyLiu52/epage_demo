/*Generate Code, Do NOT Edit!*/
#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include "./common.h"
#include "./gui_fonts/gui_fonts.h"
#include "./gui_images/gui_images.h"
#include "./gui_scr/ui_scr_manager.h"
#include "./gui_scr/ui_style.h"
#include "./i18n/lv_i18n.h"

#ifdef JL_GUI_KERNEL_VERSION_MAJOR
#if GUI_CORE_VERSION_MAJOR > JL_GUI_KERNEL_VERSION_MAJOR
	#error "Current SDK Version is older than the kernel version. Please update the SDK version!"
#endif
#if GUI_CORE_VERSION_MAJOR < JL_GUI_KERNEL_VERSION_MAJOR
	#error "Current SDK Version is newer than the kernel version. Please update the kernel version!"
#endif
#if GUI_CORE_VERSION_MINOR > JL_GUI_KERNEL_VERSION_MINOR
	#warning "Current Kernel Version is too low, some features may not be available, please update the kernel version!"
#endif
#else
	#error "Current Kernel Version is not defined, please replace or upgrade the kernel!"
#endif

#ifndef LV_USE_GUIBUILDER_SIMULATOR
#if defined(COMPATIBLE_UI_PRJ_TEMPLATE_VERSION_MIN_MAJOR) && defined(COMPATIBLE_UI_PRJ_TEMPLATE_VERSION_MAX_MAJOR)
#if GUI_TEMPLATE_VERSION_MAJOR < COMPATIBLE_UI_PRJ_TEMPLATE_VERSION_MIN_MAJOR || GUI_TEMPLATE_VERSION_MAJOR > COMPATIBLE_UI_PRJ_TEMPLATE_VERSION_MAX_MAJOR
	#error "Current Project Template Version is not compatible with the SDK version. Please select a compatible SDK version!"
#endif
#if GUI_TEMPLATE_VERSION_MINOR < COMPATIBLE_UI_PRJ_TEMPLATE_VERSION_MIN_MINOR || GUI_TEMPLATE_VERSION_MINOR > COMPATIBLE_UI_PRJ_TEMPLATE_VERSION_MAX_MINOR
	#warning "Current Project Template Version has minor incompatibilities with the SDK. Some features may not be available. Consider updating the SDK version."
#endif
#endif
#endif

typedef struct {
	// Screen wallpaper
	lv_obj_t *wallpaper;
	bool      wallpaper_del;
	lv_obj_t *wallpaper_img_1;
	lv_obj_t *wallpaper_view_menu;
	lv_obj_t *wallpaper_view_volume;
	lv_obj_t *wallpaper_bar_volume;
	lv_obj_t *wallpaper_img_8;
	lv_obj_t *wallpaper_view_brightness;
	lv_obj_t *wallpaper_bar_brightness;
	lv_obj_t *wallpaper_img_9;
} lv_ui_wallpaper;

typedef struct {
	// Screen charge
	lv_obj_t *charge;
	bool      charge_del;
	lv_obj_t *charge_meter_charge;
	lv_meter_scale_t *charge_meter_charge_scale_1;
	lv_meter_indicator_t *charge_meter_charge_scale_1_arc_0;
	lv_meter_indicator_t *charge_meter_charge_scale_1_arc_1;
	lv_obj_t *charge_lbl_charge;
} lv_ui_charge;

typedef struct {
	// Screen sys_set
	lv_obj_t *sys_set;
	bool      sys_set_del;
	lv_obj_t *sys_set_lbl_1;
	lv_obj_t *sys_set_img_3;
	lv_obj_t *sys_set_img_1;
	lv_obj_t *sys_set_img_2;
	lv_obj_t *sys_set_lbl_2;
	lv_obj_t *sys_set_lbl_3;
} lv_ui_sys_set;

typedef struct {
	// Screen upgrade
	lv_obj_t *upgrade;
	bool      upgrade_del;
	lv_obj_t *upgrade_meter_upgrade;
	lv_meter_scale_t *upgrade_meter_upgrade_scale_1;
	lv_meter_indicator_t *upgrade_meter_upgrade_scale_1_arc_0;
	lv_meter_indicator_t *upgrade_meter_upgrade_scale_1_arc_1;
	lv_obj_t *upgrade_img_upgrade;
	lv_obj_t *upgrade_lbl_upgrade;
} lv_ui_upgrade;

// generate lv_ui gui_guider
typedef struct {
	lv_ui_wallpaper *wallpaper;
	lv_ui_charge *charge;
	lv_ui_sys_set *sys_set;
	lv_ui_upgrade *upgrade;
	
	lv_group_t *default_group;
} lv_ui;

void ui_load_scr_anim(lv_ui *ui, gui_scr_t *screen, lv_scr_load_anim_t anim_type,	uint32_t time,
											uint32_t delay, bool is_clean, bool auto_del, bool is_push_satck);

void ui_scr_stack_pop_anim(lv_ui *ui, lv_scr_load_anim_t anim_type, uint32_t time, uint32_t delay,
														bool is_clean, bool auto_del, bool is_push_satck);

gui_scr_t * ui_get_scr(int32_t scr_id);
gui_scr_t * ui_get_setup_scr(int32_t scr_id);
lv_obj_t * ui_get_setup_scr_obj(int32_t scr_id);
void * ui_get_scr_ptr(lv_ui *ui, int32_t scr_id);
void ui_free_scr_ptr(lv_ui *ui, int32_t scr_id);
bool ui_is_act_scr(int32_t scr_id);
void ui_init_style(lv_style_t * style);
void setup_ui(lv_ui *ui);
#include "./gui_msg/gui_msg.h"
extern lv_ui guider_ui;// Screen wallpaper
lv_obj_t * setup_scr_wallpaper(lv_ui *ui);
void unload_scr_wallpaper(lv_ui *ui);
// Screen charge
lv_obj_t * setup_scr_charge(lv_ui *ui);
void unload_scr_charge(lv_ui *ui);
// Screen sys_set
lv_obj_t * setup_scr_sys_set(lv_ui *ui);
void unload_scr_sys_set(lv_ui *ui);
// Screen upgrade
lv_obj_t * setup_scr_upgrade(lv_ui *ui);
void unload_scr_upgrade(lv_ui *ui);
#ifdef __cplusplus
}
#endif
#endif
