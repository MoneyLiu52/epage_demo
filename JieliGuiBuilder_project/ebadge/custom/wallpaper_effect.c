//新增：壁纸特效层 —— 控件工厂 + 切换引擎
//  WALLPAPER_USE_PSRAM_EFFECT=1: 滑动动画 + AVI prewarm(逻辑自旧 ui_wallpaper_menu.c 搬移)
//  WALLPAPER_USE_PSRAM_EFFECT=0: 立即切换，无动画，仅静态图
#include "wallpaper_effect.h"
#include "custom.h"

#if !LV_USE_GUIBUILDER_SIMULATOR
#include "app_config.h"     // u8/u32 类型 + LCD_WIDTH/LCD_HEIGHT + TCFG_PSRAM_DEV_ENABLE
#include "ui/ui_api.h"
#endif

#define SCR_W          LCD_WIDTH
#define SCR_H          LCD_HEIGHT
#define SLIDE_ANIM_MS  250

#if LV_USE_JLANI && !LV_USE_GUIBUILDER_SIMULATOR
#include "src/extra/libs/jlani/jlani.h"
//新增：AVI/GPU 底层接口(库封装，不编造实现)
extern void  ani_play_ctrl(lv_obj_t *obj, int ctrl);
extern void *get_avi_opj(void *avip);
extern void *get_ani_st(void *p);
extern char *get_ani_name(void *p);
extern void  avi_jpeg_init(void *priv);
extern void *gpu_input_stream_cache_check(u32 check);
extern void *gpu_input_stream_cache_add_with_callback(void *priv, void *data, int len, u32 check, void *mmu_tb, int mmu_size, void (*read_cb)(void *, void *, void *, int));
extern void  cache_gpu_input_jpeg_data_cb(void *priv, void *dst, void *src, int len);
extern void  psram_flush_cache(void *begin, u32 len);
extern int   gpu_input_stream_cache_vaild_value_set_by_index(u32 cache_addr, u8 value);
extern void  animig_stop_task(void *ap);
extern void  animig_start_task(void *ap);
extern void  animig_close(void *ap);
extern void  jlgpu_scheduler_wait_sync(void);
extern void  gpu_input_stream_cache_reset(void);
#endif

//新增：GPU 任务同步信号量(main_gpu.c 定义并 os_sem_create 初始化的全局符号，gpu 任务在
//      gpu_task_kick 完成后 post)。slide_begin_psram 入口 pend+post 一次排空在飞 GPU 任务链，
//      避免 prewarm 撞上正在排队的 JPEG fallback GPU 任务(参照 internal ui_wallpaper_menu.c
//      wp_slide_begin L940-946；用 lv_gpu_sem 而非废弃的 jlgpu_scheduler_wait_sync，
//      后者等不到 timer 任务上下文的 md_flush)。
//注：OS_SEM 类型本文件已经 ui_api.h→lcd_drive.h→os/os_type.h 可见；os_sem_pend/post
//    原型在 os/os_api.h，此处补 include(解析路径与 lcd_drive.h 的 "os/os_type.h" 同款)。
#if WALLPAPER_USE_PSRAM_EFFECT
#include "os/os_api.h"
extern OS_SEM lv_gpu_sem;
#endif

/* ========== 新增：特效层状态 ========== */
static struct {
    lv_obj_t *display;
    lv_obj_t *temp;
    lv_obj_t *out_obj;
    bool display_avi;
    bool temp_avi;
    bool out_obj_avi;
    int  slide_dir;
    bool in_slide;
    int  pending_dir;                              // 立即切换模式：待切换方向
#if WALLPAPER_USE_PSRAM_EFFECT
    void *new_prewarm_cache;
    void *old_prewarm_cache;
    u32   new_prewarm_key;
    u32   old_prewarm_key;
#endif
} wallpaper_effect;

/* ========== 新增：GPU draw 回调钩子 ==========
 * main_gpu.c 的 AVI draw 路径无条件引用 avi_is_moving / wp_get_prewarm_cache，
 * 故两者必须始终导出：PSRAM 模式给真实实现，非 PSRAM 模式给空实现
 * (wp_get_prewarm_cache 返回 NULL → main_gpu.c 回退到 gpu_input_stream_cache_check)。
 */
