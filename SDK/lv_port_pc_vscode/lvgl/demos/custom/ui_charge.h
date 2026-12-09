#ifndef _UI_CHARGE_H_
#define _UI_CHARGE_H_

#include "../generated/gui_guider.h"

//新增：弹出充电界面（必须在 ui 任务上下文调用）
void charge_ui_show(void);

//新增：隐藏充电界面，返回上一页面（必须在 ui 任务上下文调用）
void charge_ui_hide(void);

//新增：注册 charge 屏幕的事件回调（custom_init 中调用一次）
void charge_ui_register_handlers(lv_ui *ui);

#endif /* _UI_CHARGE_H_ */
