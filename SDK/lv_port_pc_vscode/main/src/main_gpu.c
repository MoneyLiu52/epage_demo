#include "../../lv_conf.h"
/*********************
 *      INCLUDES
 *********************/
#define _DEFAULT_SOURCE /* needed for usleep() */
#ifdef WIN32
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include "lv_drv_conf.h"
#endif
#include "../../lvgl/lvgl.h"
#include "../../lvgl/examples/lv_examples.h"
#include "../../lvgl/demos/lv_demos.h"

#include "../../lvgl/src/extra/libs/jlparse/lv_jlparse.h"

#include "../../lvgl/src/extra/libs/jlparse/lv_jlparse.h"

#include "../../lvgl/src/extra/libs/jlres/jlres.h"

#include "../../lvgl/src/misc/lv_lru.h"

#include "../../../lv_port_pc_vscode/ui/ui_get_res.h"

#include "cube.h"
#define BOOL_DEFINE_CONFLICT
#include "asm/wdt.h"
#include "os/os_api.h"
#include "../../ui/ui.h"
#define BOOL_DEFINE_CONFLICT
// #include "lv_port_disp.h"
#include "../../lvgl/lvgl.h"
#include "rect.h"
#include "os/os_api.h"
#include "perf_counter/perf_counter.h"
#include "ui/lcd/lcd_drive.h"
#include "ui/lcd/lcd_conf.h"
#include "typedef.h"
#include "rect.h"
#include "res/resfile.h"

#include "dbi.h"
#include "jlgpu_math.h"		// matrix
#include "jlgpu_driver.h"	// gpu driver
#include "ui_resource.h"	// JL UI resource
#include "ui_expand/ui_expand.h"	// macro defined

#include "gpu_port.h"		// module head file
#include "gpu_draw.h"		// custom draw head file

#include "ui_expand/buffer_manager.h"

#include "ui_core.h"
#include "ui_measure.h"

#include "ui/lcd/lcd_drive.h"
#include "res/mem_var.h"
#include "football.h"

#include "gpu_demo.h"

#include "ui_api.h"

//新增：引入SDK全局配置头，提供AVI_CRC_DEBUG_V3调试开关宏定义（默认0时本文件插桩全部编译剔除）
#include "app_config.h"

#include "../../lv_conf.h"
// #include "B/b.h"

const int __LV_COLOR_DEPTH = LV_COLOR_DEPTH;
const int  __TCFG_PSRAM_DEV_ENABLE = TCFG_PSRAM_DEV_ENABLE;
const int  __LV_MEM_CUSTOM = LV_MEM_CUSTOM;

extern void *gpu_input_stream_cache_check(u32 check);
extern void *gpu_input_stream_cache_add_with_callback(void *priv, void *data, int len, u32 check, void *mmu_tb, int mmu_size, void (*read_cb)(void *priv, void *dst, void *src, int len));
extern void cache_gpu_input_jpeg_data_cb(void *priv, void *dst, void *src, int len);
extern void psram_flush_cache(void *begin, u32 len);
extern void *psram_cache_2_no_cache(void *pv);
extern int gpu_input_stream_cache_vaild_value_set_by_index(u32 cache_addr, u8 value);

static void disp_flush(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p)
{
  // memset((uint8_t*)color_p, 0xff, 1024);
  // printf("area x1:%d,y1:%d,x2:%d,y2:%d\n", area->x1, area->y1, area->x2, area->y2);
    extern void lcd_wait_busy();
    extern void lcd_set_draw_area(int xstart, int xend, int ystart, int yend);
    extern void lcd_draw_kistart(uint8_t *buf, int xstart, int xend, int ystart, int yend);
    extern void lcd_draw(uint8_t *buf, int xstart, int xend, int ystart, int yend);

#if LV_USE_CUSTOM_GPU
    extern void szjl_gpu_disp_flush(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p);
    szjl_gpu_disp_flush(disp_drv, area, color_p);
#else
    extern OS_SEM lv_te_sem;
    // if(area->y1 == 0) os_sem_pend(&lv_te_sem, 100);
    lcd_set_draw_area(area->x1, area->x2, area->y1, area->y2);
    lcd_draw((uint8_t*)color_p, area->x1, area->x2, area->y1, area->y2);	// DBI kistart
#endif
    
    /*IMPORTANT!!!
     *Inform the graphics library that you are ready with the flushing*/
    lv_disp_flush_ready(disp_drv);
}

static void disp_rounder(struct _lv_disp_drv_t *disp_drv, lv_area_t *area)
{
    uint8_t row, column;
    lcd_get_align(&row, &column);
    row--;
    column--;
    area->x1 = area->x1 & (~row);
    area->x2 = (area->x2 & (~row)) + row;
    area->y1 = area->y1 & (~column);
    area->y2 = (area->y2 & (~column)) + column;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void lcd_flush_finish_callback(int err)
{
    // os_sem_post(&lv_disp_flush_wait_sem);
}
static void lv_disp_flush_wait_finish(struct _lv_disp_drv_t *disp_drv)
{
    u64 temp_system_us = get_system_us();
    lv_disp_flush_ready(disp_drv);
}
/*Initialize your display and the required peripherals.*/

void my_mouse_read(lv_indev_t * indev, lv_indev_data_t * data){
    extern void tp_lvgl_read(int *x,int *y,int *press);
    int x,y,p;
    tp_lvgl_read(&x,&y,&p);
    data->point.x = x;
    data->point.y = y;
    // ASSERT(0, "lvgl read tp info err");

    if(p){
      data->state = LV_INDEV_STATE_PRESSED; 
    } else {
      data->state = LV_INDEV_STATE_RELEASED;//;
    }

  
}


void hal_init(void)
{
    extern void szjl_set_gpu_cache(int f, int a);
    szjl_set_gpu_cache(120*1024, 1024);

  /* mouse input device */
//   static lv_indev_drv_t indev_drv_1;
//   lv_indev_drv_init(&indev_drv_1);
//   indev_drv_1.type = LV_INDEV_TYPE_POINTER;

  // /* keyboard input device */
  // static lv_indev_drv_t indev_drv_2;
  // lv_indev_drv_init(&indev_drv_2);
  // indev_drv_2.type = LV_INDEV_TYPE_KEYPAD;

  // /* mouse scroll wheel input device */
  // static lv_indev_drv_t indev_drv_3;
  // lv_indev_drv_init(&indev_drv_3);
  // indev_drv_3.type = LV_INDEV_TYPE_ENCODER;

  lv_group_t *g = lv_group_create();
  lv_group_set_default(g);

  lv_disp_t *disp = NULL;

// #if USE_SDL
  /* Use the 'monitor' driver which creates window on PC's monitor to simulate a display*/
  // sdl_init();

#if LV_USE_CUSTOM_GPU
  /*Create a display buffer*/
  static lv_disp_draw_buf_t disp_buf1;
  lv_disp_draw_buf_init(&disp_buf1, NULL, NULL, DIS_HOR_RES * DIS_VER_RES);
#else
  #define DIV 10 // 10分块
  static lv_disp_draw_buf_t disp_buf1;
  static lv_color_t buf1_1[DIS_HOR_RES * DIS_VER_RES/DIV];
  static lv_color_t buf1_2[DIS_HOR_RES * DIS_VER_RES/DIV];
  lv_disp_draw_buf_init(&disp_buf1, buf1_1, buf1_2, DIS_HOR_RES * DIS_VER_RES/DIV);
#endif

  /*Create a display*/
  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv); /*Basic initialization*/
  disp_drv.draw_buf = &disp_buf1;

  disp_drv.flush_cb = disp_flush;
  
  disp_drv.hor_res = DIS_HOR_RES;
  disp_drv.ver_res = DIS_VER_RES;


  disp_drv.antialiasing = 1;

#if LV_USE_CUSTOM_GPU
  disp_drv.direct_mode = 1;
  disp_drv.full_refresh = 1;
#endif

  uint8_t row, column;
  lcd_get_align(&row, &column);
  if (row > 1 || column > 1) {
      LV_LOG_INFO("lcd pixel need disp_rounder");
      disp_drv.rounder_cb = disp_rounder;
  }

  disp = lv_disp_drv_register(&disp_drv);

  // /* Add the input device driver */
  // // mouse_init();
  // indev_drv_1.read_cb = my_mouse_read;

  // // keyboard_init();
  // indev_drv_2.read_cb = sdl_keyboard_read;

  // // mousewheel_init();
  // indev_drv_3.read_cb = sdl_mousewheel_read;

  /* Set diplay theme */
  // lv_theme_t * th = lv_theme_default_init(disp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), LV_THEME_DEFAULT_DARK, LV_FONT_DEFAULT);
  // lv_disp_set_theme(disp, th);

  /* Tick init */


  // /* register input devices */
  //lv_indev_t *mouse_indev = lv_indev_drv_register(&indev_drv_1);
  // lv_indev_t *kb_indev = lv_indev_drv_register(&indev_drv_2);
  // lv_indev_t *enc_indev = lv_indev_drv_register(&indev_drv_3);
  // lv_indev_set_group(kb_indev, g);
  // lv_indev_set_group(enc_indev, g);

  /* Set a cursor for the mouse */
#if (defined LV_USE_MOUSE && LV_USE_MOUSE)
  LV_IMG_DECLARE(mouse_cursor_icon);                   /*Declare the image file.*/
  lv_obj_t * cursor_obj = lv_img_create(lv_scr_act()); /*Create an image object for the cursor*/
  lv_img_set_src(cursor_obj, &mouse_cursor_icon);      /*Set the image source*/
  lv_indev_set_cursor(mouse_indev, cursor_obj);        /*Connect the image  object to the driver*/
#endif
}





















#ifndef WIN32//NEW_LVGL_V8_DEMO

// const int LV_USR_GPU_SYNC = 1;
#define LV_USR_GPU_SYNC 0//1

OS_SEM lv_buffer_sem;
OS_SEM lv_te_sem;
// volatile uint8_t te_busy;
static void *gpu_port_demo_malloc(int size, u32 ram_type, u32 module_type)
{
  #if TCFG_PSRAM_DEV_ENABLE
    void *buf = (void *)malloc_psram(size);
  #else
    void *buf = (void *)malloc(size);
  #endif
    ASSERT(buf);

    // if(size > 1024){
    //   printf("size %d", size);
    // }

    memset(buf, 0, size);
    return buf;
}

void gpu_port_demo_free(void *buf, u32 ram_type, u32 module_type)
{
//   extern uint8_t ui_img_clockwise_sec_png_data[] ;
//   if(buf == ui_img_clockwise_sec_png_data){
//     printf("free hit static ram %x", buf );
//     return;
//   }
   
#if TCFG_PSRAM_DEV_ENABLE
    free_psram(buf);
#else
    free(buf);
#endif
}

static void lcd_flush_finish_cb(int err)
{
    /* 发送信号量，允许下一个推屏，lcd_flush_buffer_start会等这个post */
    os_sem_post(&lv_buffer_sem);
}