#if WALLPAPER_USE_PSRAM_EFFECT
int avi_is_moving = 0;
void *wp_get_prewarm_cache(u32 key)
{
    if (key == wallpaper_effect.new_prewarm_key && wallpaper_effect.new_prewarm_cache) return wallpaper_effect.new_prewarm_cache;
    if (key == wallpaper_effect.old_prewarm_key && wallpaper_effect.old_prewarm_cache) return wallpaper_effect.old_prewarm_cache;
    return NULL;
}
#else
int avi_is_moving = 0;   // 非 PSRAM 模式恒 0(不做滑动特效)
void *wp_get_prewarm_cache(u32 key) { (void)key; return NULL; }
#endif

/* ========== 新增：控件工厂 ========== */
static lv_obj_t *wallpaper_effect_create_widget(lv_obj_t *parent, int idx)
{
    const char *path = wallpaper_manager_get_path_by_index(idx);
    if (!path || !guider_ui.wallpaper || !guider_ui.wallpaper->wallpaper) return NULL;
    lv_obj_t *obj = NULL;
    //新增：控件尺寸默认取屏幕尺寸
    lv_coord_t obj_w = SCR_W;
    lv_coord_t obj_h = SCR_H;
    //新增：AVI 播放(lv_jlani)不依赖 PSRAM，只要 JLANI 库 + 真机即可创建；
    //PSRAM 仅用于"拖动滑动特效"的 prewarm，与此处的控件创建无关。
#if LV_USE_JLANI && !LV_USE_GUIBUILDER_SIMULATOR
    if (wallpaper_manager_is_avi(idx)) {
        printf("[WPEFF] create_avi idx=%d '%s'", idx, path);
        obj = lv_jlani_create(parent);
        lv_jlani_set_src(obj, path);
        //新增：AVI 成功则改用素材分辨率
        lv_jlani_t *aniobj = (lv_jlani_t *)obj;
        if (aniobj && aniobj->ani && aniobj->imgdsc.header.w && aniobj->imgdsc.header.h) {
            //新增：控件宽须与图像宽一致，否则解码错位
            obj_w = aniobj->imgdsc.header.w;
            obj_h = aniobj->imgdsc.header.h;
        }
    } else
#endif
    {
        obj = lv_img_create(parent);
#if !LV_USE_GUIBUILDER_SIMULATOR
        lv_img_set_src(obj, path);
#endif
    }
    if (obj) {
        lv_obj_set_pos(obj, 0, 0);
        lv_obj_set_size(obj, obj_w, obj_h);
        lv_obj_add_flag(obj, LV_OBJ_FLAG_EVENT_BUBBLE);
    }
    return obj;
}

//新增：销毁控件并按类型清理 AVI 解码/GPU 资源
static void wallpaper_effect_destroy_widget(lv_obj_t *obj, bool is_avi)
{
    if (!obj) return;
    //新增：AVI 控件清理(lv_jlani 关解码)只要 JLANI 即可，与 PSRAM 无关
#if LV_USE_JLANI && !LV_USE_GUIBUILDER_SIMULATOR
    if (is_avi) {
        lv_jlani_t *aniobj = (lv_jlani_t *)obj;
        if (aniobj && aniobj->ani) {
            animig_close(aniobj->ani);
            aniobj->ani = NULL;
            aniobj->imgdsc.data = NULL;
        }
    }
#endif
    lv_obj_del(obj);
}

//新增：把控件移到菜单之下(z-order)
static void wallpaper_effect_move_below_menu(lv_obj_t *obj)
{
    if (!guider_ui.wallpaper || !guider_ui.wallpaper->wallpaper_view_menu) return;
    int menu_idx = lv_obj_get_index(guider_ui.wallpaper->wallpaper_view_menu);
    if (menu_idx > 0) lv_obj_move_to_index(obj, menu_idx - 1);
    else lv_obj_move_to_index(obj, 0);
}

