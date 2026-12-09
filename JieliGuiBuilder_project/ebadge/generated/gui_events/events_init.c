/*Generate Code, Do NOT Edit!*/
#include "./events_init.h"
#if LV_USE_GUIBUILDER_SIMULATOR
#include <stdio.h>
#endif
#include "lvgl.h"
#include "./callback_handler.h"
#include "../gui_timelines/gui_timelines.h"
#include "../gui_group/gui_group.h"


void scr_loaded_handler(lv_event_t *e)
{
	lv_obj_t * src = lv_event_get_target(e);
	gui_msg_init_ui();
	gui_msg_init_events();
}

void events_init(lv_ui *ui)
{
}

static void wallpaper_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_wallpaper * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
			wallpaper_menu_scr_event(src, code);
		}
	}
}

static void wallpaper_view_volume_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_wallpaper * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
			wallpaper_menu_slidebar_event(src, code);
		}
	}
}

static void wallpaper_bar_volume_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_wallpaper * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
			wallpaper_bar_event(src, code);
		}
	}
}

static void wallpaper_view_brightness_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_wallpaper * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
			wallpaper_menu_slidebar_event(src, code);
		}
	}
}

static void wallpaper_bar_brightness_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_wallpaper * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
			wallpaper_bar_event(src, code);
		}
	}
}

void events_init_wallpaper(lv_ui *ui)
{
	lv_ui_wallpaper * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_WALLPAPER);
	lv_obj_add_event_cb(ui_scr->wallpaper, scr_loaded_handler, LV_EVENT_SCREEN_LOADED, ui);
	lv_obj_add_event_cb(ui_scr->wallpaper, wallpaper_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui_scr->wallpaper_view_volume, wallpaper_view_volume_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui_scr->wallpaper_bar_volume, wallpaper_bar_volume_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui_scr->wallpaper_view_brightness, wallpaper_view_brightness_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui_scr->wallpaper_bar_brightness, wallpaper_bar_brightness_event_handler, LV_EVENT_ALL, ui);
}

static void sys_set_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_sys_set * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_SYS_SET);
			ui_sys_set_scr_event(src, code);
		}
	}
}

static void sys_set_img_3_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_sys_set * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_SYS_SET);
			ui_sys_set_reset_event(src, code);
		}
	}
}

static void sys_set_img_1_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_sys_set * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_SYS_SET);
			ui_sys_set_restart_event(src, code);
		}
	}
}

static void sys_set_img_2_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_sys_set * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_SYS_SET);
			ui_sys_set_poweroff_event(src, code);
		}
	}
}

void events_init_sys_set(lv_ui *ui)
{
	lv_ui_sys_set * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_SYS_SET);
	lv_obj_add_event_cb(ui_scr->sys_set, scr_loaded_handler, LV_EVENT_SCREEN_LOADED, ui);
	lv_obj_add_event_cb(ui_scr->sys_set, sys_set_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui_scr->sys_set_img_3, sys_set_img_3_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui_scr->sys_set_img_1, sys_set_img_1_event_handler, LV_EVENT_ALL, ui);
	lv_obj_add_event_cb(ui_scr->sys_set_img_2, sys_set_img_2_event_handler, LV_EVENT_ALL, ui);
}

static void upgrade_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	default:
		break;
	}
	// LV_EVENT_ALL
	{
		//custom code 
		{
			lv_obj_t * src = lv_event_get_target(e);
			lv_ui * ui = lv_event_get_user_data(e);
			lv_ui_upgrade * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_UPGRADE);
			ui_upgrade_scr_event(src, code);
		}
	}
}

void events_init_upgrade(lv_ui *ui)
{
	lv_ui_upgrade * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_UPGRADE);
	lv_obj_add_event_cb(ui_scr->upgrade, scr_loaded_handler, LV_EVENT_SCREEN_LOADED, ui);
	lv_obj_add_event_cb(ui_scr->upgrade, upgrade_event_handler, LV_EVENT_ALL, ui);
}

void events_init_charge(lv_ui *ui)
{
	lv_ui_charge * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_CHARGE);
	lv_obj_add_event_cb(ui_scr->charge, scr_loaded_handler, LV_EVENT_SCREEN_LOADED, ui);
}