void lv_te_int(){
    os_sem_post(&lv_te_sem);
}
static void delay_open_backlight()
{
    lcd_get_hdl()->backlight_ctrl(100);
}
static void gpu_demo_task(void *p) ;
static void lvgl_demo_task(void *p)
{
    // os_time_dly(1000);

    printf("sys %d", clk_get_max_frequency());
    clock_alloc("lvgl", clk_get_max_frequency());

    mem_stats();

    struct lcd_info info = {0};

    /* 判断操作LCD必须的API是否存在 */
    ASSERT(lcd_get_hdl());
    ASSERT(lcd_get_hdl()->init);
    ASSERT(lcd_get_hdl()->get_screen_info);
    ASSERT(lcd_get_hdl()->buffer_malloc);
    ASSERT(lcd_get_hdl()->buffer_free);
    ASSERT(lcd_get_hdl()->draw);
    ASSERT(lcd_get_hdl()->set_draw_area);
    ASSERT(lcd_get_hdl()->backlight_ctrl);

os_sem_create(&lv_te_sem, 1);

    /* LCD屏幕初始化 */
    if (lcd_get_hdl()->init) {
        extern const struct ui_devices_cfg ui_cfg_data;
        lcd_get_hdl()->init((void *)&ui_cfg_data);
    }

    /* 获取LCD屏幕信息，如屏幕宽、高等 */
    if (lcd_get_hdl()->get_screen_info) {
        lcd_get_hdl()->get_screen_info(&info);
    }

    /* 清空屏幕显示，这里是用DBI模块的硬件纯色推屏功能，没有GPU参与，与LCD debug功能一致。 */
    if (lcd_get_hdl()->clear_screen) {
        lcd_get_hdl()->clear_screen(0x0000000, 0, info.width - 1, 0, info.height - 1);
    }

    /* 设置LCD背光亮度等级为 100% */
    if (lcd_get_hdl()->backlight_ctrl) {
        sys_timeout_add(NULL,delay_open_backlight,20);//延时打开背光
        // lcd_get_hdl()->backlight_ctrl(100);
    }

    /* 创建buffer信号量 */
    os_sem_create(&lv_buffer_sem, 1);
    

    /* 设置DBI模块中断回调 */
    lcd_draw_set_callback(lcd_flush_finish_cb);

    /* mem 加速缓存，用于减少读flash次数 */
    // mem_var_init(10 * 1024, false);
    // ui_resfile_info_init(gpu_port_demo_malloc, gpu_port_demo_free);		// UI 资源管理

#if LV_USE_CUSTOM_GPU
    jlgpu_module_init(gpu_port_demo_malloc, gpu_port_demo_free, LCD_WIDTH, LCD_HEIGHT);

    jpeg_decode_module_init(gpu_port_demo_malloc, gpu_port_demo_free, jdec_to_jlgpu_texture_blend);
        int jpeg_module_init();
    jpeg_module_init();
#endif

    extern int lcd_sleep_ctrl(u8 enter);
    lcd_sleep_ctrl(0);

#if LV_USE_CUSTOM_GPU
#if !LV_USR_GPU_SYNC
    int err;
    err = task_create(gpu_demo_task, NULL, "gpu");
    if (err != OS_NO_ERR) {
        printf("gpu task creat fail %x\n", err);
    }
#endif
#endif

// #ifdef CONFIG_LVGL_ENABLE_MAKEFILE
    extern int lvgl_main(int argc, char **argv);
    lvgl_main(0, NULL);
// #endif

    while(1);
}




void gpu_task_kick(void * p, int left, int top, int width, int height);

//新增：预解码AVI首帧到GPU纹理缓存，供壁纸滑动使用
// void wp_gpu_prewarm_avi(void *mv_draw, int w, int h)
// {
//     extern void *get_ani_st(void *p);
//     extern void *get_avi_opj(void *avip);
//     extern void avi_jpeg_init(void *priv);

//     void *avip = get_ani_st(mv_draw);
//     if (!avip) return;

//     void *opj = get_avi_opj(avip);
//     if (!opj) {
//         avi_jpeg_init(avip);
//         opj = get_avi_opj(avip);
//     }
//     if (!opj) return;

//     u32 _w_align = (w + 15) / 16 * 16;
//     u32 _h_align = (h + 15) / 16 * 16;
//     u32 _jpeg_img_len = _w_align * 2 * _h_align;
//     u32 cache_key = (u32)avip;

//     void *cache_addr = gpu_input_stream_cache_check(cache_key);
//     if (cache_addr) return;

//     extern uint32_t wp_t_press;
//     uint32_t t0 = lv_tick_get();
//     cache_addr = gpu_input_stream_cache_add_with_callback(
//         opj, opj, _jpeg_img_len, cache_key, NULL, 0,
//         cache_gpu_input_jpeg_data_cb);
//     if (cache_addr) {
//         psram_flush_cache(cache_addr, _jpeg_img_len);
//         printf("WPDBG prewarm decode %dms, press→prewarm %dms",
//             lv_tick_elaps(t0), lv_tick_elaps(wp_t_press));
//     }
// }

OS_SEM lv_gpu_sem;

static void gpu_demo_task(void *p) {
    int msg[32];
    int ret;
    os_sem_create(&lv_gpu_sem, 1);
    while (1) {
        ret = os_taskq_pend(NULL, msg, ARRAY_SIZE(msg));

        // printf("msg[0] %x %d %d %d %d\n", msg[1], msg[2], msg[3], msg[4], msg[5]);
        gpu_task_kick(msg[1], msg[2], msg[3], msg[4], msg[5]);

    }
}


int jpeg_data_sum = 0;

#define jlgpu_free free_psram
static inline void *jlgpu_get_task_addr(pJLGPUTaskUnit_t taskp)
{
    return (taskp) ? ((void *)&taskp->task_addr) : (NULL);
}
static inline int jlgpu_get_task_info_len()
{
    return (u32)(&((pJLGPUTaskUnit_t)0)->task_addr) >> 2;// / sizeof(u32);
}
static inline pJLGPUTaskUnit_t jlgpu_get_task_unit(u32 *task_addr)
{
    return (task_addr) ? ((pJLGPUTaskUnit_t)(task_addr - jlgpu_get_task_info_len())) : (NULL);
}
static inline pJLGPUTaskUnit_t jlgpu_get_next_task(pJLGPUTaskUnit_t curr_task)
{
    pJLGPUTaskUnit_t next_task = NULL;
    void *gpu_task = jlgpu_get_task_addr(curr_task);
    if (gpu_task_have_next(gpu_task)) {
        gpu_task = gpu_task_get_next(gpu_task);
        next_task = jlgpu_get_task_unit(gpu_task);
    }

    return next_task;
}
void __jlgpu_task_list_copy_destroy_by_group(pJLGPUTaskHead_t head, int group)
{
    pJLGPUTaskUnit_t taskp;
    pJLGPUTaskUnit_t next;
    pJLGPUTaskUnit_t tmp;
    int task_mode;

    taskp = jlgpu_get_task_unit((u32 *)head->gpu_task_base_adr);
    while (taskp) {
        next = jlgpu_get_next_task(taskp);
        task_mode = jlgpu_driver_mode(&taskp->task_addr);
        printf("task_mode %d taskp %x %x", task_mode, taskp, taskp->task_addr);
        if (next && (next->info.group == group)) {
            tmp = jlgpu_get_next_task(next);
            if (next->info.matrix) {
                jlgpu_free(next->info.matrix);
            }
            if (next->info.clut_tab) {
                jlgpu_free(next->info.clut_tab);
            }
            printf("%s %d %d", __func__,__LINE__, task_mode);
            if ((task_mode == GPU_TEXTURE) || (task_mode == GPU_TEXTURE_AFFINE) || (task_mode == GPU_TEXTURE_PERSPECTIVE)) {
                u32 mmu_en, mmu_tb_base, tex_base_adr, rle_limit_adr,tex_stride;
                jlgpu_driver_get_texture_addr(&taskp->task_addr, &mmu_en, &mmu_tb_base, &tex_base_adr, &rle_limit_adr, &tex_stride);
                printf("%d %d %d %d", !mmu_en , !mmu_tb_base , buf_is_heap_addr((void *)tex_base_adr));
                if (!mmu_en && !mmu_tb_base && buf_is_heap_addr((void *)tex_base_adr)) {
                    printf("tex free");
                    jlgpu_free((u8 *)tex_base_adr);
                }
            }
            jlgpu_free(next);
            if (tmp) {
                jlgpu_driver_set_next_inst_addr(&taskp->task_addr, (u32)&tmp->task_addr);
            } else {
                jlgpu_driver_set_next_inst_addr(&taskp->task_addr, 0);
                break;
            }
            next = taskp;
        }
        taskp = next;
    }
}

static uint8_t rotate_buf[CONFIG_LCD_BUF_STATIC_RAM_LEN/2] = {0};
static void rotate90_rgb565_0(uint8_t *src, uint8_t *dst, int W, int H, int flip_x, int flip_y) {
    int dst_w = H;
    int dst_h = W;

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            uint8_t *src_p = src + (y * W + x) * 2;
            int tx = H - 1 - y;
            int ty = x;
            if (flip_x) {
                tx = dst_w - 1 - tx;
            }
            if (flip_y) {
                ty = dst_h - 1 - ty;
            }
            uint8_t *dst_p = dst + (ty * dst_w + tx) * 2;
            dst_p[0] = src_p[0];
            dst_p[1] = src_p[1];
        }
    }
}

static inline void rotate90_rgb565(const uint8_t *src, uint8_t *dst, 
                                        int W, int H, bool flip_x, bool flip_y)
{
    const int dst_w = H;
    const int dst_h = W;
    const int dst_stride = dst_w * 2;

    for (int y = 0; y < H; y++) {
        const uint16_t *src_ptr = (const uint16_t*)(src + y * W * 2);
        
        int tx = H - 1 - y;
        if (flip_x) tx = dst_w - 1 - tx;

        for (int x = 0; x < W; x++, src_ptr++) {
            int ty = x;
            if (flip_y) ty = dst_h - 1 - ty;
            
            *(uint16_t*)(dst + ty * dst_stride + tx * 2) = *src_ptr;
        }
    }
}

#if 0
static u32 time_gpu_cal = 0;
static u32 line_cal = 0;
#define time_start() {\
    time_gpu_cal = jiffies_usec();\
    line_cal = __LINE__;\
}

#define time_print() {\
    printf("time_gpu_cal %d, line %d-%d\n", jiffies_usec() - time_gpu_cal, line_cal, __LINE__);\
    line_cal = __LINE__;\
}
#else
#define time_start()
#define time_print()
#endif

//新增：AVI_CRC_DEBUG_V3 帧级重放式双解码断言体系（开关定义见app_config.h，默认0零开销）
#if AVI_CRC_DEBUG_V3

//新增：单次decode_start调用参数录制表容量（每屏约20条带x2块≈40次调用，64留余量）
#define AVI_CRC3_REC_MAX        64

