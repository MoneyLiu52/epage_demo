#include "custom.h"
#include "wallpaper_manager.h"
#include "wallpaper_effect.h"

#if !LV_USE_GUIBUILDER_SIMULATOR
#include "app_config.h"
#include "ui/ui_api.h"
#endif

#define MENU_HEIGHT      LCD_HEIGHT
#define DIR_LOCK_PX      3
#define SWIPE_COMMIT_PX  (LCD_WIDTH / 3)

/* ========== 新增：手势状态(文件作用域) ========== */
static lv_point_t wp_press_pt;
static lv_coord_t wp_menu_y0;
static bool wp_dir_locked;
static bool wp_is_horz;

//新增：判断触摸对象是否属于菜单区域
static bool wallpaper_is_menu_obj(lv_obj_t *obj)
{
    if (!guider_ui.wallpaper) return false;
    lv_obj_t *menu = guider_ui.wallpaper->wallpaper_view_menu;
    while (obj) {
        if (obj == menu) return true;
        obj = lv_obj_get_parent(obj);
    }
    return false;
}

//新增：按下处理
static void wallpaper_on_pressed(void)
{
    lv_indev_get_point(lv_indev_get_act(), &wp_press_pt);
    wp_menu_y0 = lv_obj_get_y(guider_ui.wallpaper->wallpaper_view_menu);
    wp_dir_locked = false;
    wp_is_horz = false;
}

//新增：滑动中处理 —— 水平切换委托 effect，下拉菜单委托本地
static void wallpaper_on_pressing(bool on_menu)
{
    lv_point_t pt;
    lv_indev_get_point(lv_indev_get_act(), &pt);
    lv_coord_t dx = pt.x - wp_press_pt.x;
    lv_coord_t dy = pt.y - wp_press_pt.y;

    if (!wp_dir_locked) {
        if (abs(dx) >= DIR_LOCK_PX || abs(dy) >= DIR_LOCK_PX) {
            wp_dir_locked = true;
            wp_is_horz = (abs(dx) > abs(dy));
            if (wp_is_horz && !on_menu && wallpaper_manager_get_count() >= 2) {
                wallpaper_effect_slide_begin(dx < 0 ? 1 : -1);
            }
        }
        return;
    }

    if (wp_is_horz && wallpaper_effect_is_sliding()) {
        wallpaper_effect_slide_update(dx);
    } else if (!wp_is_horz) {
        lv_coord_t next_y = wp_menu_y0 + dy;
        if (next_y > 0) next_y = 0;
        if (next_y < -MENU_HEIGHT) next_y = -MENU_HEIGHT;
        lv_obj_set_y(guider_ui.wallpaper->wallpaper_view_menu, next_y);
    }
}

static void view_menu_anim_ready_callback(lv_anim_t *anim)
{
    lv_obj_set_style_opa(guider_ui.wallpaper->wallpaper_view_menu, LV_OPA_100, 0);
}

//新增：释放处理
static void wallpaper_on_released(void)
{
    if (wp_is_horz && wallpaper_effect_is_sliding()) {
        lv_point_t pt;
        lv_indev_get_point(lv_indev_get_act(), &pt);
        lv_coord_t dx = pt.x - wp_press_pt.x;
        wallpaper_effect_slide_end(abs(dx) >= SWIPE_COMMIT_PX);
    } else if (!wp_is_horz) {
        //下拉菜单吸附
        lv_coord_t final_y = lv_obj_get_y(guider_ui.wallpaper->wallpaper_view_menu);
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, guider_ui.wallpaper->wallpaper_view_menu);
        lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_y);
        lv_anim_set_time(&a, 200);
        lv_anim_set_ready_cb(&a, view_menu_anim_ready_callback);
        lv_anim_set_values(&a, final_y, final_y > -MENU_HEIGHT / 2 ? 0 : -MENU_HEIGHT);
        lv_anim_start(&a);
    }
    wp_dir_locked = false;
    wp_is_horz = false;
}

