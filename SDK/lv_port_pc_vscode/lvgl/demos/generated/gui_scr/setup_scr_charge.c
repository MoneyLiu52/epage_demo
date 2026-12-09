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


lv_obj_t * setup_scr_charge(lv_ui *ui)
{
	lv_ui_charge * ui_scr = ui_get_scr_ptr(ui, GUI_SCREEN_CHARGE);
	if (ui_scr == NULL) {
		ui_scr = lv_mem_alloc(sizeof(lv_ui_charge));
		if (ui_scr == NULL) return NULL;
		memset(ui_scr, 0, sizeof(lv_ui_charge));
		ui->charge = ui_scr;
	}

	//Write codes charge
	ui_scr->charge = lv_obj_create(NULL);
	lv_obj_set_scrollbar_mode(ui_scr->charge, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->charge, GUI_CTRL_SCR);

	//Set style for charge. Part: LV_PART_MAIN, State: LV_STATE_DEFAULT
	lv_obj_set_style_border_opa(ui_scr->charge, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes charge_meter_charge
	ui_scr->charge_meter_charge = lv_meter_create(ui_scr->charge);

	//add scale charge_meter_charge_scale_1
	ui_scr->charge_meter_charge_scale_1 = lv_meter_add_scale(ui_scr->charge_meter_charge);
	lv_meter_set_scale_ticks(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1, 0, 2, 10, lv_color_make(0xff, 0xff, 0xff));
	lv_meter_set_scale_range(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1, 0, 360, 360, 90);

	//add arc for charge_meter_charge_scale_1
	ui_scr->charge_meter_charge_scale_1_arc_0 = lv_meter_add_arc(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1, 10, lv_color_make(0x3A, 0xA3, 0x00), 0);
	lv_meter_set_indicator_start_value(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1_arc_0, 0);
	lv_meter_set_indicator_end_value(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1_arc_0, 360);

	//add arc for charge_meter_charge_scale_1
	ui_scr->charge_meter_charge_scale_1_arc_1 = lv_meter_add_arc(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1, 10, lv_color_make(0x62, 0xFA, 0x00), 0);
	lv_meter_set_indicator_start_value(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1_arc_1, 180);
	lv_meter_set_indicator_end_value(ui_scr->charge_meter_charge, ui_scr->charge_meter_charge_scale_1_arc_1, 270);
	lv_obj_set_pos(ui_scr->charge_meter_charge, 62, 80);
	lv_obj_set_size(ui_scr->charge_meter_charge, 200, 200);
	lv_obj_set_scrollbar_mode(ui_scr->charge_meter_charge, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->charge_meter_charge, GUI_CTRL_METER);

	//Write codes charge_lbl_charge
	ui_scr->charge_lbl_charge = lv_label_create(ui_scr->charge);
	lv_label_set_text(ui_scr->charge_lbl_charge, "Label");
	lv_label_set_long_mode(ui_scr->charge_lbl_charge, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui_scr->charge_lbl_charge, 133, 183);
	lv_obj_set_size(ui_scr->charge_lbl_charge, 60, 26);
	lv_obj_set_scrollbar_mode(ui_scr->charge_lbl_charge, LV_SCROLLBAR_MODE_OFF);
	ui_style_set(ui_scr->charge_lbl_charge, GUI_CTRL_LABEL);

	//Set style for charge_lbl_charge. Part: LV_PART_MAIN, State: LV_STATE_DEFAULT
	lv_obj_set_style_shadow_opa(ui_scr->charge_lbl_charge, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui_scr->charge_lbl_charge, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui_scr->charge_lbl_charge, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui_scr->charge_lbl_charge, 3, LV_PART_MAIN|LV_STATE_DEFAULT);

	lv_obj_update_layout(ui_scr->charge);
	ui_scr->charge_del = false;
	i18n_refresh_texts(GUI_SCREEN_CHARGE);

	//Init events for screen
	events_init_charge(ui);
	return ui_scr->charge;
}
void unload_scr_charge(lv_ui *ui)
{
	ui_free_scr_ptr(ui, GUI_SCREEN_CHARGE);
}