//新增：decode_start调用参数录制项（逐字节可重放的5参数快照）
struct avi_crc_v3_rec {
    struct rect draw_src;   // jpeg_draw_src（缩放后源区域）
    struct rect dec_r;      // jpeg_dec_r（解码区域）
    struct rect cover_r;    // cover_r（输出重叠区域）
    struct rect block_r;    // block_r（缩放后显示区域）
    u8 *disp_buf;           // 解码输出buf
};

//新增：录制表与重放各块返回值（诊断用）
static struct avi_crc_v3_rec avi_crc_v3_rec_tab[AVI_CRC3_REC_MAX];
static int avi_crc_v3_ret_tab[AVI_CRC3_REC_MAX];

//新增：本屏录制计数/累加器/模式标志
//注意：跨文件共享的6个符号（active/replay_mode/4个累加器）不可加static——
//      gpu_draw.c(D2累加)与jpeg_manager.c(D1累加)需经extern引用，必须保持外部链接
static u32 avi_crc_v3_rec_cnt;              // 本屏已录制decode_start调用次数
u32 avi_crc_v3_d1_first;                    // D1首次解码码流u32累加值（jpeg_manager.c累加）
u32 avi_crc_v3_d1_second;                   // D1重放解码码流u32累加值（jpeg_manager.c累加）
u32 avi_crc_v3_d2_first;                    // D2首次解码YUV u32累加值（gpu_draw.c累加）
u32 avi_crc_v3_d2_second;                   // D2重放解码YUV u32累加值（gpu_draw.c累加）
u8 avi_crc_v3_active;                       // 本屏录制/比对使能（kick入口置1，仅门控AVI推屏通路，防壁纸等静态JPEG调用污染累加器）
u8 avi_crc_v3_replay_mode;                  // 重放期标志（blend只累加不跑GPU；infunc累加走second通道）
static u8 avi_crc_v3_mixed;                 // 同屏混入多个opj标志（置1后跳过本屏重放，仅警告一次）
static u8 avi_crc_v3_overflow;              // 录制表溢出标志（置1后跳过本屏重放，仅警告一次）
static u32 avi_crc_v3_scr_no;               // 屏计数（仅用于断言/打印定位）
static jdec_opj *avi_crc_v3_opj;            // 本屏录制的解码句柄

//新增：跨文件导出声明（gpu_draw.c/jpeg_manager.c插桩块内的extern声明与本定义对应，此处集中留档）
extern u8 avi_crc_v3_active;
extern u8 avi_crc_v3_replay_mode;
extern u32 avi_crc_v3_d1_first;
extern u32 avi_crc_v3_d1_second;
extern u32 avi_crc_v3_d2_first;
extern u32 avi_crc_v3_d2_second;

//新增：V3帧级重放双解码——帧尾调用：hdl_reset一次后按录制表逐块重放，比对D1/D2两次累加值
static void avi_crc_v3_frame_replay(void)
{
    int i;
    int ret;
    u32 calls;

    // 前置检查：本屏无有效录制（无解码/句柄缺失）则直接结束本屏断言窗口
    if ((!avi_crc_v3_active) || (avi_crc_v3_rec_cnt == 0) || (avi_crc_v3_opj == NULL)) {
        avi_crc_v3_active = 0;
        return;
    }
    // 方案适用边界防护：同屏多opj/录制表溢出时不重放（非防误报机制，仅避免无比对意义的重放）
    if (avi_crc_v3_mixed || avi_crc_v3_overflow) {
        printf("[AVI_CRC3][WARN] scr:%d %s skip replay\n", (int)avi_crc_v3_scr_no,
               avi_crc_v3_mixed ? "mixed-opj" : "rec-tab-overflow");
        avi_crc_v3_active = 0;
        return;
    }

    calls = avi_crc_v3_rec_cnt;

    // 1. 复位解码会话进度游标（仅清会话游标，重放从帧首逐块推进，与首次解码路径逐块对称）
    jljpeg_decode_hdl_reset(avi_crc_v3_opj);

    // 2. 进入重放模式：blend回调只累加YUV不执行GPU转换，infunc累加走second通道
    avi_crc_v3_replay_mode = 1;

    // 3. 按录制表逐块重放（参数序列与首次解码逐字节一致）
    for (i = 0; i < (int)avi_crc_v3_rec_cnt; i++) {
        ret = jljpeg_decode_start(avi_crc_v3_opj,
                                  &avi_crc_v3_rec_tab[i].draw_src,
                                  &avi_crc_v3_rec_tab[i].dec_r,
                                  &avi_crc_v3_rec_tab[i].cover_r,
                                  &avi_crc_v3_rec_tab[i].block_r,
                                  avi_crc_v3_rec_tab[i].disp_buf);
        avi_crc_v3_ret_tab[i] = ret;
    }

    // 4. 退出重放模式（重放后opj游标被ISR推到与正常帧尾相同位置，对下一屏ani_avi_deal零副作用）
    avi_crc_v3_replay_mode = 0;

    // 5. D1比对：输入码流两次累加值不等 → 码流/flash读取链路问题，立即断言
    if (avi_crc_v3_d1_first != avi_crc_v3_d1_second) {
        printf("[AVI_CRC3][D1] ASSERT! scr:%d D1f:%x D1s:%x calls:%d\n",
               (int)avi_crc_v3_scr_no, avi_crc_v3_d1_first, avi_crc_v3_d1_second, (int)calls);
#if AVI_CRC3_VERBOSE
        for (i = 0; i < (int)avi_crc_v3_rec_cnt; i++) {
            printf("[AVI_CRC3][D1] blk[%d] ret:%d\n", i, avi_crc_v3_ret_tab[i]);
        }
#endif
        ASSERT(0); // 用户铁律：两层任一不等立即停机，宁可误停机不可漏真凶
    }

    // 6. D2比对：YUV输出两次累加值不等 → 解码器不确定性实锤（头号嫌疑命中），立即断言
    if (avi_crc_v3_d2_first != avi_crc_v3_d2_second) {
        printf("[AVI_CRC3][D2] ASSERT! scr:%d D2f:%x D2s:%x calls:%d\n",
               (int)avi_crc_v3_scr_no, avi_crc_v3_d2_first, avi_crc_v3_d2_second, (int)calls);
#if AVI_CRC3_VERBOSE
        for (i = 0; i < (int)avi_crc_v3_rec_cnt; i++) {
            printf("[AVI_CRC3][D2] blk[%d] ret:%d\n", i, avi_crc_v3_ret_tab[i]);
        }
#endif
        ASSERT(0); // 用户铁律：两层任一不等立即停机，宁可误停机不可漏真凶
    }

#if AVI_CRC3_VERBOSE
    // 详细模式：每屏打印一行D1/D2累加值快照
    printf("[AVI_CRC3] scr:%d D1:%x/%x D2:%x/%x calls:%d\n", (int)avi_crc_v3_scr_no,
           avi_crc_v3_d1_first, avi_crc_v3_d1_second,
           avi_crc_v3_d2_first, avi_crc_v3_d2_second, (int)calls);
#endif

    // 7. 关闭本屏断言窗口（防止同帧后续静态JPEG等kick外解码污染比对）
    avi_crc_v3_active = 0;
}

#endif /* AVI_CRC_DEBUG_V3 */

void gpu_task_kick(void * p, int left, int top, int width, int height) {
    u8 *buf;
    u32 len;
    extern struct lcd_interface *lcd_get_hdl();
    struct lcd_info info;
    lcd_get_hdl()->buffer_malloc(&buf, &len);
    lcd_get_hdl()->get_screen_info(&info);
    int lines = len / info.buf_num / info.stride;
    u8 *buf2 = buf+len/info.buf_num;
    int idle = 0;
    int lcd_draw_width = width;
    int lcd_draw_height = height;
    int block_number = (lcd_draw_height + lines - 1) / lines;
    int draw_lines = 0;
    struct rect draw_rect = {0};
    uint8_t* lcd_draw_buf = NULL;
    static u8 *idle_buf = NULL;

#if LV_USE_CUSTOM_GPU
    ani_avi_deal(p);
#if AVI_CRC_DEBUG_V3
    //新增：V3开启本屏断言窗口——ani_avi_deal内部将同步执行本帧全部decode_start（录制期间累加走first通道）
    //     注意：累加器first/second必须双双清零，保证每帧D1/D2比对从零基准开始
    avi_crc_v3_active = 1;
    avi_crc_v3_rec_cnt = 0;
    avi_crc_v3_d1_first = 0;
    avi_crc_v3_d1_second = 0;
    avi_crc_v3_d2_first = 0;
    avi_crc_v3_d2_second = 0;
    avi_crc_v3_mixed = 0;
    avi_crc_v3_overflow = 0;
    avi_crc_v3_opj = NULL;
    avi_crc_v3_scr_no++;
#endif
    if (jljpeg_get_decode_hd()) {
        jljpeg_decode_reset_curr();
    }
#endif

#if (defined LCD_ROTATE_90_ENABLE && LCD_ROTATE_90_ENABLE)
    block_number = (width + lines - 1) / lines;
    lcd_draw_width = height;
    lcd_draw_height = width;
#endif

    for (int i = 0; i < block_number; i++) {
        if ((i + 1) * lines < lcd_draw_height) {
            draw_lines = lines;
        } else {
            draw_lines = lcd_draw_height - (i * lines);
        }
     time_start();   
#if (defined LCD_ROTATE_90_ENABLE && LCD_ROTATE_90_ENABLE)
#if (defined LCD_MIRROR_Y_ENABLE && LCD_MIRROR_Y_ENABLE)
        draw_rect.left   = left + width - (i + 1) * lines + (lines - draw_lines);
        draw_rect.top    = top;
        draw_rect.width  = draw_lines;
        draw_rect.height = height;
#else
        draw_rect.left   = left + i * lines;
        draw_rect.top    = top;
        draw_rect.width  = draw_lines;
        draw_rect.height = height;
#endif
#else
        draw_rect.left   = left + 0;
        draw_rect.top    = top + i * lines;
        draw_rect.width  = width;
        draw_rect.height = draw_lines;
#endif
        time_print();
        int x_start = draw_rect.left;
        int x_end = x_start + draw_rect.width - 1;
        int y_start = draw_rect.top;
        int y_end = y_start + draw_rect.height - 1;
        
        if(idle_buf==buf){
            idle_buf = buf2;
        } else {
            idle_buf = buf;
        }
        lcd_draw_buf = idle_buf;
#if (defined LCD_ROTATE_90_ENABLE && LCD_ROTATE_90_ENABLE)
        // if (!rotate_buf) {
        //     rotate_buf = malloc(len / info.buf_num);
        // }
        lcd_draw_buf = rotate_buf;
#endif
        memset(lcd_draw_buf, 0x00, draw_rect.width * draw_rect.height * 2);
        jlgpu_set_task_list_out_buf(p, lcd_draw_buf, &draw_rect, 0, 0);
        jlgpu_task_list_run(p);
        time_print();
#if !LV_USR_GPU_SYNC
        if(i == block_number - 1){
#if AVI_CRC_DEBUG_V3
            //新增：V3帧级重放双解码（必须插在post lv_gpu_sem之前执行，防UI并发改写opj定位参数——TRAP7）
            avi_crc_v3_frame_replay();
#endif
            os_sem_post(&lv_gpu_sem);
        }
#endif
        time_print();
        int time = jiffies_usec();
        os_sem_pend(&lv_buffer_sem, 100);
        idle += jiffies_usec() - time;
        time_print();
#if (defined LCD_ROTATE_90_ENABLE && LCD_ROTATE_90_ENABLE)
        // time = jiffies_usec();
        rotate90_rgb565(lcd_draw_buf, idle_buf, draw_rect.width, draw_rect.height, LCD_MIRROR_X_ENABLE, LCD_MIRROR_Y_ENABLE);
        // printf("rotate time:%d\n", jiffies_usec() - time);
        int temp;
        temp = x_start;
        x_start = y_start;
        y_start = temp;
        temp = x_end;
        x_end = y_end;
        y_end = temp;
        
#if (defined LCD_MIRROR_Y_ENABLE && LCD_MIRROR_Y_ENABLE)
        temp = y_start;
        y_start = info.height - y_end - 1;
        y_end = info.height - temp - 1;
#endif
        // printf("x_start:%d, x_end:%d, y_start:%d, y_end:%d\n", x_start, x_end, y_start, y_end);
#endif
        time_print();
        if (!i) {
#if TCFG_LCD_TE_QUICK_SYNC
            te_busy = 0;
            extern OS_SEM lv_te_sem;
            os_sem_set(&lv_te_sem, 0);
            os_sem_pend(&lv_te_sem, 100);time_print();
#endif
#if (defined LCD_ROTATE_90_ENABLE && LCD_ROTATE_90_ENABLE)
            lcd_set_draw_area(top, top + height - 1, left, left + width - 1);
#else
            lcd_set_draw_area(left, left + width - 1, top, top + height - 1);
#endif
            lcd_draw_kistart(idle_buf, x_start, x_end, y_start, y_end);
        } else {
            lcd_draw_continue(idle_buf, x_start, x_end, y_start, y_end);
        }
    }
    time_start();
    wdt_clear();
    lcd_get_hdl()->buffer_free(buf);
    // if (rotate_buf) {
    //     free(rotate_buf);
    //     rotate_buf = NULL;
    // }
    time_print();
    pJLGPUTaskUnit_t pp = jlgpu_task_find_first_task(p);
    while(pp) {
        if(pp->info.matrix_from_task){
          gpu_port_demo_free(pp->info.matrix,UI_RAM_SRAM, UI_MODULE_GPU);
          pp->info.matrix = NULL;
        }
        pp = jlgpu_find_next_task(pp);
    }
    time_print();
    jlgpu_delete_task_list_head(p);time_print();
}