void wallpaper_menu_scr_event(lv_obj_t *obj, int event)
{
    //过滤绘制事件
    if (event >= LV_EVENT_COVER_CHECK && event <= LV_EVENT_DRAW_PART_END) return;

    //屏幕卸载：清控件状态(manager 链表保留)
    if (event == LV_EVENT_SCREEN_UNLOADED) {
        wallpaper_effect_reset();
        return;
    }
    //手指滑过子控件导致 PRESS_LOST：兜底结束滑动
    if (event == LV_EVENT_PRESS_LOST) {
        if (wallpaper_effect_is_sliding()) wallpaper_effect_slide_end(false);
        return;
    }
    //首次进入：注册 display ops + 扫描建表 + 加载当前
    if (event == LV_EVENT_SCREEN_LOADED) {
        wallpaper_effect_init();
        wallpaper_manager_init();
        wallpaper_effect_load(wallpaper_manager_get_current_index());
        return;
    }

    if (event != LV_EVENT_PRESSED && event != LV_EVENT_PRESSING &&
        event != LV_EVENT_RELEASED && event != LV_EVENT_LONG_PRESSED)
        return;

    bool on_menu = wallpaper_is_menu_obj(obj);
    if (event == LV_EVENT_PRESSED)  { wallpaper_on_pressed(); return; }
    if (event == LV_EVENT_PRESSING) { wallpaper_on_pressing(on_menu); return; }
    if (event == LV_EVENT_RELEASED) { wallpaper_on_released(); return; }
}

void wallpaper_menu_slidebar_event(lv_obj_t *obj, int event) {}

/* ========== 亮度/音量条(原样保留) ========== */
#if !LV_USE_GUIBUILDER_SIMULATOR
extern int lcd_drv_backlight_ctrl(u8 percent);
extern s16 app_audio_get_max_volume(void);
extern s16 app_audio_get_volume(u8 state);
extern void app_audio_set_volume(u8 state, s16 volume, u8 fade);
extern int ui_lcd_backlight_get(void);
#ifndef UI_LIGHT_LEVEL_MAX
#define UI_LIGHT_LEVEL_MAX 10
#endif
#ifndef APP_AUDIO_STATE_MUSIC
#define APP_AUDIO_STATE_MUSIC 1
#endif
#endif

static int get_system_volume_percent(void)
{
#if !LV_USE_GUIBUILDER_SIMULATOR
    s16 max_vol = app_audio_get_max_volume();
    if (max_vol <= 0) return -1;
    s16 vol = app_audio_get_volume(APP_AUDIO_STATE_MUSIC);
    int pct = (int)vol * 100 / max_vol;
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    return pct;
#else
    return -1;
#endif
}

static int get_system_brightness_percent(void)
{
#if !LV_USE_GUIBUILDER_SIMULATOR
    int lvl = ui_lcd_backlight_get();
    if (lvl <= 0) return -1;
    int pct = lvl * 100 / UI_LIGHT_LEVEL_MAX;
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    return pct;
#else
    return -1;
#endif
}

static void apply_bar_value(lv_obj_t *obj, int32_t value)
{
#if !LV_USE_GUIBUILDER_SIMULATOR
    if (!guider_ui.wallpaper) return;
    if (obj == guider_ui.wallpaper->wallpaper_bar_brightness) {
        if (value < 10) value = 10;
        if (value > 100) value = 100;
        lcd_drv_backlight_ctrl((u8)value);
    } else if (obj == guider_ui.wallpaper->wallpaper_bar_volume) {
        int max_vol = app_audio_get_max_volume();
        int vol = 0;
        if (max_vol > 0) {
            vol = (value * max_vol / 100);
            if (vol > max_vol) vol = max_vol;
            app_audio_set_volume(APP_AUDIO_STATE_MUSIC, vol, 1);
        }
        printf("max_vol %d, vol %d\n", max_vol, vol);
    }
#endif
}