//新增：X 方向滑动动画快捷函数
static void wallpaper_effect_anim_slide_x(lv_obj_t *obj, lv_coord_t from, lv_coord_t to,
                                           uint32_t duration, lv_anim_ready_cb_t ready_cb)
{
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, obj);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_x);
    lv_anim_set_values(&a, from, to);
    lv_anim_set_time(&a, duration);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    if (ready_cb) lv_anim_set_ready_cb(&a, ready_cb);
    lv_anim_start(&a);
}

/* ========== 新增：PSRAM 模式专用辅助 ========== */
#if WALLPAPER_USE_PSRAM_EFFECT
//新增：预解码 AVI 首帧到 PSRAM GPU cache
static bool wallpaper_effect_prewarm_avi(lv_obj_t *obj, bool do_init,
                                         u32 *out_key, void **out_cache)
{
    lv_jlani_t *aniobj = (lv_jlani_t *)obj;
    if (!aniobj || !aniobj->ani) return true;

    void *mv_draw = aniobj->ani;
    void *avip = get_ani_st(mv_draw);
    if (do_init && avip && !get_avi_opj(avip)) avi_jpeg_init(avip);
    void *opj = avip ? get_avi_opj(avip) : NULL;
    if (!avip || !opj) {
        if (do_init) { printf("WPDBG opj null, abort slide"); return false; }
        return true;
    }

    int _w = aniobj->imgdsc.header.w;
    int _h = aniobj->imgdsc.header.h;
    u32 _wa = (_w + 15) / 16 * 16;
    u32 _ha = (_h + 15) / 16 * 16;
    u32 _len = _wa * 2 * _ha;
    char *_name = get_ani_name(mv_draw);
    u32 _key = (u32)avip;
    if (_name) { char *_p = _name; while (*_p) _key = _key * 131 + (u8)*_p++; }
    *out_key   = _key;
    *out_cache = NULL;
    if (!gpu_input_stream_cache_check(_key)) {
        void *_ca = gpu_input_stream_cache_add_with_callback(
            opj, opj, _len, _key, NULL, 0, cache_gpu_input_jpeg_data_cb);
        if (_ca) {
            psram_flush_cache(_ca, _len);
            gpu_input_stream_cache_vaild_value_set_by_index((u32)_ca, 0xff);
            *out_cache = _ca;
            printf("WPDBG prewarm ok key:%x ca:%x", _key, (u32)_ca);
        } else if (do_init) {
            printf("WPDBG prewarm FAIL, abort slide");
            return false;
        }
    }
    return true;
}

//新增：停止 AVI play_task(避免 JPEG 硬件争抢)
static void wallpaper_effect_stop_avi_play_task(lv_obj_t *obj)
{
    lv_jlani_t *aniobj = (lv_jlani_t *)obj;
    if (aniobj && aniobj->ani) animig_stop_task(aniobj->ani);
}

//新增：滑出完成回调 —— 删控件 + 清 GPU cache + 重启当前 play_task
static void wallpaper_effect_out_ready_cb(lv_anim_t *a)
{
    lv_obj_t *obj = (lv_obj_t *)a->var;
    wallpaper_effect_destroy_widget(obj, wallpaper_effect.out_obj_avi);
    wallpaper_effect.out_obj = NULL;
    wallpaper_effect.out_obj_avi = false;
    jlgpu_scheduler_wait_sync();
    gpu_input_stream_cache_reset();
    wallpaper_effect.new_prewarm_cache = NULL;
    wallpaper_effect.old_prewarm_cache = NULL;
    wallpaper_effect.new_prewarm_key = 0;
    wallpaper_effect.old_prewarm_key = 0;
    if (wallpaper_effect.display && wallpaper_effect.display_avi) {
        lv_jlani_t *aniobj = (lv_jlani_t *)wallpaper_effect.display;
        if (aniobj && aniobj->ani) animig_start_task(aniobj->ani);
    }
    avi_is_moving = 0;
}

