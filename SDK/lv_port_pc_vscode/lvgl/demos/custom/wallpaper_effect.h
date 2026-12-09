//新增：壁纸特效层头文件 —— 控件工厂 + 切换引擎(对调用方屏蔽 PSRAM 开关)
#ifndef __WALLPAPER_EFFECT_H_
#define __WALLPAPER_EFFECT_H_
#ifdef __cplusplus
extern "C" {
#endif

#include "wallpaper_manager.h"
#include "custom.h"   // lv_coord_t / lv_obj_t 等 LVGL 类型

void  wallpaper_effect_init(void);                       // 注册 display ops(幂等)
void  wallpaper_effect_reset(void);                      // SCREEN_UNLOADED 清控件指针(链表保留)
void  wallpaper_effect_load(int idx);                    // 加载 idx 为当前显示控件
bool  wallpaper_effect_slide_begin(int dir);             // 开始切换(dir=+1/-1)
void  wallpaper_effect_slide_update(lv_coord_t dx);      // 跟随手指
void  wallpaper_effect_slide_end(bool commit);           // 结束(commit=是否真的换)
bool  wallpaper_effect_is_sliding(void);
void  wallpaper_effect_hide_display(void);               // 删除流程：隐藏当前控件
void  wallpaper_effect_load_current(void);               // 删除流程：set src 恢复显示

#ifdef __cplusplus
}
#endif
#endif /* __WALLPAPER_EFFECT_H_ */
