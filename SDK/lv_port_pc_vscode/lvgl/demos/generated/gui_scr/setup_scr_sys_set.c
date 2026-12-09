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


lv_obj_t * setup_scr_sys_set(lv_ui *ui)
{
	lv_ui_sys_set * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_SYS_SET);
	if (ui_scr == NULL) {
		ui_scr = lv_mem_alloc(sizeof(lv_ui_sys_set));
		if (ui_scr == NULL) return NULL;
		memset(ui_scr, 0, sizeof(lv_ui_sys_set));
		ui->sys_set = ui_scr;
	}

	//Write codes sys_set
	ui_scr->sys_set = lv_obj_create(NULL);
	lv_obj_set_scrollbar_mode(ui_scr->sys_set, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->sys_set, GUI_CTRL_SCR);

	//Write codes sys_set_lbl_1
	ui_scr->sys_set_lbl_1 = lv_label_create(ui_scr->sys_set);
	lv_label_set_long_mode(ui_scr->sys_set_lbl_1, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui_scr->sys_set_lbl_1, 78, 298);
	lv_obj_set_size(ui_scr->sys_set_lbl_1, 50, 16);
	lv_obj_set_scrollbar_mode(ui_scr->sys_set_lbl_1, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->sys_set_lbl_1, GUI_CTRL_LABEL);

	//Write codes sys_set_img_3
	ui_scr->sys_set_img_3 = lv_img_create(ui_scr->sys_set);
	lv_img_set_src(ui_scr->sys_set_img_3, gui_get_res_path(GUI_RES_T_PNG));
	lv_img_set_pivot(ui_scr->sys_set_img_3, 0, 0);
	lv_img_set_angle(ui_scr->sys_set_img_3, 0);
	lv_img_set_zoom(ui_scr->sys_set_img_3, 256);
	lv_obj_set_pos(ui_scr->sys_set_img_3, 133, 88);
	lv_obj_set_size(ui_scr->sys_set_img_3, 64, 64);
	lv_obj_add_flag(ui_scr->sys_set_img_3, LV_OBJ_FLAG_CLICKABLE);
	ui_style_set(ui_scr->sys_set_img_3, GUI_CTRL_IMG);

	//Write codes sys_set_img_1
	ui_scr->sys_set_img_1 = lv_img_create(ui_scr->sys_set);
	lv_img_set_src(ui_scr->sys_set_img_1, gui_get_res_path(GUI_RES_T_PNG));
	lv_img_set_pivot(ui_scr->sys_set_img_1, 0, 0);
	lv_img_set_angle(ui_scr->sys_set_img_1, 0);
	lv_img_set_zoom(ui_scr->sys_set_img_1, 256);
	lv_obj_set_pos(ui_scr->sys_set_img_1, 67, 230);
	lv_obj_set_size(ui_scr->sys_set_img_1, 64, 64);
	lv_obj_add_flag(ui_scr->sys_set_img_1, LV_OBJ_FLAG_CLICKABLE);
	ui_style_set(ui_scr->sys_set_img_1, GUI_CTRL_IMG);

	//Write codes sys_set_img_2
	ui_scr->sys_set_img_2 = lv_img_create(ui_scr->sys_set);
	lv_img_set_src(ui_scr->sys_set_img_2, gui_get_res_path(GUI_RES_T_PNG));
	lv_img_set_pivot(ui_scr->sys_set_img_2, 0, 0);
	lv_img_set_angle(ui_scr->sys_set_img_2, 0);
	lv_img_set_zoom(ui_scr->sys_set_img_2, 256);
	lv_obj_set_pos(ui_scr->sys_set_img_2, 202, 232);
	lv_obj_set_size(ui_scr->sys_set_img_2, 64, 64);
	lv_obj_add_flag(ui_scr->sys_set_img_2, LV_OBJ_FLAG_CLICKABLE);
	ui_style_set(ui_scr->sys_set_img_2, GUI_CTRL_IMG);

	//Write codes sys_set_lbl_2
	ui_scr->sys_set_lbl_2 = lv_label_create(ui_scr->sys_set);
	lv_label_set_long_mode(ui_scr->sys_set_lbl_2, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui_scr->sys_set_lbl_2, 125, 156);
	lv_obj_set_size(ui_scr->sys_set_lbl_2, 80, 16);
	lv_obj_set_scrollbar_mode(ui_scr->sys_set_lbl_2, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->sys_set_lbl_2, GUI_CTRL_LABEL);

	//Write codes sys_set_lbl_3
	ui_scr->sys_set_lbl_3 = lv_label_create(ui_scr->sys_set);
	lv_label_set_long_mode(ui_scr->sys_set_lbl_3, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui_scr->sys_set_lbl_3, 206, 300);
	lv_obj_set_size(ui_scr->sys_set_lbl_3, 57, 16);
	lv_obj_set_scrollbar_mode(ui_scr->sys_set_lbl_3, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->sys_set_lbl_3, GUI_CTRL_LABEL);

	lv_obj_update_layout(ui_scr->sys_set);
	ui_scr->sys_set_del = false;
	i18n_refresh_texts(GUI_SCREEN_SYS_SET);

	//Init events for screen
	events_init_sys_set(ui);
	return ui_scr->sys_set;
}
void unload_scr_sys_set(lv_ui *ui)
{
	ui_free_scr_ptr(ui, GUI_SCREEN_SYS_SET);
}