void lv_send_task_to_gpu(void * p, int left, int top, int width, int height){

#if LV_USR_GPU_SYNC
    gpu_task_kick( p,  left,  top,  width,  height);
#else
    os_sem_pend(&lv_gpu_sem, 0);

    os_taskq_post("gpu", 5, p, left, top, width, height);
#endif
}

void wait_gpu_done1() {
  
  os_sem_pend(&lv_gpu_sem, 0);
  
  os_sem_post(&lv_gpu_sem);
}

void wait_gpu_done2() {
  os_sem_post(&lv_gpu_sem);
}


void lvgl_main_enter(){
    printf(">>>>>>>>> %s()", __func__);
    int err;
    err = task_create(lvgl_demo_task, NULL, "ui");
    if (err != OS_NO_ERR) {
        printf("ui task creat fail %x\n", err);
    }
    // 11
}

#endif







// // #include "lvgl/lvgl.h"
// // #include <stdio.h>
// #include <math.h>  
// #include <string.h>

// #define COLOR_HEX_BLACK             lv_color_hex(0x000000)   /* 黑色 */
// #define COLOR_HEX_WHITE             lv_color_hex(0xFFFFFF)   /* 白色 */
// #define COLOR_HEX_ORANGE            lv_color_hex(0xFF4D00)   /* 橙色 */
// #define COLOR_HEX_GARY              lv_color_hex(0x666666)   /* 灰色 */

// /* 单独开启其中一个 */
// #define TEST_SLIDER     0       //滑动条
// #define TEST_ARC        0       //arc
// #define TEST_GRADIENT   1       //渐变

// /* 自定义arc控件 */
// lv_obj_t *lv_create_arc_loading(lv_obj_t *parent, lv_align_t align, lv_coord_t wx_ofs, lv_coord_t y_ofs)
// {
//     lv_obj_t *obj = lv_obj_create(parent);
//     lv_obj_set_size(obj, 54, 54);
//     lv_obj_align(obj, align, wx_ofs, y_ofs);
//     lv_obj_set_style_bg_color(obj, COLOR_HEX_BLACK, LV_PART_MAIN);
//     lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN);
//     lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN);
//     lv_obj_set_style_pad_all(obj, 0, LV_PART_MAIN);
//     lv_obj_set_style_shadow_width(obj, 0, LV_PART_MAIN);
//     lv_obj_set_style_radius(obj, 0, LV_PART_MAIN);
//     lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);

//     /* arc */
//     lv_obj_t *arc = lv_arc_create(obj);
//     lv_arc_set_mode(arc, LV_ARC_MODE_NORMAL);
//     lv_obj_set_size(arc, 44, 44);
//     lv_arc_set_rotation(arc, 0);
//     lv_arc_set_bg_angles(arc, 0, 360);
//     lv_obj_remove_style(arc, NULL, LV_PART_KNOB);      /*Be sure the knob is not displayed*/
//     lv_obj_remove_style(arc, NULL, LV_PART_INDICATOR); /*Be sure the indicator is not displayed*/
//     lv_obj_clear_flag(arc, LV_OBJ_FLAG_CLICKABLE);     /*To not allow adjusting by click*/
//     lv_obj_set_style_arc_width(arc, 4, LV_PART_MAIN | LV_STATE_DEFAULT);
//     lv_obj_set_style_arc_opa(arc, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
//     lv_obj_set_style_arc_color(arc, COLOR_HEX_WHITE, LV_PART_MAIN | LV_STATE_DEFAULT);
//     lv_obj_center(arc);

//     lv_obj_t *arc_dot = lv_arc_create(obj);
//     lv_arc_set_mode(arc_dot, LV_ARC_MODE_NORMAL);
//     lv_obj_set_size(arc_dot, 20, 20);
//     // lv_obj_remove_style(arc_dot, NULL, LV_PART_MAIN);
//     lv_obj_remove_style(arc_dot, NULL, LV_PART_INDICATOR); /*Be sure the indicator is not displayed*/
//     lv_obj_clear_flag(arc_dot, LV_OBJ_FLAG_CLICKABLE);
//     lv_obj_set_style_arc_width(arc_dot, 4, LV_PART_MAIN | LV_STATE_DEFAULT);
//     lv_obj_set_style_arc_color(arc_dot, COLOR_HEX_BLACK, LV_PART_MAIN | LV_STATE_DEFAULT);
//     lv_obj_set_style_arc_opa(arc_dot, 0, LV_PART_MAIN | LV_STATE_DEFAULT); /*Be sure the bg is not displayed*/
//     lv_obj_set_style_pad_all(arc_dot, 4, LV_PART_KNOB | LV_STATE_DEFAULT);

//     lv_arc_set_rotation(arc_dot, 0);
//     lv_arc_set_bg_angles(arc_dot, 0, 360);
//     lv_obj_set_style_bg_opa(arc_dot, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
//     lv_obj_set_style_bg_color(arc_dot, COLOR_HEX_GARY, LV_PART_KNOB | LV_STATE_DEFAULT);
//     // lv_obj_align(arc_dot, LV_ALIGN_TOP_MID, 0, 56);
//     lv_obj_center(arc_dot);

//     lv_anim_t a;
//     lv_anim_init(&a);
//     lv_anim_set_var(&a, arc_dot);
//     lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_arc_set_rotation);
//     lv_anim_set_values(&a, 0, 360);
//     lv_anim_set_time(&a, 1000); // 1秒转一圈
//     lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
//     lv_anim_start(&a);

//     return obj;
// }

// /*******************************************************************************************

// ********************************************************************************************/
// lv_obj_t *slider;
// lv_obj_t *slider_label;
// int slider_Val = 50;

// static void slider_cb(lv_event_t *e)
// {
//     static uint8_t press_flag = 0;
//     lv_event_code_t code = lv_event_get_code(e);
//     if (code == LV_EVENT_PRESSING)
//     {
//         static int16_t last_x = 0;
//         int16_t distance = 0;
//         int32_t current_bar_val;
//         lv_coord_t width = 0;
//         lv_point_t point;

//         lv_obj_t *obj = lv_event_get_target(e);    
//         lv_indev_t *indev = lv_event_get_indev(e); 
//         lv_indev_get_point(indev, &point);       

//         if (point.x > 240 || point.x < 0)
//         {
//             press_flag = 0;
//             return;
//         };                   
//         if (press_flag == 0) 
//         {
//             last_x = point.x;
//             press_flag = 1; // 标记按下
//         }
//         else
//         {
//             width = lv_obj_get_width(obj);         
//             distance = point.x - last_x;          
//             distance = ((distance * 120) / width); // 滑动快慢处理
//             if (distance == 0)
//             {
//                 return;
//             } /*没有移动 直接退出*/

//             current_bar_val = lv_bar_get_value(slider);
//             last_x = point.x; // 记录当前响应的坐标值

//             slider_Val = current_bar_val + distance; 

//             if (slider_Val >= 100)
//             {
//                 slider_Val = 100;
//             }
//             else if (slider_Val <= 1)
//             {
//                 slider_Val = 1;
//             }

//             if (current_bar_val == slider_Val)
//             {
//                 return;
//             }

//             lv_bar_set_value(slider, slider_Val, LV_ANIM_OFF);     
//             lv_label_set_text_fmt(slider_label, "%d%%", slider_Val);
//         }
//         // 打印当前触摸的坐标
//         // LV_LOG_USER("Touch coordinates: x=%d, y=%d  val=%d width=%d   %d\r\n", point.x, point.y, slider_Val, width, distance);
//     }
//     else if (code == LV_EVENT_RELEASED)
//     {
//         LV_LOG_USER("LV_EVENT_RELEASED:\r\n");
//         press_flag = 0;
//     }
// }


// /*******************************************************************************************

// ********************************************************************************************/

// #define GRADIENT_WIDTH 70
// #define GRADIENT_HEIGHT 100

// //水平渐变遮罩 buffer（每行重复 opa 值）
// static lv_opa_t fade_map_left[GRADIENT_WIDTH * GRADIENT_HEIGHT];
// static lv_opa_t fade_map_right[GRADIENT_WIDTH * GRADIENT_HEIGHT];


// /* 初始化左右两侧水平渐变遮罩的透明度数组, 使用 gamma 曲线进行非线性插值 */
// static void init_fade_map_horizontal(void)
// {
//     float gamma = 2.2f; //gamma值决定渐变的非线性程度,越大越柔和,视觉更自然

