#include "system/includes.h"
#include "app_msg.h"
#include "battery_manager.h"
#include "asm/charge.h"

//新增：LDO5V 事件转发到 LVGL 充电界面；仅在不开 CHGBOX 且不开内部充电时启用本模块
#if !(defined(TCFG_CHARGE_BOX_ENABLE) && TCFG_CHARGE_BOX_ENABLE) \
    && !(defined(TCFG_CHARGE_ENABLE) && TCFG_CHARGE_ENABLE)

//新增：UI 层提供，运行时跨任务调用必须切到 "ui" 任务上下文
extern void charge_ui_show(void);
extern void charge_ui_hide(void);

//新增：把回调转发到 ui 任务执行，避免 LVGL 跨线程访问
static void charge_soc_post_to_ui(void (*cb)(void))
{
    int argv[3];
    argv[0] = (int)cb;
    argv[1] = 0;
    os_taskq_post_type("ui", Q_CALLBACK, 2, argv);
}

//新增：处理 LDO5V_IN / LDO5V_OFF，弹出/隐藏充电界面
static int charge_soc_msg_handler(int *msg)
{
    switch (msg[0]) {
    case CHARGE_EVENT_LDO5V_IN:
        // charge_soc_post_to_ui(charge_ui_show);
        break;
    case CHARGE_EVENT_LDO5V_OFF:
        charge_soc_post_to_ui(charge_ui_hide);
        break;
    default:
        break;
    }
    return false;
}

APP_MSG_HANDLER(charge_soc_msg_entry) = {
    .owner      = 0xff,
    .from       = MSG_FROM_BATTERY,
    .handler    = charge_soc_msg_handler,
};

#endif /* !CHGBOX && !CHARGE */
