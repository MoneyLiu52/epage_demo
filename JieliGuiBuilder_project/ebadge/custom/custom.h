
#ifndef __CUSTOM_H_
#define __CUSTOM_H_
#ifdef __cplusplus
extern "C" {
#endif

#include "../generated/gui_guider.h"

void custom_init(lv_ui *ui);
void ui_img_press_zoom_effect(lv_obj_t* obj, int event, float ratio);
void ai_dialogue_scr_event(lv_obj_t *obj, int event);
void ai_dialogue_speak_event(lv_obj_t *obj, int event);
void ai_dialogue_return_event(lv_obj_t *obj, int event);
void ai_dialogue_add_user_msg(const char *text);
void ai_dialogue_add_ai_msg(const char *text);
void ai_dialogue_clear_msgs(void);
void ai_homepage_scr_event(lv_obj_t *obj, int event);
void ai_homepage_tap_start_event(lv_obj_t *obj, int event);
void ui_ai_home_time_event(lv_obj_t *obj, int event);
void ui_ai_home_date_event(lv_obj_t *obj, int event);
//新增：AI 翻译相关接口
void ai_translate_scr_event(lv_obj_t *obj, int event);
void ai_translate_speak_event(lv_obj_t *obj, int event);
void ai_translate_src_event(lv_obj_t *obj, int event);
void ai_translate_dst_event(lv_obj_t *obj, int event);
void ai_translate_swap_event(lv_obj_t *obj, int event);
void ai_translate_src_label_event(lv_obj_t *obj, int event);
void ai_translate_dst_label_event(lv_obj_t *obj, int event);
void translate_dialogue_register_events(void);
enum {
    LANGUAGE_CN,
    LANGUAGE_EN,
    LANGUAGE_CNTW,
    LANGUAGE_JP,
    LANGUAGE_KOREA,
    LANGUAGE_FR,
    LANGUAGE_DE,
    LANGUAGE_IT,
    LANGUAGE_PT,
    LANGUAGE_ES,
    LANGUAGE_RU,
    LANGUAGE_TR,
    LANGUAGE_TH,
    LANGUAGE_ARAE,
    LANGUAGE_VI,
    LANGUAGE_MS,

    LANGUAGE_NUM_MAX,
};
void ui_scan_view(void);
// 通话功能相关接口
int phone_records_add(const char *num, int is_connected, int hour, int minute);
void phone_records_init();
void phone_call_button();

//======================================================================
//新增：lcd_ui_return_page.c 的"实现层"接口（在 custom.c 中实现）
//逻辑层只调用以下接口，LVGL/屏保相关细节封装在 custom.c 内
//======================================================================
void lcd_ui_impl_load_scr(int page_id);              // 加载page_id并push到screen stack
void lcd_ui_impl_scr_stack_pop(void);                // 弹出screen stack栈顶
int  lcd_ui_impl_get_act_scr_id(void);               // 获取当前活动screen id（NULL返回-1）
int  lcd_ui_impl_get_screen_saver_status(void);      // 获取屏保/灭屏状态（1=灭屏）
void lcd_ui_impl_wakeup_screen(void);                // 触发亮屏（异步）
int  lcd_ui_impl_is_page_registered(int page_id);    // 判断page_id是否已注册

#ifdef __cplusplus
}
#endif
#endif /* EVENT_CB_H_ */