//     for(int y = 0; y < GRADIENT_HEIGHT; y++)    //遍历纵向
//     {
//         for(int x = 0; x < GRADIENT_WIDTH; x++) //横向
//         {
//             /* 计算当前像素在水平渐变中的相对位置(0.0 ~ 1.0) */
//             float ratio = x / (float)(GRADIENT_WIDTH - 1);  

//             /* 使用 pow() 实现非线性变化,使过度更自然 */
//             lv_opa_t left_opa = (lv_opa_t)(255 * pow(1.0f - ratio, gamma)); // 左侧遮罩: 从左(不透明)到右(透明) 
//             lv_opa_t right_opa = (lv_opa_t)(255 * pow(ratio, gamma));       // 右侧

//             /* 将透明质写入对应位置, 注意是二维图像线性映射到1D数组 */
//             fade_map_left[y * GRADIENT_WIDTH + x] = left_opa;
//             fade_map_right[y * GRADIENT_WIDTH + x] = right_opa;
//         }
//     }
// }

// /* 绘图事件回调: 负责添加和移除绘图遮罩 */
// static void draw_fade_event_cb(lv_event_t *e)
// {
//     static lv_draw_mask_map_param_t mask_map;   // 遮罩参数结构体
//     static int16_t mask_id;                     // 遮罩id,

//     lv_obj_t *obj = lv_event_get_target(e); 
//     lv_event_code_t code = lv_event_get_code(e);
//     lv_opa_t *mask_buf = (lv_opa_t *)lv_event_get_user_data(e); 

//     if(code == LV_EVENT_DRAW_MAIN_BEGIN)//绘制开始绑定遮罩区域和数据
//     {
//         lv_area_t area;
//         lv_obj_get_coords(obj, &area);  //获取当前对象的绝对坐标区域
//         lv_draw_mask_map_init(&mask_map, &area, mask_buf);
//         mask_id = lv_draw_mask_add(&mask_map, NULL);
//     }
//     else if(code == LV_EVENT_DRAW_MAIN_END)//绘制结束时移除遮罩,清理资源
//     {
//         lv_draw_mask_remove_id(mask_id);
//         lv_draw_mask_free_param(&mask_map);
//     }

// }

// void lvgl_test()
// {

//     #if TEST_GRADIENT
//     init_fade_map_horizontal();
//     #endif

//     lv_obj_t *Page = lv_obj_create(NULL);
//     lv_obj_set_pos(Page, 0, 0);
//     lv_obj_set_size(Page, LV_PCT(100), LV_PCT(100));
//     lv_obj_set_style_bg_color(Page, lv_color_hex(0x000000), 0);
//     lv_obj_clear_flag(Page, LV_OBJ_FLAG_SCROLLABLE);




//     /****************************************************************************************************
//                                             Create Slider
//      ****************************************************************************************************/
//     #if TEST_SLIDER 
//     slider = lv_bar_create(Page);     /*创建进度条控件*/
//     lv_obj_set_pos(slider, 8, 139);   /*设置坐标*/
//     lv_obj_set_size(slider, 224, 93); /*设置控件的大小*/
//     lv_bar_set_range(slider, 0, 100);
//     lv_bar_set_mode(slider, LV_SLIDER_MODE_NORMAL);    /*正常模式*/
//     lv_bar_set_value(slider, slider_Val, LV_ANIM_OFF); // 设置结束值

//     lv_obj_set_style_radius(slider, 8, LV_PART_MAIN);                     /*设置对象圆角为0*/
//     lv_obj_set_style_radius(slider, 8, LV_PART_INDICATOR);                /*设置对象圆角为0*/
//     lv_obj_set_style_pad_all(slider, 4, LV_PART_MAIN | LV_STATE_DEFAULT); /*4个页边距设置 */

//     lv_obj_set_style_bg_opa(slider, 255, LV_PART_MAIN | LV_STATE_DEFAULT);                   // 主要部分 不透明
//     lv_obj_set_style_bg_color(slider, lv_color_hex(0x1A1A1A), LV_PART_MAIN);                 // 进度条背景颜色
//     lv_obj_set_style_bg_color(slider, lv_color_hex(0xFFFFFF), LV_PART_INDICATOR);            // 指示器背景颜色
//     lv_obj_set_style_bg_grad_dir(slider, LV_GRAD_DIR_NONE, LV_PART_MAIN | LV_STATE_DEFAULT); // 无渐变
//     lv_obj_set_style_shadow_width(slider, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

//     slider_label = lv_label_create(Page);
//     lv_obj_set_style_text_color(slider_label, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT); // 字体颜色
//     lv_obj_set_style_text_font(slider_label, &lv_font_montserrat_32, LV_PART_MAIN | LV_STATE_DEFAULT);              // 字体
//     lv_label_set_text_fmt(slider_label, "%d%%", slider_Val);
//     lv_obj_align(slider_label, LV_ALIGN_TOP_MID, 0, 58);

//     lv_obj_add_event_cb(slider, slider_cb, LV_EVENT_ALL, NULL);

//     #endif

//     /****************************************************************************************************
//                                             Create arc
//      ****************************************************************************************************/

//     #if TEST_ARC
//     lv_obj_t *arc = lv_create_arc_loading(Page, LV_ALIGN_TOP_MID, 0, 46);
//     #endif


//     /****************************************************************************************************
//                                             Create gradient
//      ****************************************************************************************************/

//     #if TEST_GRADIENT

//     lv_obj_t *obj_AlphaFade = lv_obj_create(Page);
//     lv_obj_set_size(obj_AlphaFade, 240, GRADIENT_HEIGHT);
//     lv_obj_center(obj_AlphaFade);

//     // 左侧遮罩
//     lv_obj_t *fade_left = lv_obj_create(Page);
//     lv_obj_set_size(fade_left, GRADIENT_WIDTH, GRADIENT_HEIGHT);
//     lv_obj_align(fade_left, LV_ALIGN_LEFT_MID, 0, 0);
//     lv_obj_clear_flag(fade_left, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
//     lv_obj_set_style_bg_opa(fade_left, LV_OPA_COVER, 0);
//     lv_obj_set_style_bg_color(fade_left, lv_color_hex(0xFF69B4), 0);
//     lv_obj_set_style_border_width(fade_left, 0, 0);
//     lv_obj_add_event_cb(fade_left, draw_fade_event_cb, LV_EVENT_ALL, fade_map_left);

//     // 右侧遮罩
//     lv_obj_t *fade_right = lv_obj_create(Page);
//     lv_obj_set_size(fade_right, GRADIENT_WIDTH, GRADIENT_HEIGHT);
//     lv_obj_align(fade_right, LV_ALIGN_RIGHT_MID, 0, 0);
//     lv_obj_clear_flag(fade_right, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
//     lv_obj_set_style_bg_opa(fade_right, LV_OPA_COVER, 0);
//     lv_obj_set_style_bg_color(fade_right, lv_color_hex(0xFF69B4), 0);
//     lv_obj_set_style_border_width(fade_right, 0, 0);
//     lv_obj_add_event_cb(fade_right, draw_fade_event_cb, LV_EVENT_ALL, fade_map_right);
//     #endif


//     lv_scr_load(Page);
// }



void __gpu_demo_create_fill_mask(pJLGPUTaskHead_t head, 
            struct _lv_draw_ctx_t * draw_ctx,
            const lv_draw_img_dsc_t * draw_dsc, 
            const lv_area_t * coords,
            const void * src);
static void draw_cleanup(_lv_img_cache_entry_t * cache)
{
    /*Automatically close images with no caching*/
#if LV_IMG_CACHE_DEF_SIZE == 0
    lv_img_decoder_close(&cache->dec_dsc);
#else
    LV_UNUSED(cache);
#endif
}

lv_res_t lv_draw_custom_gpu_img(struct _lv_draw_ctx_t * draw_ctx, const lv_draw_img_dsc_t * dsc,
                                const lv_area_t * coords, const void * src)
{
    if(!draw_ctx->buf){
        if(dsc->opa <= LV_OPA_MIN) return LV_RES_OK;

        lv_draw_custom_gpu_ctx_t * dcgc = (lv_draw_custom_gpu_ctx_t *)draw_ctx;
        lv_img_src_t src_type = lv_img_src_get_type(src);
        if(src_type == LV_IMG_SRC_VARIABLE) {
            __gpu_demo_create_fill_mask(dcgc->pTaskHead, draw_ctx, dsc, coords, src);
        } else {

        }
        
        return LV_RES_OK;    
    }  

    return LV_RES_INV;
}

void dump_image_info(struct image_file* img_file) {
    if (!img_file) {
        return;
    }
    printf("----------Image File Details:----------\n");
    printf("  Format: %u\n", img_file->format);
    printf("  CLUT Format: %u\n", img_file->clut_format);
    printf("  Compress: %u\n", img_file->compress);
    printf("  Has CLUT: %u\n", img_file->has_clut);
    printf("  String Picture Mode: %u\n", img_file->strpic_mode);
    printf("  Data CRC: 0x%04X\n", img_file->data_crc);
    printf("  Width: %u\n", img_file->width);
    printf("  Height: %u\n", img_file->height);
    printf("  Offset: 0x%08X\n", img_file->offset);
    printf("  Length: %u bytes\n", img_file->len);
    printf("  Unzip Offset: 0x%08X\n", img_file->unzipOffset);
    printf("  Unzip Length: %u bytes\n", img_file->unzipLen); 
    printf("-----------------------------------------\n");
}

void dump_flash_info(struct flash_file_info* info) {
    printf("----------Flash File Details:----------\n");
    printf("  tab: %x, tab[0]: %x", info->tab, info->tab[0]);
    printf("  tab_size: %x", info->tab_size);
    printf("  offset: %x", info->offset);
    printf("  last_tab_data_len: %x", info->last_tab_data_len);
    printf("-----------------------------------------\n");
}

static int get_lv_px_size_by_gpu_format(int gpu_format) {
    if (gpu_format >= GPU_FORMAT_L8 && gpu_format <= GPU_FORMAT_L1) {
        return lv_img_cf_get_px_size(LV_IMG_CF_INDEXED_1BIT - gpu_format + GPU_FORMAT_L1);
    }
    if (gpu_format >= GPU_FORMAT_A8 && gpu_format <= GPU_FORMAT_A1) {
        return lv_img_cf_get_px_size(LV_IMG_CF_ALPHA_1BIT - gpu_format + GPU_FORMAT_A1);
    }
    return lv_img_cf_get_px_size(LV_IMG_CF_RGBA8888); 
}

