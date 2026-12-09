/*Generate Code, Do NOT Edit!*/
#include "lvgl.h"
#if LV_USE_GUIBUILDER_SIMULATOR
#include <stdio.h>
#endif
#include <stdlib.h>
#include "../gui_guider.h"
#include "../gui_events/events_init.h"
#include "../gui_events/callback_handler.h"
#include "../gui_events/i18n_handler.h"
#include "../gui_timelines/gui_timelines.h"
#include "../../custom/custom.h"


lv_obj_t * setup_scr_wallpaper(lv_ui *ui)
{
	lv_ui_wallpaper * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
	if (ui_scr == NULL) {
		ui_scr = lv_mem_alloc(sizeof(lv_ui_wallpaper));
		if (ui_scr == NULL) return NULL;
		memset(ui_scr, 0, sizeof(lv_ui_wallpaper));
		ui->wallpaper = ui_scr;
	}

	//Write codes wallpaper
	ui_scr->wallpaper = lv_obj_create(NULL);
	lv_obj_set_scrollbar_mode(ui_scr->wallpaper, LV_SCROLLBAR_MODE_OFF);
	lv_obj_clear_flag(ui_scr->wallpaper, LV_OBJ_FLAG_SCROLLABLE);
	ui_style_set(ui_scr->wallpaper, GUI_CTRL_SCR);

	//Set style for wallpaper. Part: LV_PART_MAIN, State: LV_STATE_DEFAULT
	lv_obj_set_style_bg_opa(ui_scr->wallpaper, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes wallpaper_img_1
	ui_scr->wallpaper_img_1 = lv_img_create(ui_scr->wallpaper);
	lv_img_set_pivot(ui_scr->wallpaper_img_1, 0, 0);
	lv_img_set_angle(ui_scr->wallpaper_img_1, 0);
	lv_img_set_zoom(ui_scr->wallpaper_img_1, 256);
	lv_obj_set_pos(ui_scr->wallpaper_img_1, 0, 0);
	lv_obj_set_size(ui_scr->wallpaper_img_1, 320, 385);
	lv_obj_add_flag(ui_scr->wallpaper_img_1, LV_OBJ_FLAG_EVENT_BUBBLE | LV_OBJ_FLAG_CLICKABLE);
	ui_style_set(ui_scr->wallpaper_img_1, GUI_CTRL_IMG);

	//Write codes wallpaper_view_menu
	ui_scr->wallpaper_view_menu = lv_obj_create(ui_scr->wallpaper);
	lv_obj_set_pos(ui_scr->wallpaper_view_menu, 0, -385);
	lv_obj_set_size(ui_scr->wallpaper_view_menu, 320, 385);
	lv_obj_set_scrollbar_mode(ui_scr->wallpaper_view_menu, LV_SCROLLBAR_MODE_OFF);
	lv_obj_add_flag(ui_scr->wallpaper_view_menu, LV_OBJ_FLAG_EVENT_BUBBLE);
	ui_style_set(ui_scr->wallpaper_view_menu, GUI_CTRL_CONT);

	//Set style for wallpaper_view_menu. Part: LV_PART_MAIN, State: LV_STATE_DEFAULT
	lv_obj_set_style_bg_color(ui_scr->wallpaper_view_menu, lv_color_make(0x00, 0x00, 0x00), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui_scr->wallpaper_view_menu, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_width(ui_scr->wallpaper_view_menu, 2, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes wallpaper_view_volume
	ui_scr->wallpaper_view_volume = lv_obj_create(ui_scr->wallpaper_view_menu);
	lv_obj_set_pos(ui_scr->wallpaper_view_volume, 73, 64);
	lv_obj_set_size(ui_scr->wallpaper_view_volume, 168, 48);
	lv_obj_set_scrollbar_mode(ui_scr->wallpaper_view_volume, LV_SCROLLBAR_MODE_OFF);
	lv_obj_add_flag(ui_scr->wallpaper_view_volume, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_clear_flag(ui_scr->wallpaper_view_volume, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_ELASTIC | LV_OBJ_FLAG_SCROLL_MOMENTUM);
	ui_style_set(ui_scr->wallpaper_view_volume, GUI_CTRL_CONT);

	//Write codes wallpaper_bar_volume
	ui_scr->wallpaper_bar_volume = lv_bar_create(ui_scr->wallpaper_view_volume);
	lv_obj_set_pos(ui_scr->wallpaper_bar_volume, 0, 0);
	lv_obj_set_size(ui_scr->wallpaper_bar_volume, 168, 48);
	lv_obj_set_scrollbar_mode(ui_scr->wallpaper_bar_volume, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->wallpaper_bar_volume, GUI_CTRL_BAR);
	lv_obj_set_style_anim_time(ui_scr->wallpaper_bar_volume, 1000, 0);
	lv_bar_set_mode(ui_scr->wallpaper_bar_volume, LV_BAR_MODE_NORMAL);
	lv_bar_set_range(ui_scr->wallpaper_bar_volume, 0, 100);
	lv_bar_set_value(ui_scr->wallpaper_bar_volume, 90, LV_ANIM_OFF);

	//Write codes wallpaper_img_8
	ui_scr->wallpaper_img_8 = lv_img_create(ui_scr->wallpaper_view_volume);
	lv_img_set_src(ui_scr->wallpaper_img_8, gui_get_res_path(GUI_RES_T_PNG));
	lv_img_set_pivot(ui_scr->wallpaper_img_8, 0, 0);
	lv_img_set_angle(ui_scr->wallpaper_img_8, 0);
	lv_img_set_zoom(ui_scr->wallpaper_img_8, 256);
	lv_obj_set_pos(ui_scr->wallpaper_img_8, 10, 8);
	lv_obj_set_size(ui_scr->wallpaper_img_8, 32, 32);
	lv_obj_add_flag(ui_scr->wallpaper_img_8, LV_OBJ_FLAG_EVENT_BUBBLE | LV_OBJ_FLAG_CLICKABLE);
	ui_style_set(ui_scr->wallpaper_img_8, GUI_CTRL_IMG);

	//Write codes wallpaper_view_brightness
	ui_scr->wallpaper_view_brightness = lv_obj_create(ui_scr->wallpaper_view_menu);
	lv_obj_set_pos(ui_scr->wallpaper_view_brightness, 75, 150);
	lv_obj_set_size(ui_scr->wallpaper_view_brightness, 168, 48);
	lv_obj_set_scrollbar_mode(ui_scr->wallpaper_view_brightness, LV_SCROLLBAR_MODE_OFF);
	lv_obj_add_flag(ui_scr->wallpaper_view_brightness, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_clear_flag(ui_scr->wallpaper_view_brightness, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_ELASTIC | LV_OBJ_FLAG_SCROLL_MOMENTUM);
	ui_style_set(ui_scr->wallpaper_view_brightness, GUI_CTRL_CONT);

	//Write codes wallpaper_bar_brightness
	ui_scr->wallpaper_bar_brightness = lv_bar_create(ui_scr->wallpaper_view_brightness);
	lv_obj_set_pos(ui_scr->wallpaper_bar_brightness, 0, 0);
	lv_obj_set_size(ui_scr->wallpaper_bar_brightness, 168, 48);
	lv_obj_set_scrollbar_mode(ui_scr->wallpaper_bar_brightness, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->wallpaper_bar_brightness, GUI_CTRL_BAR);
	lv_obj_set_style_anim_time(ui_scr->wallpaper_bar_brightness, 1000, 0);
	lv_bar_set_mode(ui_scr->wallpaper_bar_brightness, LV_BAR_MODE_NORMAL);
	lv_bar_set_range(ui_scr->wallpaper_bar_brightness, 0, 100);
	lv_bar_set_value(ui_scr->wallpaper_bar_brightness, 90, LV_ANIM_OFF);

	//Write codes wallpaper_img_9
	ui_scr->wallpaper_img_9 = lv_img_create(ui_scr->wallpaper_view_brightness);
	lv_img_set_src(ui_scr->wallpaper_img_9, gui_get_res_path(GUI_RES_T_PNG));
	lv_img_set_pivot(ui_scr->wallpaper_img_9, 0, 0);
	lv_img_set_angle(ui_scr->wallpaper_img_9, 0);
	lv_img_set_zoom(ui_scr->wallpaper_img_9, 256);
	lv_obj_set_pos(ui_scr->wallpaper_img_9, 10, 8);
	lv_obj_set_size(ui_scr->wallpaper_img_9, 32, 32);
	lv_obj_add_flag(ui_scr->wallpaper_img_9, LV_OBJ_FLAG_EVENT_BUBBLE | LV_OBJ_FLAG_CLICKABLE);
	ui_style_set(ui_scr->wallpaper_img_9, GUI_CTRL_IMG);

	lv_obj_update_layout(ui_scr->wallpaper);
	ui_scr->wallpaper_del = false;
	i18n_refresh_texts(GUI_SCREEN_WALLPAPER);

	//Init events for screen
	events_init_wallpaper(ui);
	return ui_scr->wallpaper;
}
void unload_scr_wallpaper(lv_ui *ui)
{
	ui_free_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
}
