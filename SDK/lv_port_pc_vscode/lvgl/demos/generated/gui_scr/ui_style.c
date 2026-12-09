/*Generate Code, Do NOT Edit!*/
#include "./ui_style.h"
#include "../gui_guider.h"

// img
lv_style_t gui_img_main_default_style;

// bar
lv_style_t gui_bar_main_default_style;
lv_style_t gui_bar_indicator_default_style;

// scr
lv_style_t gui_scr_main_default_style;

// meter
lv_style_t gui_meter_main_default_style;
lv_style_t gui_meter_ticks_default_style;
lv_style_t gui_meter_indicator_default_style;

// label
lv_style_t gui_label_main_default_style;

// cont
lv_style_t gui_cont_main_default_style;

void ui_style_init(void)
{
	// img
	lv_style_init(&gui_img_main_default_style);
	lv_style_set_radius(&gui_img_main_default_style, 0);
	lv_style_set_clip_corner(&gui_img_main_default_style, true);
	lv_style_set_bg_color(&gui_img_main_default_style, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&gui_img_main_default_style, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&gui_img_main_default_style, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&gui_img_main_default_style, 0);
	lv_style_set_outline_color(&gui_img_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_outline_width(&gui_img_main_default_style, 0);
	lv_style_set_outline_opa(&gui_img_main_default_style, 0);
	lv_style_set_outline_pad(&gui_img_main_default_style, 0);
	lv_style_set_img_recolor(&gui_img_main_default_style, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_img_recolor_opa(&gui_img_main_default_style, 0);
	lv_style_set_img_opa(&gui_img_main_default_style, 255);

	// bar
	lv_style_init(&gui_bar_main_default_style);
	lv_style_set_radius(&gui_bar_main_default_style, 50);
	lv_style_set_bg_color(&gui_bar_main_default_style, lv_color_make(0x48, 0x48, 0x48));
	lv_style_set_bg_grad_color(&gui_bar_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&gui_bar_main_default_style, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&gui_bar_main_default_style, 255);
	lv_style_set_shadow_width(&gui_bar_main_default_style, 0);
	lv_style_set_shadow_color(&gui_bar_main_default_style, lv_color_make(0xFA, 0x76, 0x29));
	lv_style_set_shadow_opa(&gui_bar_main_default_style, 255);
	lv_style_set_shadow_spread(&gui_bar_main_default_style, 0);
	lv_style_set_shadow_ofs_x(&gui_bar_main_default_style, 0);
	lv_style_set_shadow_ofs_y(&gui_bar_main_default_style, 0);
	lv_style_set_outline_color(&gui_bar_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_outline_width(&gui_bar_main_default_style, 0);
	lv_style_set_outline_opa(&gui_bar_main_default_style, 128);
	lv_style_set_outline_pad(&gui_bar_main_default_style, 0);
	lv_style_init(&gui_bar_indicator_default_style);
	lv_style_set_radius(&gui_bar_indicator_default_style, 0);
	lv_style_set_bg_color(&gui_bar_indicator_default_style, lv_color_make(0xFA, 0x76, 0x29));
	lv_style_set_bg_grad_color(&gui_bar_indicator_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&gui_bar_indicator_default_style, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&gui_bar_indicator_default_style, 255);

	// scr
	lv_style_init(&gui_scr_main_default_style);
	lv_style_set_bg_color(&gui_scr_main_default_style, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_bg_grad_color(&gui_scr_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&gui_scr_main_default_style, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&gui_scr_main_default_style, 255);
	lv_style_set_border_color(&gui_scr_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&gui_scr_main_default_style, 0);
	lv_style_set_border_opa(&gui_scr_main_default_style, 0);

	// meter
	lv_style_init(&gui_meter_main_default_style);
	lv_style_set_radius(&gui_meter_main_default_style, 200);
	lv_style_set_bg_color(&gui_meter_main_default_style, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_bg_grad_color(&gui_meter_main_default_style, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&gui_meter_main_default_style, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&gui_meter_main_default_style, 255);
	lv_style_set_shadow_width(&gui_meter_main_default_style, 0);
	lv_style_set_shadow_color(&gui_meter_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_shadow_opa(&gui_meter_main_default_style, 255);
	lv_style_set_shadow_spread(&gui_meter_main_default_style, 0);
	lv_style_set_shadow_ofs_x(&gui_meter_main_default_style, 0);
	lv_style_set_shadow_ofs_y(&gui_meter_main_default_style, 0);
	lv_style_set_border_color(&gui_meter_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&gui_meter_main_default_style, 0);
	lv_style_set_border_opa(&gui_meter_main_default_style, 255);
	lv_style_set_border_side(&gui_meter_main_default_style, LV_BORDER_SIDE_FULL);
	lv_style_set_outline_color(&gui_meter_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_outline_width(&gui_meter_main_default_style, 0);
	lv_style_set_outline_opa(&gui_meter_main_default_style, 128);
	lv_style_set_outline_pad(&gui_meter_main_default_style, 0);
	lv_style_set_width(&gui_meter_main_default_style, 0);
	lv_style_set_height(&gui_meter_main_default_style, 0);
	lv_style_init(&gui_meter_ticks_default_style);
	lv_style_set_text_color(&gui_meter_ticks_default_style, lv_color_make(0xff, 0x00, 0x00));
	lv_style_set_text_font(&gui_meter_ticks_default_style, &lv_font_montserratMedium_12);
	lv_style_init(&gui_meter_indicator_default_style);
	lv_style_set_radius(&gui_meter_indicator_default_style, 50);
	lv_style_set_bg_color(&gui_meter_indicator_default_style, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_bg_opa(&gui_meter_indicator_default_style, 255);
	lv_style_set_width(&gui_meter_indicator_default_style, 6);
	lv_style_set_height(&gui_meter_indicator_default_style, 6);

	// label
	lv_style_init(&gui_label_main_default_style);
	lv_style_set_radius(&gui_label_main_default_style, 0);
	lv_style_set_bg_color(&gui_label_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&gui_label_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&gui_label_main_default_style, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&gui_label_main_default_style, 0);
	lv_style_set_shadow_width(&gui_label_main_default_style, 0);
	lv_style_set_shadow_color(&gui_label_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_shadow_opa(&gui_label_main_default_style, 255);
	lv_style_set_shadow_spread(&gui_label_main_default_style, 0);
	lv_style_set_shadow_ofs_x(&gui_label_main_default_style, 0);
	lv_style_set_shadow_ofs_y(&gui_label_main_default_style, 0);
	lv_style_set_border_color(&gui_label_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&gui_label_main_default_style, 0);
	lv_style_set_border_opa(&gui_label_main_default_style, 0);
	lv_style_set_border_side(&gui_label_main_default_style, LV_BORDER_SIDE_FULL);
	lv_style_set_outline_color(&gui_label_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_outline_width(&gui_label_main_default_style, 0);
	lv_style_set_outline_opa(&gui_label_main_default_style, 0);
	lv_style_set_outline_pad(&gui_label_main_default_style, 0);
	lv_style_set_text_color(&gui_label_main_default_style, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_text_font(&gui_label_main_default_style, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&gui_label_main_default_style, 0);
	lv_style_set_text_line_space(&gui_label_main_default_style, 0);
	lv_style_set_text_align(&gui_label_main_default_style, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&gui_label_main_default_style, 0);
	lv_style_set_pad_right(&gui_label_main_default_style, 0);
	lv_style_set_pad_top(&gui_label_main_default_style, 0);
	lv_style_set_pad_bottom(&gui_label_main_default_style, 0);

	// cont
	lv_style_init(&gui_cont_main_default_style);
	lv_style_set_radius(&gui_cont_main_default_style, 0);
	lv_style_set_bg_color(&gui_cont_main_default_style, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_color(&gui_cont_main_default_style, lv_color_make(0xff, 0xff, 0xff));
	lv_style_set_bg_grad_dir(&gui_cont_main_default_style, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&gui_cont_main_default_style, 0);
	lv_style_set_shadow_width(&gui_cont_main_default_style, 0);
	lv_style_set_shadow_color(&gui_cont_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_shadow_opa(&gui_cont_main_default_style, 0);
	lv_style_set_shadow_spread(&gui_cont_main_default_style, 0);
	lv_style_set_shadow_ofs_x(&gui_cont_main_default_style, 0);
	lv_style_set_shadow_ofs_y(&gui_cont_main_default_style, 0);
	lv_style_set_border_color(&gui_cont_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&gui_cont_main_default_style, 0);
	lv_style_set_border_opa(&gui_cont_main_default_style, 0);
	lv_style_set_border_side(&gui_cont_main_default_style, LV_BORDER_SIDE_FULL);
	lv_style_set_outline_color(&gui_cont_main_default_style, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_outline_width(&gui_cont_main_default_style, 0);
	lv_style_set_outline_opa(&gui_cont_main_default_style, 0);
	lv_style_set_outline_pad(&gui_cont_main_default_style, 0);
	lv_style_set_pad_left(&gui_cont_main_default_style, 0);
	lv_style_set_pad_right(&gui_cont_main_default_style, 0);
	lv_style_set_pad_top(&gui_cont_main_default_style, 0);
	lv_style_set_pad_bottom(&gui_cont_main_default_style, 0);

}

void ui_style_set(lv_obj_t * obj, gui_ctrl_type_t type)
{
	switch (type) {
	case GUI_CTRL_IMG:
		lv_obj_add_style(obj, &gui_img_main_default_style, LV_PART_MAIN|LV_STATE_DEFAULT);
	break;
	case GUI_CTRL_BAR:
		lv_obj_add_style(obj, &gui_bar_main_default_style, LV_PART_MAIN|LV_STATE_DEFAULT);
		lv_obj_add_style(obj, &gui_bar_indicator_default_style, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	break;
	case GUI_CTRL_SCR:
		lv_obj_add_style(obj, &gui_scr_main_default_style, LV_PART_MAIN|LV_STATE_DEFAULT);
	break;
	case GUI_CTRL_METER:
		lv_obj_add_style(obj, &gui_meter_main_default_style, LV_PART_MAIN|LV_STATE_DEFAULT);
		lv_obj_add_style(obj, &gui_meter_ticks_default_style, LV_PART_TICKS|LV_STATE_DEFAULT);
		lv_obj_add_style(obj, &gui_meter_indicator_default_style, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	break;
	case GUI_CTRL_LABEL:
		lv_obj_add_style(obj, &gui_label_main_default_style, LV_PART_MAIN|LV_STATE_DEFAULT);
	break;
	case GUI_CTRL_CONT:
		lv_obj_add_style(obj, &gui_cont_main_default_style, LV_PART_MAIN|LV_STATE_DEFAULT);
	break;
	default:
	break;
	}
}

