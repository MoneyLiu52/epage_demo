/**
 * @file custom.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lvgl.h"
#include "custom.h"
#include <time.h>
#include "indev_pointer_card.h"
//新增：充电界面 LDO5V 事件 UI 处理
#include "ui_charge.h"
/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

//新增：屏保/亮屏相关外部接口（在lv_port_pc_vscode/main/src/main.c中实现）
extern uint8_t lv_get_screen_saver_status(void);
extern void hall_screen_recover(void);

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**
 * Create a demo application
 */

void custom_init(lv_ui *ui)
{
    /* Add your codes here */
    // indev_pointer_card_init();
    // ui_scan_view();
    // ui_card_custom_card_list_init();
    //新增：注册充电界面事件回调（LDO5V 插入由 charge_soc.c 触发）
    charge_ui_register_handlers(ui);
}
void ui_scr_stack_pop_anim_none() {
    lv_indev_t *indev = lv_indev_get_act();
    lv_indev_reset(indev, NULL);      // 重置输入设备状态
    lv_indev_wait_release(indev);     // 再次确保释放
    if (gui_scr_stack_top()) {
        ui_scr_stack_pop_anim(&guider_ui, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
    } else {
        gui_scr_t * screen = ui_get_scr(GUI_SCREEN_WALLPAPER);
        ui_load_scr_anim(&guider_ui, screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
    }
}

void ui_scr_stack_pop_anim_none_with_default_page(int scr_id) {
    lv_indev_t *indev = lv_indev_get_act();
    lv_indev_reset(indev, NULL);      // 重置输入设备状态
    lv_indev_wait_release(indev);     // 再次确保释放
    if (gui_scr_stack_top()) {
        ui_scr_stack_pop_anim(&guider_ui, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
    } else {
        gui_scr_t * screen = ui_get_scr(scr_id);
        ui_load_scr_anim(&guider_ui, screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
    }
}

//======================================================================
//新增：以下函数为 lcd_ui_return_page.c 的"实现层"接口封装
//逻辑层（lcd_ui_return_page.c）只决定何时调用，具体如何加载/查询屏幕状态由本文件实现
//======================================================================

//新增：加载指定page_id的screen，并push到screen stack（is_push_stack=true）
void lcd_ui_impl_load_scr(int page_id)
{
    gui_scr_t *screen = ui_get_scr(page_id);
    if (screen == NULL) {
        return;
    }
    ui_load_scr_anim(&guider_ui, screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, true);
}

//新增：弹出screen stack栈顶页面（不push当前页面，用于抢占pop后回溯）
//内部先重置输入设备状态，避免拖拽中切屏导致的输入残留（与ui_scr_stack_pop_anim_none一致）
void lcd_ui_impl_scr_stack_pop(void)
{
    lv_indev_t *indev = lv_indev_get_act();
    lv_indev_reset(indev, NULL);
    lv_indev_wait_release(indev);
    ui_scr_stack_pop_anim(&guider_ui, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
}

//新增：获取当前活动screen的id；若gui_scr_get_act()返回NULL则返回-1
int lcd_ui_impl_get_act_scr_id(void)
{
    gui_scr_t *act = gui_scr_get_act();
    if (act == NULL) {
        return -1;
    }
    return (int)gui_scr_get_id(act);
}

//新增：获取屏保/灭屏状态（1=灭屏，0=亮屏）
int lcd_ui_impl_get_screen_saver_status(void)
{
    return (int)lv_get_screen_saver_status();
}

//新增：触发亮屏（异步：内部通过os_taskq_post_type向UI task投递Q_USER消息）
void lcd_ui_impl_wakeup_screen(void)
{
    hall_screen_recover();
}

//新增：判断page_id是否已注册（使用ui_get_scr查询，对已知id即使未实例化也会注册gui_scr_t）
int lcd_ui_impl_is_page_registered(int page_id)
{
    return (ui_get_scr(page_id) != NULL) ? 1 : 0;
}

void ui_container_click_effect(lv_obj_t *obj, int event) {
    if (event == LV_EVENT_PRESSED) {
        // 变白色，变透明度30%
        lv_obj_set_style_bg_color(obj, lv_color_white(), 0);
        lv_obj_set_style_bg_opa(obj, LV_OPA_70, 0);
    } else if (event == LV_EVENT_RELEASED || event == LV_EVENT_CLICKED) {
        lv_obj_remove_local_style_prop(obj, LV_STYLE_BG_COLOR, 0);
        lv_obj_remove_local_style_prop(obj, LV_STYLE_BG_OPA, 0);
    }
}

void ui_img_press_zoom_effect(lv_obj_t* obj, int event, float ratio) {
    if (!obj) {
        return;
    }
    if (event == LV_EVENT_CLICKED || event == LV_EVENT_RELEASED) {
        lv_img_set_zoom(obj, LV_IMG_ZOOM_NONE);
    } else if (event == LV_EVENT_PRESSED) {
        lv_img_set_zoom(obj, LV_IMG_ZOOM_NONE*ratio);
    }
}

/*
* 模型消息发送--数组类型
* 模型id
* 模型消息
* 模型消息长度
* refr_now 0是等屏幕下一个刷新周期再一起刷新（最好是），1是立即刷新
*/
#if LV_USE_GUIBUILDER_SIMULATOR
static uint32_t mmsg_id = 0;
static uint32_t mmsg_len = 0;
static void *ptr_p = 0;
void *lvgl_module_msg_get_ptr(unsigned int msg_id, unsigned int len)
{
    mmsg_id = msg_id;
    mmsg_len = len;
    ptr_p = malloc(len);
    return ptr_p;
}

int lvgl_module_msg_send_ptr(void *ptr, char refr_now)
{
    gui_msg_send(mmsg_id, ptr, mmsg_len);
    free(ptr_p);
}
#endif


//更新电量 imglist
void ui_topstatus_update_battery(lv_obj_t * lv_obj)
{
    #if !LV_USE_GUIBUILDER_SIMULATOR
    int battery = sbox_battery_box_get();
    // 返回值（0-100）划分六个等级（0~5），来选择对应的img list
    // 0:馈电(0-16), 1:一格(17-33), 2:两格(34-50), 3:三格(51-67), 4:四格(68-84), 5:五格(85-100)
    int level = 0;

    if (battery >= 85) {
        level = 5;  // 满格 (85-100)
    } else if (battery >= 68) {
        level = 4;  // 四格 (68-84)
    } else if (battery >= 51) {
        level = 3;  // 三格 (51-67)
    } else if (battery >= 34) {
        level = 2;  // 两格 (34-50)
    } else if (battery >= 17) {
        level = 1;  // 一格 (17-33)
    } else {
        level = 0;  // 馈电 (0-16)
    }

    lv_imglist_set_act(lv_obj, level);
    #endif
}

//更新蓝牙状态 img 修改遮罩
void ui_topstatus_update_bt_status(lv_obj_t * lv_obj)
{
    #if !LV_USE_GUIBUILDER_SIMULATOR
    // 如果ble连接上了，将遮罩设为100%
    if(sbox_ble_connect_flag_get())
    {
        lv_obj_set_style_img_recolor_opa(lv_obj, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    }
    #endif
}

//更新左耳状态 img 修改遮罩
void ui_topstatus_update_l_ear_status(lv_obj_t * lv_obj)
{
    #if !LV_USE_GUIBUILDER_SIMULATOR
    // 如果左耳不在仓内充电，将遮罩设为100%
    if(!sbox_left_charging_get())
    {
        lv_obj_set_style_img_recolor_opa(lv_obj, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    }
    #endif
}

//更新右耳状态 img 修改遮罩
void ui_topstatus_update_r_ear_status(lv_obj_t * lv_obj)
{
    #if !LV_USE_GUIBUILDER_SIMULATOR
    int status = sbox_right_charging_get();
    // 如果右耳不在仓内充电，将遮罩设为100%
    if(!sbox_right_charging_get())
    {
        lv_obj_set_style_img_recolor_opa(lv_obj, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    }
    #endif
}

//更新左耳电量 label
void ui_topstatus_update_l_ear_battery(lv_obj_t * lv_obj)
{
    #if !LV_USE_GUIBUILDER_SIMULATOR
    int battery = sbox_battery_left_get();
    // 设置电量label
    char battery_text[32];
    snprintf(battery_text, sizeof(battery_text), "%d%%", battery);

    lv_label_set_text(lv_obj, battery_text);
    #endif
}

//更新右耳电量 lable
void ui_topstatus_update_r_ear_battery(lv_obj_t * lv_obj)
{
    #if !LV_USE_GUIBUILDER_SIMULATOR
    int battery = sbox_battery_right_get();
    // 设置电量label
    char battery_text[32];
    snprintf(battery_text, sizeof(battery_text), "%d%%", battery);

    lv_label_set_text(lv_obj, battery_text);
    #endif
}