//新增：PSRAM 模式 slide_begin
static bool wallpaper_effect_slide_begin_psram(int dir)
{
    //新增：①avi_is_moving提前置1——让本次create_widget/prewarm期间的所有渲染帧走
    //      prewarm cache查询分支而非JPEG fallback解码（否则每帧fallback解码占住JPEG硬件，
    //      prewarm的解码永远抢不到，参照internal wp_slide_begin L936注释）
    //      ②pend+post lv_gpu_sem排空在飞GPU任务链——gpu任务在gpu_task_kick完成后post
    //      lv_gpu_sem，pend住直到上一帧GPU任务跑完，避免prewarm撞上正在排队的JPEG
    //      fallback GPU任务（参照internal wp_slide_begin L940-946；注意用lv_gpu_sem
    //      而非jlgpu_scheduler_wait_sync，后者等不到timer任务上下文的md_flush）
    avi_is_moving = 1;
    os_sem_pend(&lv_gpu_sem, 0);
    os_sem_post(&lv_gpu_sem);
    //清理残留 out_obj(快速连续滑动场景)
    if (wallpaper_effect.out_obj) {
        lv_anim_del(wallpaper_effect.out_obj, NULL);
        wallpaper_effect_destroy_widget(wallpaper_effect.out_obj, wallpaper_effect.out_obj_avi);
        wallpaper_effect.out_obj = NULL;
        wallpaper_effect.out_obj_avi = false;
        jlgpu_scheduler_wait_sync();
        gpu_input_stream_cache_reset();
        wallpaper_effect.new_prewarm_cache = NULL;
        wallpaper_effect.old_prewarm_cache = NULL;
        wallpaper_effect.new_prewarm_key = 0;
        wallpaper_effect.old_prewarm_key = 0;
    }
    int target = wallpaper_manager_get_next_index(dir);
    wallpaper_effect.temp = wallpaper_effect_create_widget(guider_ui.wallpaper->wallpaper, target);
    wallpaper_effect.temp_avi = wallpaper_manager_is_avi(target);
#if 0 //原代码保留：入口已提前置 avi_is_moving=1(见函数开头)，早退前必须回滚，否则残留 1
    if (!wallpaper_effect.temp) return false;
#else
    //新增：早退路径回滚 avi_is_moving=0(入口已提前置 1，残留 1 会导致后续渲染永远走 cache 查询分支)
    if (!wallpaper_effect.temp) { avi_is_moving = 0; return false; }
#endif

    if (wallpaper_effect.temp_avi) {
        if (!wallpaper_effect_prewarm_avi(wallpaper_effect.temp, true,
              &wallpaper_effect.new_prewarm_key, &wallpaper_effect.new_prewarm_cache)) {
            wallpaper_effect_destroy_widget(wallpaper_effect.temp, true);
            wallpaper_effect.temp = NULL;
            wallpaper_effect.temp_avi = false;
#if 0 //原代码保留：入口已提前置 avi_is_moving=1，早退前必须回滚
            return false;
#else
            //新增：早退路径回滚 avi_is_moving=0(同上，防残留 1 导致渲染永远走 cache 查询分支)
            avi_is_moving = 0;
            return false;
#endif
        }
    }
    if (wallpaper_effect.display_avi) {
        wallpaper_effect_prewarm_avi(wallpaper_effect.display, false,
              &wallpaper_effect.old_prewarm_key, &wallpaper_effect.old_prewarm_cache);
    }
    if (wallpaper_effect.temp_avi)    wallpaper_effect_stop_avi_play_task(wallpaper_effect.temp);
    if (wallpaper_effect.display_avi) wallpaper_effect_stop_avi_play_task(wallpaper_effect.display);

    wallpaper_effect_move_below_menu(wallpaper_effect.temp);
    lv_obj_set_x(wallpaper_effect.temp, dir > 0 ? SCR_W : -SCR_W);
    wallpaper_effect.slide_dir = dir;
#if 0 //原代码保留：avi_is_moving=1 已提前到函数入口(保证 create_widget/prewarm 期间渲染帧即走 cache 分支)
    avi_is_moving = 1;
#else
    //新增：avi_is_moving = 1 已提前至函数入口第一件事，此处不再重复置位；slide_dir 等赋值保持原样
#endif
    return true;
}
#endif // WALLPAPER_USE_PSRAM_EFFECT

