/*Generate Code, Do NOT Edit!*/
#include "lvgl.h"
#if LV_USE_GUIBUILDER_SIMULATOR
#include <stdio.h>
#endif
#include "./gui_guider.h"
#include "./gui_timelines/gui_timelines.h"
#include "./gui_group/gui_group.h"
#include "./gui_events/events_init.h"

void scr_push_stack_loaded_handler(lv_event_t *e)
{
	int32_t scr_id = (int32_t)lv_event_get_user_data(e);
	lv_obj_t * src = lv_event_get_target(e);
	gui_scr_t * scr = ui_get_scr(scr_id);
	if (scr != NULL) {
		gui_scr_stack_push(scr);
	}
}
void ui_load_scr_anim(lv_ui *ui, gui_scr_t *screen, lv_scr_load_anim_t anim_type,	uint32_t time,
											uint32_t delay, bool is_clean, bool auto_del, bool is_push_satck)
{
	if (screen == NULL) return;

	gui_scr_t * act_screen = gui_scr_get_act();
	if (act_screen == screen) return;

	gui_timelines_delete();
	gui_scr_set_act_anim(screen, ui, anim_type, time, delay, is_clean, auto_del);

	if (is_push_satck) {
		lv_obj_remove_event_cb(screen->scr, scr_push_stack_loaded_handler);
		if (screen == gui_scr_get_act()) {
			gui_scr_stack_push(act_screen);
		} else {
			lv_obj_add_event_cb(screen->scr, scr_push_stack_loaded_handler, LV_EVENT_SCREEN_LOADED, (void *)act_screen->id);
		}
	}
}

void ui_scr_stack_pop_anim(lv_ui *ui, lv_scr_load_anim_t anim_type, uint32_t time, uint32_t delay,
														bool is_clean, bool auto_del, bool is_push_satck)
{
	gui_scr_t * screen = gui_scr_stack_pop();
	if (screen == NULL) return;

	ui_load_scr_anim(ui, screen, anim_type, time, delay, is_clean, auto_del, is_push_satck);
}

gui_scr_t * ui_get_scr(int32_t scr_id)
{
	gui_scr_t * screen = gui_scr_get(scr_id);
	if (screen != NULL) return screen;

	if (scr_id == GUI_SCREEN_WALLPAPER) return gui_scr_create(GUI_SCREEN_WALLPAPER, "wallpaper", NULL, (gui_scr_setup_cb_t)setup_scr_wallpaper, (gui_scr_unload_cb_t)unload_scr_wallpaper);
	if (scr_id == GUI_SCREEN_CHARGE) return gui_scr_create(GUI_SCREEN_CHARGE, "charge", NULL, (gui_scr_setup_cb_t)setup_scr_charge, (gui_scr_unload_cb_t)unload_scr_charge);
	if (scr_id == GUI_SCREEN_SYS_SET) return gui_scr_create(GUI_SCREEN_SYS_SET, "sys_set", NULL, (gui_scr_setup_cb_t)setup_scr_sys_set, (gui_scr_unload_cb_t)unload_scr_sys_set);
	if (scr_id == GUI_SCREEN_UPGRADE) return gui_scr_create(GUI_SCREEN_UPGRADE, "upgrade", NULL, (gui_scr_setup_cb_t)setup_scr_upgrade, (gui_scr_unload_cb_t)unload_scr_upgrade);
	return NULL;
}

gui_scr_t * ui_get_setup_scr(int32_t scr_id)
{
	gui_scr_t * screen = ui_get_scr(scr_id);
	if (screen == NULL) return NULL;

	if (screen->scr == NULL || lv_obj_is_valid(screen->scr) == false) {
		if (screen->setup_cb != NULL) {
			screen->scr = screen->setup_cb(&guider_ui);
			screen->is_del = false;
			if (screen->scr == NULL || lv_obj_is_valid(screen->scr) == false) {
				screen->is_del = true;
				return NULL;
			}
		}
	}
	return screen;
}

lv_obj_t * ui_get_setup_scr_obj(int32_t scr_id)
{
	gui_scr_t * screen = ui_get_setup_scr(scr_id);
	if (screen == NULL) return NULL;

	return screen->scr;
}


void * ui_get_scr_ptr(lv_ui *ui, int32_t scr_id)
{
	if (ui == NULL) return NULL;

	if (scr_id == GUI_SCREEN_WALLPAPER) return ui->wallpaper;
	if (scr_id == GUI_SCREEN_CHARGE) return ui->charge;
	if (scr_id == GUI_SCREEN_SYS_SET) return ui->sys_set;
	if (scr_id == GUI_SCREEN_UPGRADE) return ui->upgrade;
	return NULL;
}

void ui_free_scr_ptr(lv_ui *ui, int32_t scr_id)
{
	if (ui == NULL) return;

	if (scr_id == GUI_SCREEN_WALLPAPER) {
		if (ui->wallpaper != NULL) lv_mem_free(ui->wallpaper);
		ui->wallpaper = NULL;
	} else if (scr_id == GUI_SCREEN_CHARGE) {
		if (ui->charge != NULL) lv_mem_free(ui->charge);
		ui->charge = NULL;
	} else if (scr_id == GUI_SCREEN_SYS_SET) {
		if (ui->sys_set != NULL) lv_mem_free(ui->sys_set);
		ui->sys_set = NULL;
	} else if (scr_id == GUI_SCREEN_UPGRADE) {
		if (ui->upgrade != NULL) lv_mem_free(ui->upgrade);
		ui->upgrade = NULL;
	}
}

bool ui_is_act_scr(int32_t scr_id)
{
	return gui_scr_is_act(ui_get_scr(scr_id));
}

void ui_init_style(lv_style_t * style)
{
	if(style->prop_cnt > 1)
		lv_style_reset(style);
	else
		lv_style_init(style);
}


void setup_ui(lv_ui *ui)
{
	lv_i18n_init(lv_i18n_language_pack);
	lv_i18n_set_locale(lv_i18n_get_default_locale());
	init_gui_fonts();
	ui_style_init();
#if LV_USE_MSG
	gui_msg_init(ui);
#endif
	gui_group_init();
	ui_scr_manager_init();
	gui_scr_t *scr = ui_get_scr(GUI_SCREEN_WALLPAPER);
	ui_load_scr_anim(ui, scr, LV_SCR_LOAD_ANIM_NONE, 0, 0, false, false, false);
	events_init(ui);
	gui_timelines_init(ui);
}