static void bar_anim_cb(lv_obj_t *obj, int32_t v)
{
    lv_bar_set_value(obj, v, LV_ANIM_OFF);
    apply_bar_value(obj, v);
}

#define BAR_INERTIA 12

void wallpaper_bar_event(lv_obj_t *obj, int event)
{
    static lv_point_t start_point;
    static int32_t start_value = 0;
    static int32_t sample_value = 0;
    static uint32_t sample_tick = 0;
    static lv_obj_t *vol_inited_obj = NULL;
    static lv_obj_t *bright_inited_obj = NULL;
    if (!guider_ui.wallpaper) return;
    if (obj == guider_ui.wallpaper->wallpaper_bar_volume) {
        if (vol_inited_obj != obj) {
            int pct = get_system_volume_percent();
            if (pct >= 0) lv_bar_set_value(obj, pct, LV_ANIM_OFF);
            vol_inited_obj = obj;
        }
    } else if (obj == guider_ui.wallpaper->wallpaper_bar_brightness) {
        if (bright_inited_obj != obj) {
            int pct = get_system_brightness_percent();
            if (pct >= 0) lv_bar_set_value(obj, pct, LV_ANIM_OFF);
            bright_inited_obj = obj;
        }
    }

    if (event == LV_EVENT_PRESSED) {
        lv_anim_del(obj, NULL);
        lv_indev_get_point(lv_indev_get_act(), &start_point);
        start_value = lv_bar_get_value(obj);
        sample_value = start_value;
        sample_tick = lv_tick_get();
    } else if (event == LV_EVENT_PRESSING) {
        lv_point_t point;
        lv_indev_get_point(lv_indev_get_act(), &point);
        int32_t delta = (point.x - start_point.x) * 100 / 224;
        int32_t new_val = start_value + delta;
        int32_t bar_min = lv_bar_get_min_value(obj);
        int32_t bar_max = lv_bar_get_max_value(obj);
        if (new_val < bar_min) new_val = bar_min;
        if (new_val > bar_max) new_val = bar_max;
        lv_bar_set_value(obj, new_val, LV_ANIM_OFF);
        apply_bar_value(obj, new_val);
        uint32_t now = lv_tick_get();
        if (now - sample_tick >= 30) { sample_value = new_val; sample_tick = now; }
    } else if (event == LV_EVENT_RELEASED) {
        int32_t cur = lv_bar_get_value(obj);
        int32_t bar_min = lv_bar_get_min_value(obj);
        int32_t bar_max = lv_bar_get_max_value(obj);
        uint32_t now = lv_tick_get();
        uint32_t dt = now - sample_tick;
        int32_t vel_per_frame = 0;
        if (dt > 5 && dt < 300) vel_per_frame = (cur - sample_value) * 33 / (int32_t)dt;
        int32_t distance = vel_per_frame * BAR_INERTIA;
        int32_t range = bar_max - bar_min;
        int32_t max_dist = range / 2;
        if (distance > max_dist) distance = max_dist;
        if (distance < -max_dist) distance = -max_dist;
        int32_t target = cur + distance;
        if (target < bar_min) target = bar_min;
        if (target > bar_max) target = bar_max;
        if (target != cur) {
            int32_t d = target - cur; if (d < 0) d = -d;
            uint32_t duration = d * 6 + 200;
            if (duration > 600) duration = 600;
            lv_anim_t a;
            lv_anim_init(&a);
            lv_anim_set_var(&a, obj);
            lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)bar_anim_cb);
            lv_anim_set_values(&a, cur, target);
            lv_anim_set_time(&a, duration);
            lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
            lv_anim_start(&a);
        }
        apply_bar_value(obj, target);
        start_value = 0; sample_value = 0;
    }
}

void ui_reboot_or_shutdown(int reset)
{
#if !LV_USE_GUIBUILDER_SIMULATOR
    cpu_reset();
#endif
}