/* ========== 新增：对外统一接口 ========== */
void wallpaper_effect_init(void)
{
    static bool bound = false;
    if (!bound) {
        wallpaper_manager_bind_display_ops(wallpaper_effect_hide_display,
                                           wallpaper_effect_load_current);
        bound = true;
    }
}

void wallpaper_effect_reset(void)
{
    //SCREEN_UNLOADED：控件由 LVGL 卸屏自动删除，这里只清指针与状态(链表由 manager 保留)
    if (wallpaper_effect.out_obj) lv_anim_del(wallpaper_effect.out_obj, NULL);
    wallpaper_effect.out_obj = NULL;
    wallpaper_effect.temp = NULL;
    wallpaper_effect.display = NULL;
    wallpaper_effect.display_avi = false;
    wallpaper_effect.temp_avi = false;
    wallpaper_effect.out_obj_avi = false;
    wallpaper_effect.in_slide = false;
    wallpaper_effect.pending_dir = 0;
}

void wallpaper_effect_load(int idx)
{
    if (!guider_ui.wallpaper || !guider_ui.wallpaper->wallpaper) return;
    if (guider_ui.wallpaper->wallpaper_img_1)
        lv_obj_add_flag(guider_ui.wallpaper->wallpaper_img_1, LV_OBJ_FLAG_HIDDEN);
    if (wallpaper_effect.display) {
        lv_anim_del(wallpaper_effect.display, NULL);
        wallpaper_effect_destroy_widget(wallpaper_effect.display, wallpaper_effect.display_avi);
        wallpaper_effect.display = NULL;
        wallpaper_effect.display_avi = false;
    }
    if (idx < 0 || idx >= wallpaper_manager_get_count()) return;
    wallpaper_effect.display = wallpaper_effect_create_widget(guider_ui.wallpaper->wallpaper, idx);
    if (wallpaper_effect.display) {
        wallpaper_effect.display_avi = wallpaper_manager_is_avi(idx);
        lv_obj_clear_flag(wallpaper_effect.display, LV_OBJ_FLAG_HIDDEN);
        lv_obj_move_to_index(wallpaper_effect.display, 0);
    }
    wallpaper_manager_set_current_index(idx);
}

bool wallpaper_effect_slide_begin(int dir)
{
    if (wallpaper_manager_get_count() < 2 || wallpaper_effect.in_slide) return false;
    bool ok;
#if WALLPAPER_USE_PSRAM_EFFECT
    ok = wallpaper_effect_slide_begin_psram(dir);
#else
    //立即切换：仅记录方向，不动控件
    wallpaper_effect.pending_dir = dir;
    ok = true;
#endif
    if (ok) wallpaper_effect.in_slide = true;
    return ok;
}

void wallpaper_effect_slide_update(lv_coord_t dx)
{
#if WALLPAPER_USE_PSRAM_EFFECT
    if (!wallpaper_effect.display || !wallpaper_effect.temp) return;
    lv_obj_set_x(wallpaper_effect.display, dx);
    int base = wallpaper_effect.slide_dir > 0 ? SCR_W : -SCR_W;
    lv_obj_set_x(wallpaper_effect.temp, base + dx);
#else
    (void)dx; //立即切换：不跟随手指
#endif
}