void __gpu_demo_create_fill_mask(pJLGPUTaskHead_t head, 
            struct _lv_draw_ctx_t * draw_ctx,
            const lv_draw_img_dsc_t * draw_dsc, 
            const lv_area_t * coords,
            const void * src)
{
    lv_img_dsc_t * img_dsc_src  = NULL;
    usr_data_t * img_dsc_src_usr = NULL;
    lv_img_dsc_info_t* dsc_src = (lv_img_dsc_info_t*)src;
    uint8_t is_costom_type = ((dsc_src->img_dsc.header.reserved & BIT(0)) &&
                             dsc_src->img_dsc.header.cf == LV_IMG_CF_TRUE_COLOR_ALPHA);

    if(!is_costom_type) {
        //数组模式
        img_dsc_src = (lv_img_dsc_t *)src;
    }else{
        //文件模式
        lv_img_dsc_info_t* dsc_src = (lv_img_dsc_info_t*)src;
        img_dsc_src = &dsc_src->img_dsc;
        img_dsc_src_usr = &dsc_src->file;

    }
    lv_draw_custom_gpu_ctx_t * dcgc = (lv_draw_custom_gpu_ctx_t *)draw_ctx;

    if(JLGPU_TASK_LIST == img_dsc_src->header.cf) {
        // printf("copy");
        if(img_dsc_src->data_size < 1) img_dsc_src->data_size=1;
        gpu_link_task(dcgc->pTaskHead, img_dsc_src->data, NULL, img_dsc_src->data_size);
        return;
    }

    jlgpu_task_basic_param_init(GPU_TASK_IMAGE, ++(dcgc->cnt), 0);
    // printf("cnt %d", dcgc->cnt);
	task_param.texture.mmu_page_size = MMU_PAGE_4K; 
	task_param.texture.adr_mode = 1; 
    task_param.alpha = 255;

    // printf("%f %f %f", dcgc->matrix.m[0][0], dcgc->matrix.m[0][1], dcgc->matrix.m[0][2]);
    // printf("%f %f %f", dcgc->matrix.m[1][0], dcgc->matrix.m[1][1], dcgc->matrix.m[1][2]);
    // printf("%f %f %f", dcgc->matrix.m[2][0], dcgc->matrix.m[2][1], dcgc->matrix.m[2][2]);

    struct rect win_rect;
    jlgpu_get_win_rect(&win_rect);

    lv_matrix_t __mat;
    lv_matrix_identity(&__mat);
    lv_matrix_translate(&__mat, win_rect.left, win_rect.top);

    lv_matrix_multiply(&__mat, &dcgc->matrix);

    lv_matrix_t gpu_mat;
    lv_matrix_inverse(&gpu_mat, &__mat); // 不可逆要处理

    task_param.matrix = &gpu_mat;

    // printf("#%f %f %f", task_param.matrix->m[0][0], task_param.matrix->m[0][1], task_param.matrix->m[0][2]);
    // printf("#%f %f %f", task_param.matrix->m[1][0], task_param.matrix->m[1][1], task_param.matrix->m[1][2]);
    // printf("#%f %f %f", task_param.matrix->m[2][0], task_param.matrix->m[2][1], task_param.matrix->m[2][2]);

    // 需要右移232
#if LV_COLOR_DEPTH == 16
    task_param.red = (draw_dsc->recolor.ch.red<<3);
    task_param.green = (draw_dsc->recolor.ch.green<<2);
    task_param.blue = (draw_dsc->recolor.ch.blue<<3);
#else
    task_param.red = (draw_dsc->recolor.ch.red);
    task_param.green = (draw_dsc->recolor.ch.green);
    task_param.blue = (draw_dsc->recolor.ch.blue);
#endif

    if(img_dsc_src->header.reserved & BIT(1)) {
        printf("img_dsc_src->header.w %d", img_dsc_src->header.w);
        task_param.gpu_free_data = 0;
    }
    
    task_param.texture.big_end = 1;
    task_param.global_alpha = draw_dsc->opa * 128 / 255;
    lv_area_t res_p; 
    _lv_area_intersect(&res_p, draw_ctx->clip_area, coords);
    switch(img_dsc_src->header.cf){
        case LV_IMG_CF_ALPHA_1BIT:
            task_param.format = GPU_FORMAT_A1;
            task_param.texture.not_compress = 1;
            task_param.texture.adr_mode = (img_dsc_src->data_size&BIT(31))?0:1;
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            jlgpu_task_param_3x3_gaussian_low_level(&task_param, &task_param.texture.tran);
            //新增：本case自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;
        case LV_IMG_CF_ALPHA_2BIT:
            task_param.format = GPU_FORMAT_A2;
            task_param.texture.not_compress = 1;
            task_param.texture.adr_mode = (img_dsc_src->data_size&BIT(31))?0:1;
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            //新增：本case自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;
        case LV_IMG_CF_ALPHA_4BIT:
            task_param.format = GPU_FORMAT_A4;
            task_param.texture.not_compress = 1;
            task_param.texture.adr_mode = (img_dsc_src->data_size&BIT(31))?0:1;
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            //新增：本case自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;
        case LV_IMG_CF_ALPHA_8BIT:
            task_param.format = GPU_FORMAT_A8;
            task_param.texture.not_compress = 1;
            task_param.texture.adr_mode = (img_dsc_src->data_size&BIT(31))?0:1;
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            //新增：本case自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;
        case LV_IMG_CF_TRUE_COLOR_ALPHA:
#if LV_COLOR_DEPTH == 16
            task_param.texture.big_end = 0;
            task_param.format = GPU_FORMAT_ARGB8565;
#else
            task_param.format = GPU_FORMAT_ARGB8888;
#endif
            // task_param.texture.not_compress = 1;
            if(is_costom_type){
                // printf("img_dsc_src_usr->compress :%d\n" , img_dsc_src_usr->compress);
                task_param.texture.not_compress = 0;
                task_param.image.compress = img_dsc_src_usr->compress;
                task_param.image.len = img_dsc_src->data_size;
            }else{
                task_param.texture.not_compress = 1;
                task_param.texture.adr_mode = (img_dsc_src->data_size&BIT(31))?0:1;
            }
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            //新增：本case自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;

        case JLGPU_JPG:
            _jl_jpg_t * _jpg = img_dsc_src->data;
            task_param.format = PIXEL_FMT_JPEG;
            if (task_param.rotate_en) {
                task_param.rotate_en = false;	// jpeg 暂不支持旋转
            }
            task_param.task_type = GPU_TASK_DRAW;
            extern void __jpeg_draw_cb(int id, u8 *dst_buf, struct rect *dst_r, struct rect *src_r, u8 bytes_per_pixel, void *priv, void *matrix);
            task_param.cb_func = __jpeg_draw_cb;
            extern int jlui_draw_a_cb_exit(void *draw_info, void *priv);
            task_param.cb_exit = jlui_draw_a_cb_exit; //ani_cb_exit
            task_param.priv = _jpg->opj;
            task_param.priv_len = 0;
            task_param.draw_en = 1;
            task_param.clut_format = task_param.image.clut_format;
            task_param.has_clut = task_param.image.has_clut;
            task_param.texture.data = (u8 *)task_param.info.offset;
            task_param.texture.mmu_tab_base = (u8 *)task_param.info.tab; 
            task_param.alpha = 0; // JPG没有alpha，重置   
            //新增：本case(JPG)自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;
        case JLGPU_JLBUILDER:
            jl_head_img_data_t* img_data = img_dsc_src->data;

            task_param.image = img_data->image;
            if (img_data->info.tab) {
                ui_res_get_image_flash_info(&(task_param.info), &(img_data->info), &(task_param.image));
            } else {
                task_param.info = img_data->info;
            }
            // dump_image_info(&(task_param.image));
            // dump_flash_info(&(task_param.info));
            
            if (task_param.image.format == PIXEL_FMT_JPEG) {
                
            } else {
                task_param.format = task_param.image.format;
                task_param.task_type = GPU_TASK_IMAGE;
            }

            task_param.clut_format = task_param.image.clut_format;
            task_param.has_clut = task_param.image.has_clut;

            if ((task_param.format >= GPU_FORMAT_L4 && task_param.format <= GPU_FORMAT_L1) || (task_param.format >= GPU_FORMAT_A4 && task_param.format <= GPU_FORMAT_A1)) {
                task_param.texture.big_end = 1;
            } else {
                task_param.texture.big_end = 0;
            }
            task_param.texture.mmu_tab_base = (u8 *)task_param.info.tab;

            if (task_param.has_clut) {
                task_param.clut_size = gpu_format_to_lut_size(task_param.format, task_param.clut_format);
                // task_param.texture.adr_mode = 0;
                // if (!task_param.image.compress && task_param.image.strpic_mode) {
                //     task_param.texture.big_end = 1;
                //     task_param.image.strpic_mode = 0;
                // }
                task_param.clut_tab = task_param.info.offset - task_param.clut_size;
                // printf("task_param.clut_tab %x, task_param.info.offset %x", task_param.clut_tab, task_param.info.offset);
            }

            // if ((task_param.image.compress >= 5 && task_param.image.compress <= 8)) {
                // return;
            // }

            // 非virfat存储
            //     task_param.has_clut = CLUT_TAB_FROM_RAM;
            //     task_param.alpha = 0;
            //     task_param.texture.mmu_tab_base = NULL;
            //     task_param.image.len = 0;
            //     task_param.clut_size = gpu_format_to_lut_size(task_param.format, task_param.clut_format);
            //     task_param.clut_tab = zalloc(task_param.clut_size);
            //     memcpy(task_param.clut_tab, task_param.info.offset - task_param.clut_size, task_param.clut_size);
            // }

            if (task_param.format >= GPU_FORMAT_A8 && task_param.format <= GPU_FORMAT_A1) {
                task_param.custom_color = 1;
                task_param.alpha = (draw_dsc->recolor_opa) / 255 * 100;
                task_param.red   = (draw_dsc->recolor.ch.red<<3);
                task_param.green = (draw_dsc->recolor.ch.green<<2);
                task_param.blue  = (draw_dsc->recolor.ch.blue<<3);
                // printf("task_param.alpha %x, draw_dsc->recolor_opa %x, task_param.red %x, task_param.green %x, task_param.blue %x", task_param.alpha, draw_dsc->recolor_opa, task_param.red, task_param.green, task_param.blue);
            }

            task_param.texture.data = (u8 *)task_param.info.offset;
            
            // printf("task_param.image.compress %d", task_param.image.compress);
            task_param.texture.not_compress = (task_param.image.compress >= 1 && task_param.image.compress <= 4) ? 0 : 1;
            break;
        case JLGPU_RU:
            _jl_ru_t *_ru = img_dsc_src->data;
            task_param.image = _ru->image;
            // printf("<%s>--------format:%d, offset:0x%x\n", __func__, task_param.image.format, task_param.image.offset);
            if ((task_param.image.format == PIXEL_FMT_AL88)
                || (task_param.image.format == PIXEL_FMT_AL44)
                || (task_param.image.format == PIXEL_FMT_AL22)
                || (task_param.image.format == PIXEL_FMT_L8)
                || (task_param.image.format == PIXEL_FMT_L4)
                || (task_param.image.format == PIXEL_FMT_L2)
                || (task_param.image.format == PIXEL_FMT_L1)
                || (task_param.image.format == PIXEL_FMT_A8)
                || (task_param.image.format == PIXEL_FMT_A4)
                || (task_param.image.format == PIXEL_FMT_A2)
                || (task_param.image.format == PIXEL_FMT_A1)
            ) {
                printf("task_param.image.format %d", task_param.image.format);
                int tab_size = get_clut_format_tabsize(task_param.image.format, task_param.image.clut_format);
                task_param.image.offset += tab_size;
                task_param.image.len -= tab_size;
            }

            // 通过image获取当前图片的info
            if(_ru->ff.tab){
                ui_res_get_image_flash_info(&task_param.info, &_ru->ff, &task_param.image);
            } else {
                task_param.info = _ru->ff;
            }
            

            // printf("<%s>--------format:%d, offset:0x%x\n", __func__, task_param.image.format, task_param.info.offset);
            // printf("<%s>--------size:%d * %d\n", __func__, task_param.image.width, task_param.image.height);

            if (task_param.image.format == PIXEL_FMT_JPEG) {
                //暂未处理
            } else {
                task_param.format = res_format_to_gpu(task_param.image.format);
                task_param.task_type = GPU_TASK_IMAGE;
            }

            task_param.clut_format = task_param.image.clut_format;
            task_param.has_clut = task_param.image.has_clut;
            task_param.texture.data = (u8 *)task_param.info.offset;//(const uint8_t *)(task_param.info.tab[0] + task_param.info.offset);//(u8 *)task_param.info.offset;
            task_param.texture.mmu_tab_base = (u8 *)task_param.info.tab;//NULL;//(u8 *)task_param.info.tab;

            task_param.texture.not_compress = 0;
            task_param.texture.big_end = 0;


            // printf("<%d>--------format:%d, offset:0x%08x\n", task_param.image.compress, task_param.format, (u32)task_param.texture.data);
            break;  

        case JLGPU_ZIP_ARGB: //JLGPU_ZIP_ARGB
            task_param.texture.big_end = 0;
            #if LV_COLOR_DEPTH == 16
                task_param.format = GPU_FORMAT_ARGB8565; //PIXEL_FMT_ARGB8565;
            #else 
                task_param.format = GPU_FORMAT_ARGB8888;
            #endif
            task_param.texture.not_compress = 0;
            task_param.image.compress = ((img_dsc_src->data_size & 0xff000000)>>24);
            task_param.image.len = (img_dsc_src->data_size & 0x00ffffff);
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            //新增：本case自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;

        case JLGPU_ZIP_A8: //ZIP A8
            // task_param.custom_color = 1;
            task_param.texture.big_end = 0;
            task_param.format = GPU_FORMAT_A8;
            task_param.texture.not_compress = 0;
            task_param.image.compress = ((img_dsc_src->data_size & 0xff000000)>>24);
            task_param.image.len = (img_dsc_src->data_size & 0x00ffffff);
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            // task_param.image.has_clut = CLUT_TAB_FROM_RAM;
            // task_param.image.clut_format = GPU_CLUT_FORMAT_ARGB8888;
            // printf("ZIP A8 %d %d %x %d", task_param.image.compress, task_param.image.len, task_param.texture.data, task_param.red);

            // task_param.clut_tab = zalloc(4);
            // task_param.has_clut = CLUT_TAB_FROM_RAM;
            // task_param.clut_format = GPU_CLUT_FORMAT_ARGB8888;
            // uint32_t c = 0x7fff007f;
            // memcpy(task_param.clut_tab, &c, 4);
            // task_param.clut_size = 4;
            //新增：本case自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;      

        case LV_IMG_CF_USER_ENCODED_0: // ANI
            // printf("LV_IMG_CF_USER_ENCODED_0");
            task_param.format = PIXEL_FMT_JPEG;
            task_param.task_type = GPU_TASK_DRAW;
            extern void jlui_draw_a_cb(int id, u8 *dst_buf, struct rect *dst_r, struct rect *src_r, u8 bytes_per_pixel, void *priv, void *matrix);
            extern int jlui_draw_a_cb_exit(void *draw_info, void *priv);
            task_param.cb_func = jlui_draw_a_cb; // ANI_CB
            task_param.cb_exit = jlui_draw_a_cb_exit; //ani_cb_exit
            task_param.priv = get_ani_st(img_dsc_src->data);
            task_param.priv_len = 0;
            task_param.draw_en = 1;
            //新增：本case(ANI)自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;

        case LV_IMG_CF_USER_ENCODED_1: //AVI
#if 1
            extern void avi_jpeg_init(void * priv);
            extern char* get_ani_name(void *p);
            extern int avi_is_moving;
            if (avi_is_moving) {
                void * avip = get_ani_st(img_dsc_src->data);
                ASSERT(avip);

                if (task_param.rotate_en) {
                    task_param.rotate_en = false;
                }

                int _avi_w = img_dsc_src->header.w;
                int _avi_h = img_dsc_src->header.h;
                u32 _w_align = (_avi_w + 15) / 16 * 16;
                u32 _h_align = (_avi_h + 15) / 16 * 16;

                //新增：cache key由avip+文件名哈希生成
                char *_ani_name = get_ani_name(img_dsc_src->data);
                u32 cache_key = (u32)avip;
                if (_ani_name) {
                    char *_p = _ani_name;
                    while (*_p) cache_key = cache_key * 131 + (u8)*_p++;
                }

                //新增：直接使用wp_slide_begin预存的cache地址，不依赖cache_check
                //cache_check会被GPU渲染管线的vaild_sub使cache失效
                extern void *wp_get_prewarm_cache(u32 key);
                void * cache_addr = wp_get_prewarm_cache(cache_key);
                if (!cache_addr) {
                    cache_addr = gpu_input_stream_cache_check(cache_key);
                }
                if (cache_addr) {
                    task_param.format = GPU_FORMAT_RGB565;
                    task_param.task_type = GPU_TASK_IMAGE;
                    task_param.texture.data = psram_cache_2_no_cache(cache_addr);
                    task_param.texture.not_compress = 1;
                    task_param.texture.adr_mode = 0;
                    task_param.texture.big_end = 0;
                    task_param.image.width = _w_align;
                    task_param.image.height = _h_align;
                    task_param.texture.crop.left = 0;
                    task_param.texture.crop.top = 0;
                    task_param.texture.crop.width = _avi_w;
                    task_param.texture.crop.height = _avi_h;
                    task_param.draw_en = 0;
                    task_param.has_clut = CLUT_TAB_NULL;
                } else {
                    //新增：cache miss，fallback到标准JPEG draw路径
                    extern void *get_avi_opj(void *avip);
                    void *opj = get_avi_opj(avip);
                    if (!opj) {
                        avi_jpeg_init(avip);
                        opj = get_avi_opj(avip);
                    }
                    goto _avi_fallback_jpeg;
                }
            } else {
_avi_fallback_jpeg:
                task_param.format = PIXEL_FMT_JPEG;
                void * avip = get_ani_st(img_dsc_src->data);
                if (task_param.rotate_en) {
                    task_param.rotate_en = false;	// jpeg 暂不支持旋转
                }
                task_param.task_type = GPU_TASK_DRAW;
                extern void __jpeg_draw_cb_gpu(int id, u8 *dst_buf, struct rect *dst_r, struct rect *src_r, u8 bytes_per_pixel, void *priv, void *matrix);
                task_param.cb_func = __jpeg_draw_cb_gpu;
                extern int jlui_draw_a_cb_exit(void *draw_info, void *priv);
                task_param.cb_exit = jlui_draw_a_cb_exit; //ani_cb_exit
                task_param.priv = avip;//jpeg_hd_create_priv(task_param.task_id, task_param.element_id);
                task_param.priv_len = 0;//jpeg_hd_get_priv_len();
                task_param.draw_en = 1;
                task_param.clut_format = task_param.image.clut_format;
                task_param.has_clut = task_param.image.has_clut;
                task_param.texture.data = (u8 *)task_param.info.offset;
                task_param.texture.mmu_tab_base = (u8 *)task_param.info.tab;
                //新增：AVI fallback(JPEG回调路径)自行设置纹理宽高
                task_param.image.width = img_dsc_src->header.w;
                task_param.image.height = img_dsc_src->header.h;
            }
            break; 
#endif
        case LV_IMG_CF_TRUE_COLOR:
#if LV_COLOR_DEPTH == 16
            task_param.texture.big_end = 0;
            task_param.format = GPU_FORMAT_RGB565;
#else
            task_param.format = GPU_FORMAT_RGB8888;
#endif
            task_param.texture.not_compress = 1;
            task_param.texture.adr_mode = (img_dsc_src->data_size&BIT(31))?0:1;
            task_param.texture.data = psram_cache_check(img_dsc_src->data)?psram_cache_2_no_cache(img_dsc_src->data):img_dsc_src->data;
            //新增：本case(TRUE_COLOR)自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;
        case LV_IMG_CF_INDEXED_1BIT:
            task_param.format = GPU_FORMAT_L1;
            task_param.texture.not_compress = 1;
            task_param.clut_size = gpu_format_to_lut_size(GPU_FORMAT_L1, GPU_CLUT_FORMAT_ARGB8888);
            task_param.clut_tab = zalloc(gpu_format_to_lut_size(GPU_FORMAT_L1, GPU_CLUT_FORMAT_ARGB8888));
            memcpy(task_param.clut_tab, img_dsc_src->data, task_param.clut_size);
            int len = (LV_CANVAS_BUF_SIZE_INDEXED_1BIT(img_dsc_src->header.w, img_dsc_src->header.h) - task_param.clut_size);
            task_param.texture.not_compress = 1;
            task_param.texture.data = &img_dsc_src->data[task_param.clut_size];
            task_param.image.len = (len & 0x00ffffff);
            task_param.clut_format = GPU_CLUT_FORMAT_ARGB8888;
            task_param.has_clut = CLUT_TAB_FROM_RAM;
            task_param.texture.mmu_tab_base = NULL;
            /* task_param.acolor |= (0x00 << 24);	// L1格式没有透明度 */
            task_param.alpha = 0x00;	// L1格式没有透明度
            task_param.image.len = 0;
            //新增：本case(INDEXED_1BIT)自行设置纹理宽高
            task_param.image.width = img_dsc_src->header.w;
            task_param.image.height = img_dsc_src->header.h;
            break;
    }

    // task_param.image.left = coords->x1;
    // task_param.image.top = coords->y1;
    //新增：各case须自行设置image.width/height，此处仅做防御性校验，
    //防止漏设导致GPU按0尺寸解析纹理。tile存储的case需用对齐值，线性存储的用header.w
    ASSERT(task_param.image.width && task_param.image.height);
    
    task_param.draw.left = res_p.x1; // coords->x1;
    task_param.draw.top = res_p.y1; // coords->y1;
    task_param.draw.width = lv_area_get_width(&res_p);//task_param.image.width;
    task_param.draw.height = lv_area_get_height(&res_p);//task_param.image.height;

    task_param.crop_en = 1;

    task_param.texture.crop.left = res_p.x1 - coords->x1;
    task_param.texture.crop.top = res_p.y1 - coords->y1;
    task_param.texture.crop.width = lv_area_get_width(&res_p);//task_param.image.width;
    task_param.texture.crop.height = lv_area_get_height(&res_p);//task_param.image.height;

    if (draw_dsc->zoom != 256) {
        task_param.scale_en = 1;
        task_param.texture.tran.ratio_w = (float)draw_dsc->zoom/256.0;
        task_param.texture.tran.ratio_h = (float)draw_dsc->zoom/256.0;
        float zoom_ratio = (float)draw_dsc->zoom / 256.0f;

        lv_coord_t img_w = img_dsc_src->header.w;
        lv_coord_t img_h = img_dsc_src->header.h;

        task_param.draw.left = coords->x1;
        task_param.draw.top = coords->y1;
        task_param.draw.width = img_w * zoom_ratio;
        task_param.draw.height = img_h * zoom_ratio;

        int32_t offset_x = (img_w - task_param.draw.width) / 2;
        int32_t offset_y = (img_h - task_param.draw.height) / 2;
        // printf("before css task_param.draw.left = %d, top = %d, width = %d, height = %d\n", \
        //     task_param.draw.left, task_param.draw.top, task_param.draw.width, task_param.draw.height);
        task_param.draw.left += offset_x;
        task_param.draw.top += offset_y;
        // printf("after css task_param.draw.left = %d, top = %d, width = %d, height = %d\n", \
        //     task_param.draw.left, task_param.draw.top, task_param.draw.width, task_param.draw.height);

        task_param.crop_en = 0;
        task_param.texture.crop.left = 0;
        task_param.texture.crop.top = 0;
        task_param.texture.crop.width = 0;
        task_param.texture.crop.height = 0;
    }

    jlgpu_get_win_rect(&task_param.area);
    //配置图片旋转参数
    if (draw_dsc->angle != 0) {
        task_param.rotate_en = 1;
        task_param.texture.tran.rotate_cx = draw_dsc->pivot.x;	//图片旋转中心(这里的坐标是相对于图片而不是相对于屏幕)
        task_param.texture.tran.rotate_cy = draw_dsc->pivot.y;
        task_param.texture.tran.rotate_dx = draw_dsc->pivot.x + coords->x1;	//旋转之后中心点的坐标
        task_param.texture.tran.rotate_dy = draw_dsc->pivot.y + coords->y1;
        // printf("cx = %d, cy = %d, dx = %d, dy = %d, angle = %f\n", task_param.texture.tran.rotate_cx, task_param.texture.tran.rotate_cy, task_param.texture.tran.rotate_dx, task_param.texture.tran.rotate_dy, task_param.texture.tran.rotate_angle);
        task_param.texture.tran.rotate_angle = (float)draw_dsc->angle/10.0;

        task_param.texture.crop.left = 0;
        task_param.texture.crop.top = 0;
        task_param.texture.crop.width = task_param.image.width;
        task_param.texture.crop.height = task_param.image.height;
    }

    u8 is_alpha_format = (task_param.format >= GPU_FORMAT_A8 && task_param.format <= GPU_FORMAT_A1);
    u8 is_draw_task = (task_param.task_type == GPU_TASK_DRAW);

    if (draw_dsc->recolor_opa > LV_OPA_MIN) {
        if (is_alpha_format) {
            task_param.custom_color = 1;
            task_param.alpha = draw_dsc->recolor_opa * 100 / 255;
        }
    }

    pJLGPUTaskUnit_t *u = jlgpu_update_task_by_id(head, task_param.task_id, task_param.element_id, &task_param);

    if (draw_dsc->recolor_opa > LV_OPA_MIN && !is_alpha_format && !is_draw_task) {
        struct rect recolor_draw = task_param.draw;

        jlgpu_task_fill_param_init(++(dcgc->cnt), 0,
                                   draw_dsc->recolor_opa * 100 / 255,
#if LV_COLOR_DEPTH == 16
                                   draw_dsc->recolor.ch.red << 3,
                                   draw_dsc->recolor.ch.green << 2,
                                   draw_dsc->recolor.ch.blue << 3);
#else
                                   draw_dsc->recolor.ch.red,
                                   draw_dsc->recolor.ch.green,
                                   draw_dsc->recolor.ch.blue);
#endif
        task_param.draw = recolor_draw;
        jlgpu_get_win_rect(&task_param.area);
        task_param.matrix = &gpu_mat;

        jlgpu_update_task_by_id(head, task_param.task_id, task_param.element_id, &task_param);
    }

    // u->info.matrix
    return;
}

