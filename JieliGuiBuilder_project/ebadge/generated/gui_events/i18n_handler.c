/*Generate Code, Do NOT Edit!*/
#include "./i18n_handler.h"

void i18n_refresh_texts(int32_t scr_id)
{

	if (scr_id == GUI_SCREEN_SYS_SET && guider_ui.sys_set) {
		lv_ui_sys_set * ui_scr = ui_get_scr_ptr(&guider_ui, GUI_SCREEN_SYS_SET);
		if (ui_scr->sys_set_lbl_1 != NULL && lv_obj_is_valid(ui_scr->sys_set_lbl_1)) {
			lv_label_set_text(ui_scr->sys_set_lbl_1, _("restart"));
			const lv_font_t * font = _font("restart");
			if (font != NULL) {
				lv_obj_set_style_text_font(ui_scr->sys_set_lbl_1, font, LV_PART_MAIN|LV_STATE_DEFAULT);
			}
		}

		if (ui_scr->sys_set_lbl_2 != NULL && lv_obj_is_valid(ui_scr->sys_set_lbl_2)) {
			lv_label_set_text(ui_scr->sys_set_lbl_2, _("reset"));
			const lv_font_t * font = _font("reset");
			if (font != NULL) {
				lv_obj_set_style_text_font(ui_scr->sys_set_lbl_2, font, LV_PART_MAIN|LV_STATE_DEFAULT);
			}
		}

		if (ui_scr->sys_set_lbl_3 != NULL && lv_obj_is_valid(ui_scr->sys_set_lbl_3)) {
			lv_label_set_text(ui_scr->sys_set_lbl_3, _("shutdown"));
			const lv_font_t * font = _font("shutdown");
			if (font != NULL) {
				lv_obj_set_style_text_font(ui_scr->sys_set_lbl_3, font, LV_PART_MAIN|LV_STATE_DEFAULT);
			}
		}

	}
}

void i18n_refresh_all_texts()
{
	for (int i = 0; i < sizeof(gui_screen_ids) / sizeof(gui_screen_ids[0]); i++) {
		i18n_refresh_texts(gui_screen_ids[i]);
	}
}