void wallpaper_effect_slide_end(bool commit)
{
#if WALLPAPER_USE_PSRAM_EFFECT
    wallpaper_effect.in_slide = false;
    if (!wallpaper_effect.display) return;
    if (commit && wallpaper_effect.temp) {
        int target = wallpaper_manager_get_next_index(wallpaper_effect.slide_dir);
        wallpaper_effect.out_obj = wallpaper_effect.display;
        wallpaper_effect.out_obj_avi = wallpaper_effect.display_avi;
        wallpaper_effect_anim_slide_x(wallpaper_effect.out_obj,
            lv_obj_get_x(wallpaper_effect.out_obj),
            wallpaper_effect.slide_dir > 0 ? -SCR_W : SCR_W,
            SLIDE_ANIM_MS, wallpaper_effect_out_ready_cb);
        wallpaper_effect_anim_slide_x(wallpaper_effect.temp,
            lv_obj_get_x(wallpaper_effect.temp), 0, SLIDE_ANIM_MS, NULL);
        wallpaper_effect.display = wallpaper_effect.temp;
        wallpaper_effect.display_avi = wallpaper_effect.temp_avi;
        wallpaper_effect.temp = NULL;
        wallpaper_effect.temp_avi = false;
        wallpaper_manager_set_current_index(target);
    } else {
        wallpaper_effect_anim_slide_x(wallpaper_effect.display,
            lv_obj_get_x(wallpaper_effect.display), 0, SLIDE_ANIM_MS, NULL);
        if (wallpaper_effect.temp) {
            wallpaper_effect.out_obj = wallpaper_effect.temp;
            wallpaper_effect.out_obj_avi = wallpaper_effect.temp_avi;
            wallpaper_effect_anim_slide_x(wallpaper_effect.temp,
                lv_obj_get_x(wallpaper_effect.temp),
                wallpaper_effect.slide_dir > 0 ? SCR_W : -SCR_W,
                SLIDE_ANIM_MS, wallpaper_effect_out_ready_cb);
            wallpaper_effect.temp = NULL;
            wallpaper_effect.temp_avi = false;
        }
    }
#else
    //立即切换
    wallpaper_effect.in_slide = false;
    if (commit && wallpaper_effect.pending_dir) {
        int target = wallpaper_manager_get_next_index(wallpaper_effect.pending_dir);
        wallpaper_effect_load(target);   //销毁旧 display + 建新 = 无动画切换
    }
    wallpaper_effect.pending_dir = 0;
#endif
}

bool wallpaper_effect_is_sliding(void) { return wallpaper_effect.in_slide; }

/* ========== 新增：删除流程 display ops(依赖倒置，由 manager 调用) ========== */
void wallpaper_effect_hide_display(void)
{
    if (!wallpaper_effect.display) return;
    lv_obj_add_flag(wallpaper_effect.display, LV_OBJ_FLAG_HIDDEN);
    //新增：AVI 停 play_task 只需 JLANI(防删文件时解码器仍读)，与 PSRAM 无关
#if LV_USE_JLANI && !LV_USE_GUIBUILDER_SIMULATOR
    if (wallpaper_effect.display_avi) {
        lv_jlani_t *aniobj = (lv_jlani_t *)wallpaper_effect.display;
        if (aniobj && aniobj->ani) animig_stop_task(aniobj->ani);
    }
#endif
    //新增：仅 PSRAM 模式有 prewarm cache，需等 GPU + 清 cache
#if WALLPAPER_USE_PSRAM_EFFECT
    if (wallpaper_effect.display_avi) {
        jlgpu_scheduler_wait_sync();
        gpu_input_stream_cache_reset();
    }
#endif
}

void wallpaper_effect_load_current(void)
{
    int idx = wallpaper_manager_get_current_index();
    if (idx < 0) {
        //删空了：清 display
        if (wallpaper_effect.display) {
            wallpaper_effect_destroy_widget(wallpaper_effect.display, wallpaper_effect.display_avi);
            wallpaper_effect.display = NULL;
            wallpaper_effect.display_avi = false;
        }
        return;
    }
    const char *path = wallpaper_manager_get_path_by_index(idx);
    bool want_avi = wallpaper_manager_is_avi(idx);
    //优先复用控件：同类直接 set_src(贴合"设置 src 恢复显示")
    if (wallpaper_effect.display && wallpaper_effect.display_avi == want_avi && path) {
#if LV_USE_JLANI && !LV_USE_GUIBUILDER_SIMULATOR
        if (want_avi) lv_jlani_set_src(wallpaper_effect.display, path);
        else
#endif
        {
#if !LV_USE_GUIBUILDER_SIMULATOR
            lv_img_set_src(wallpaper_effect.display, path);
#endif
        }
        lv_obj_clear_flag(wallpaper_effect.display, LV_OBJ_FLAG_HIDDEN);
    } else {
        //异类(img<->avi)或无控件：销毁重建
        wallpaper_effect_load(idx);
    }
}