void __jpeg_draw_cb(int id, u8 *dst_buf, struct rect *dst_r, struct rect *src_r, u8 bytes_per_pixel, void *priv, void *matrix)
{
    jdec_opj *opj = (jdec_opj *)priv; // jpeg解码句柄
    if (jljpeg_get_decode_hd() && (opj != jljpeg_get_decode_hd()))
    {
        jljpeg_decode_hdl_reset(opj);
        // jljpeg_decode_reset_curr();
    }
    opj->matrix = matrix; // 获取变换矩阵
    // 计算缩放系数
    float ratio_w = 1.0;
    float ratio_h = 1.0;
    if (opj->matrix)
    {
        gpu_matrix_t *m = matrix;
        ratio_w = m->m[0][0]; //
        ratio_h = m->m[1][1]; //
        /* log_debug("ratio_w: %f, ratio_h: %f\n", ratio_w, ratio_h); */
    }

    /* 计算变换后图片的输出区域 */
    struct rect jpeg_draw_src;
    memcpy(&jpeg_draw_src, src_r, sizeof(struct rect));
    // 放大时为中心放大
    int center_y = src_r->top + src_r->height / 2;
    jpeg_draw_src.height = opj->height / ratio_h;
    jpeg_draw_src.top = center_y - jpeg_draw_src.height / 2;
    int center_x = src_r->left + src_r->width / 2;
    jpeg_draw_src.width = opj->width / ratio_w;
    jpeg_draw_src.left = center_x - jpeg_draw_src.width / 2;
    /* DUMP_RECT(__func__, __LINE__, "dst_r", dst_r);						//推屏buf */
    /* DUMP_RECT(__func__, __LINE__, "src_r", src_r);						//jpeg显示区域 */
    /* DUMP_RECT(__func__, __LINE__, "jpeg_draw_src", &jpeg_draw_src);		//jpeg缩放后区域 */

    /* 计算图片输出和推屏Buf的重叠区域 */
    struct rect cover_r_t;
    if (!get_rect_cover(dst_r, src_r, &cover_r_t))
    {
        return;
    }
    // 计算缩放后的区域*以推屏区域、jpeg缩放区域、控件显示区域的交集作为最终输出，放大时受控件尺寸限制会变成中心放大
    struct rect cover_r;
    get_rect_cover(&cover_r_t, &jpeg_draw_src, &cover_r);
    /* DUMP_RECT(__func__, __LINE__, "cover_r", &cover_r);					//重叠区域 */
    // 计算jpeg解码的区域
    int draw_top = cover_r.top - jpeg_draw_src.top; // 绘制的top
    int draw_btm = cover_r.height + draw_top;       // 绘制的bottom
    int draw_h = cover_r.height;                    // 绘制高度
    /* int dec_top = draw_top * ratio_h;										//需要解码的top */
    /* int dec_btm = ceilf((float)draw_btm * ratio_h);							//需要解码的高度，这里需要向上取 */
    /* int dec_h	 = dec_btm - dec_top;										//解码高度 */
    int max_dec_height = (opj->msy << 3) / ratio_h; // 一个mcu分块缩放后可以有效绘制的行数
    int sub_top = 0;
    int sub_height = (draw_h > max_dec_height) ? max_dec_height : draw_h;
    // 按mcu快缩放后的有效高度进行分行处理
    while (sub_top + draw_top < draw_btm)
    {
        int dec_sub_top = (draw_top + sub_top) * ratio_h;
        int dec_sub_btm = ceilf((float)(draw_top + sub_top + sub_height) * ratio_h);
        int dec_sub_h = dec_sub_btm - dec_sub_top;
        /* log_debug("%s draw(%d %d) dec(%d %d)%d maxdec%d sub(%d %d) dec_sub(%d %d)", */
        /* __func__, draw_top, draw_btm, dec_top, dec_btm, dec_h, max_dec_height, sub_top, sub_height, dec_sub_top, dec_sub_btm); */
        struct rect jpeg_dec_r; /*jpeg解码区域*/
        /* jpeg_dec_r.left = (cover_r.left - src_r->left) * ratio_w; */
        jpeg_dec_r.left = (cover_r.left - jpeg_draw_src.left) * ratio_w;
        jpeg_dec_r.top = dec_sub_top;
        jpeg_dec_r.width = cover_r.width * ratio_w;
        jpeg_dec_r.height = dec_sub_h;
        struct rect block_r; /*缩放后显示的区域*/
        block_r.top = cover_r.top + sub_top;
        block_r.height = sub_height;
        block_r.left = dst_r->left;
        block_r.width = dst_r->width;
        /* DUMP_RECT(__func__, __LINE__, "block_r", &block_r); */
        /* DUMP_RECT(__func__, __LINE__, "jpeg_dec_r", &jpeg_dec_r); */
        u8 *disp_buf = dst_buf + (block_r.top - dst_r->top) * 2 * dst_r->width;
        /*启动解码*/
        ASSERT(opj);
#if AVI_CRC_DEBUG_V3
        //新增：V3录制本块decode_start调用参数（调用前快照，逐字节可重放）；同屏多opj则置mixed跳过重放
        if (avi_crc_v3_active) {
            if (avi_crc_v3_rec_cnt == 0) {
                avi_crc_v3_opj = opj;
            } else if (avi_crc_v3_opj != opj) {
                if (!avi_crc_v3_mixed) {
                    avi_crc_v3_mixed = 1;
                    printf("[AVI_CRC3][WARN] scr:%d mixed opj %x/%x, replay skipped\n",
                           (int)avi_crc_v3_scr_no, (int)avi_crc_v3_opj, (int)opj);
                }
            }
            if (avi_crc_v3_rec_cnt < AVI_CRC3_REC_MAX) {
                memcpy(&avi_crc_v3_rec_tab[avi_crc_v3_rec_cnt].draw_src, &jpeg_draw_src, sizeof(struct rect));
                memcpy(&avi_crc_v3_rec_tab[avi_crc_v3_rec_cnt].dec_r, &jpeg_dec_r, sizeof(struct rect));
                memcpy(&avi_crc_v3_rec_tab[avi_crc_v3_rec_cnt].cover_r, &cover_r, sizeof(struct rect));
                memcpy(&avi_crc_v3_rec_tab[avi_crc_v3_rec_cnt].block_r, &block_r, sizeof(struct rect));
                avi_crc_v3_rec_tab[avi_crc_v3_rec_cnt].disp_buf = disp_buf;
                avi_crc_v3_rec_cnt++;
            } else if (!avi_crc_v3_overflow) {
                avi_crc_v3_overflow = 1;
                printf("[AVI_CRC3][WARN] scr:%d rec tab overflow(>%d), replay skipped\n",
                       (int)avi_crc_v3_scr_no, AVI_CRC3_REC_MAX);
            }
        }
#endif
        jljpeg_decode_start(opj, &jpeg_draw_src, &jpeg_dec_r, &cover_r, &block_r, disp_buf);
        sub_top += sub_height;
        sub_height = (sub_top + sub_height + draw_top < draw_btm) ? max_dec_height : draw_btm - draw_top - sub_top;
    }
}