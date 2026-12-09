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


lv_obj_t * setup_scr_upgrade(lv_ui *ui)
{
	lv_ui_upgrade * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_UPGRADE);
	if (ui_scr == NULL) {
		ui_scr = lv_mem_alloc(sizeof(lv_ui_upgrade));
		if (ui_scr == NULL) return NULL;
		memset(ui_scr, 0, sizeof(lv_ui_upgrade));
		ui->upgrade = ui_scr;
	}

	//Write codes upgrade
	ui_scr->upgrade = lv_obj_create(NULL);
	lv_obj_set_scrollbar_mode(ui_scr->upgrade, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->upgrade, GUI_CTRL_SCR);

	//Write codes upgrade_meter_upgrade
	ui_scr->upgrade_meter_upgrade = lv_meter_create(ui_scr->upgrade);

	//add scale upgrade_meter_upgrade_scale_1
	ui_scr->upgrade_meter_upgrade_scale_1 = lv_meter_add_scale(ui_scr->upgrade_meter_upgrade);
	lv_meter_set_scale_ticks(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1, 0, 2, 10, lv_color_make(0xff, 0xff, 0xff));
	lv_meter_set_scale_range(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1, 0, 360, 360, 90);

	//add arc for upgrade_meter_upgrade_scale_1
	ui_scr->upgrade_meter_upgrade_scale_1_arc_0 = lv_meter_add_arc(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1, 10, lv_color_make(0x3A, 0xA3, 0x00), 0);
	lv_meter_set_indicator_start_value(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1_arc_0, 0);
	lv_meter_set_indicator_end_value(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1_arc_0, 360);

	//add arc for upgrade_meter_upgrade_scale_1
	ui_scr->upgrade_meter_upgrade_scale_1_arc_1 = lv_meter_add_arc(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1, 10, lv_color_make(0x62, 0xFA, 0x00), 0);
	lv_meter_set_indicator_start_value(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1_arc_1, 180);
	lv_meter_set_indicator_end_value(ui_scr->upgrade_meter_upgrade, ui_scr->upgrade_meter_upgrade_scale_1_arc_1, 270);
	lv_obj_set_pos(ui_scr->upgrade_meter_upgrade, 63, 78);
	lv_obj_set_size(ui_scr->upgrade_meter_upgrade, 210, 210);
	lv_obj_set_scrollbar_mode(ui_scr->upgrade_meter_upgrade, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->upgrade_meter_upgrade, GUI_CTRL_METER);

	//Set style for upgrade_meter_upgrade. Part: LV_PART_MAIN, State: LV_STATE_DEFAULT
	lv_obj_set_style_shadow_opa(ui_scr->upgrade_meter_upgrade, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_outline_opa(ui_scr->upgrade_meter_upgrade, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes upgrade_img_upgrade
	ui_scr->upgrade_img_upgrade = lv_img_create(ui_scr->upgrade);
	lv_img_set_src(ui_scr->upgrade_img_upgrade, gui_get_res_path(GUI_RES_T_PNG));
	lv_img_set_pivot(ui_scr->upgrade_img_upgrade, 0, 0);
	lv_img_set_angle(ui_scr->upgrade_img_upgrade, 0);
	lv_img_set_zoom(ui_scr->upgrade_img_upgrade, 256);
	lv_obj_set_pos(ui_scr->upgrade_img_upgrade, 138, 141);
	lv_obj_set_size(ui_scr->upgrade_img_upgrade, 60, 60);
	lv_obj_add_flag(ui_scr->upgrade_img_upgrade, LV_OBJ_FLAG_CLICKABLE);
	ui_style_set(ui_scr->upgrade_img_upgrade, GUI_CTRL_IMG);

	//Write codes upgrade_lbl_upgrade
	ui_scr->upgrade_lbl_upgrade = lv_label_create(ui_scr->upgrade);
	lv_label_set_text(ui_scr->upgrade_lbl_upgrade, "Label");
	lv_label_set_long_mode(ui_scr->upgrade_lbl_upgrade, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui_scr->upgrade_lbl_upgrade, 138, 212);
	lv_obj_set_size(ui_scr->upgrade_lbl_upgrade, 60, 26);
	lv_obj_set_scrollbar_mode(ui_scr->upgrade_lbl_upgrade, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->upgrade_lbl_upgrade, GUI_CTRL_LABEL);

	//Set style for upgrade_lbl_upgrade. Part: LV_PART_MAIN, State: LV_STATE_DEFAULT
	lv_obj_set_style_shadow_opa(ui_scr->upgrade_lbl_upgrade, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui_scr->upgrade_lbl_upgrade, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui_scr->upgrade_lbl_upgrade, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui_scr->upgrade_lbl_upgrade, 3, LV_PART_MAIN|LV_STATE_DEFAULT);

	lv_obj_update_layout(ui_scr->upgrade);
	ui_scr->upgrade_del = false;
	i18n_refresh_texts(GUI_SCREEN_UPGRADE);

	//Init events for screen
	events_init_upgrade(ui);
	return ui_scr->upgrade;
}
void unload_scr_upgrade(lv_ui *ui)
{
	ui_free_scr_ptr(ui, GUI_SCREEN_UPGRADE);
}
