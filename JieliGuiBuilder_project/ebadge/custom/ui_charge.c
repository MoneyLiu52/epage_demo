#include "ui_charge.h"
#include "custom.h"

#if !LV_USE_GUIBUILDER_SIMULATOR
#include "app_config.h"
#include "app_power_manage.h"   //新增：get_vbat_percent()
#endif

//新增：充电界面刷新间隔
#define CHARGE_UI_REFRESH_MS  1000

//新增：刷新定时器句柄，SCREEN_LOADED 时创建，UNLOAD_START 时删除
static lv_timer_t *s_charge_refresh_timer = NULL;

//新增：避免重复注册事件回调
static bool s_charge_handlers_registered = false;

//新增：从 get_vbat_percent() 读电量，刷新 label 和 meter arc_1
static void charge_ui_refresh_cb(lv_timer_t *t)
{
    lv_ui_charge *scr = (lv_ui_charge *)ui_get_scr_ptr(&guider_ui, GUI_SCREEN_CHARGE);
    if (scr == NULL || scr->charge == NULL) {
        return;
    }

    u8 percent = get_vbat_percent();
    if (percent > 100) {
        percent = 100;
    }

    //新增：label 显示 "<n>%"
    char buf[8];
    snprintf(buf, sizeof(buf), "%d%%", percent);
    lv_label_set_text(scr->charge_lbl_charge, buf);

    //新增：meter arc_1 从 0 扫到 percent*3.6° (0~360)
    lv_meter_set_indicator_start_value(scr->charge_meter_charge,
                                       scr->charge_meter_charge_scale_1_arc_1, 0);
    lv_meter_set_indicator_end_value(scr->charge_meter_charge,
                                     scr->charge_meter_charge_scale_1_arc_1,
                                     (int32_t)percent * 360 / 100);
}

//新增：screen 加载完成时启动刷新定时器，并立即刷一次
static void charge_ui_screen_loaded_cb(lv_event_t *e)
{
    if (s_charge_refresh_timer == NULL) {
        s_charge_refresh_timer = lv_timer_create(charge_ui_refresh_cb, CHARGE_UI_REFRESH_MS, NULL);
    }
    charge_ui_refresh_cb(s_charge_refresh_timer);
}

//新增：screen 卸载时停止刷新定时器，避免泄漏
static void charge_ui_screen_unloaded_cb(lv_event_t *e)
{
    if (s_charge_refresh_timer) {
        lv_timer_del(s_charge_refresh_timer);
        s_charge_refresh_timer = NULL;
    }
    //新增：charge_ui_show 用 auto_del=true 加载，screen 对象卸载后会被销毁
    //附在对象上的 event_cb 一起释放，必须在下次 show 时重新注册
    //否则新的 screen 对象没有我们的回调，SCREEN_LOADED 不触发 → timer 不启动 → label 不刷新
    s_charge_handlers_registered = false;
}

//新增：右滑手势 → 返回上一页面（参考 ui_ai_recorder.c）
static void charge_ui_gesture_cb(lv_event_t *e)
{
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
    if (dir & LV_DIR_RIGHT) {
        lv_indev_t *indev = lv_indev_get_act();
        lv_indev_reset(indev, NULL);
        lv_indev_wait_release(indev);
        charge_ui_hide();
    }
}

void charge_ui_register_handlers(lv_ui *ui)
{
    if (s_charge_handlers_registered) {
        return;
    }

    //新增：第一次访问会触发 setup_scr_charge 创建 screen 对象
    lv_obj_t *scr_obj = ui_get_setup_scr_obj(GUI_SCREEN_CHARGE);
    if (scr_obj == NULL) {
        return;
    }

    lv_obj_add_event_cb(scr_obj, charge_ui_screen_loaded_cb,   LV_EVENT_SCREEN_LOADED,      NULL);
    lv_obj_add_event_cb(scr_obj, charge_ui_screen_unloaded_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    lv_obj_add_event_cb(scr_obj, charge_ui_gesture_cb,         LV_EVENT_GESTURE,            NULL);

    s_charge_handlers_registered = true;
}

void charge_ui_show(void)
{
    if (!s_charge_handlers_registered) {
        charge_ui_register_handlers(&guider_ui);
    }
    gui_scr_t *screen = ui_get_scr(GUI_SCREEN_CHARGE);
    if (screen == NULL) {
        return;
    }
    //新增：已是活动屏时不重复压栈，避免硬件抖动重复触发
    if (gui_scr_is_act(screen)) {
        return;
    }
    //新增：push_stack=true 把当前屏压栈，pop 时即可返回
    ui_load_scr_anim(&guider_ui, screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, true);
}

void charge_ui_hide(void)
{
    //新增：复用项目其它页面的 pop 模式，重置输入避免拖拽残留
    lv_indev_t *indev = lv_indev_get_act();
    if (indev) {
        lv_indev_reset(indev, NULL);
        lv_indev_wait_release(indev);
    }
    //新增：栈空时回 wallpaper，避免右滑或拔出时卡死在充电界面
    //参考 custom.c::ui_scr_stack_pop_anim_none 的处理模式
    if (gui_scr_stack_top()) {
        ui_scr_stack_pop_anim(&guider_ui, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
    } else {
        gui_scr_t *screen = ui_get_scr(GUI_SCREEN_WALLPAPER);
        if (screen) {
            ui_load_scr_anim(&guider_ui, screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
        }
    }
}
