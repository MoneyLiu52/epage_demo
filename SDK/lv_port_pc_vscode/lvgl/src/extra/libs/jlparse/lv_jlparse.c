/**
 * @file lv_jlparse.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_jlparse.h"
#if 1//LV_USE_jlparse

#include "jlgpu_image_compress.h"
    extern const int __LV_COLOR_DEPTH;
    extern const int  __TCFG_PSRAM_DEV_ENABLE;
    extern const int  __LV_MEM_CUSTOM;
#if 1//ndef WIN32
#define BOOL_DEFINE_CONFLICT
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
#include "jljpeg_decode.h"

#endif



#include <stdbool.h>
#include "../../../core/lv_disp.h"
#include "../../../core/lv_refr.h"
#include "../../../../../lvgl/src/misc/lv_lru.h"
#include "./../../../../src/draw/sw/lv_draw_sw.h"
/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
static lv_area_t *blend_area = NULL;
static lv_draw_ctx_t * blend_ctx = NULL;
static lv_obj_t * blend_obj = NULL;
static int block_line_start = -1;
static int block_line_end = -1;
static uint8_t * block_buf;
static int block_size;
static int last_block_size;



static myzipdraw _mydrawcb;

int line_in_callback(int width, int bpp, int h, int height, u8 **line_buf, int *line_buf_size)
{
    
    int dh = (height==1)?16:height;
    block_size = ((width * bpp + 7) / 8) * dh;

    h += blend_area->y1;
    
    /* 未命中 */
    if (!(h >= block_line_start && h <= block_line_end)) {
        block_line_start = blend_area->y1;
        block_line_end = block_line_start + dh - 1;
        while(!(h >= block_line_start && h <= block_line_end)) {
            block_line_start = block_line_end + 1;
            block_line_end = block_line_start + dh - 1;
        }

        if(block_line_end > blend_area->y2) block_line_end = blend_area->y2;

        if(last_block_size != block_size) {
            
            if(block_buf) {
                lv_mem_free(block_buf);
                block_buf = NULL;
            }
            block_buf = lv_mem_alloc(block_size);
            LV_ASSERT_NULL(block_buf);            
            // memset(block_buf, 0, block_size);

            last_block_size = block_size;
        }

        memset(block_buf, 0, block_size);

        blend_ctx->buf_area->y1 = block_line_start;
        blend_ctx->buf_area->y2 = block_line_end;
        blend_ctx->buf = block_buf;
        
        if(blend_obj)
        {
            lv_obj_redraw(blend_ctx, blend_obj); 
        }        
        
        if(_mydrawcb) {
            _mydrawcb(blend_ctx);
        } 
        
    } 

    *line_buf       = (u8 *)&block_buf[(width * bpp + 7) / 8 * (h-block_line_start)];
    *line_buf_size  = (width * bpp + 7) / 8 * height;

    // *line_buf = (u8 *)&image_a8_128x64_pixel[(width * bpp + 7) / 8 * h];
    // *line_buf_size = (width * bpp + 7) / 8 * height;

    return 0;
}

int line_out_callback(int width, int bpp, int h, int height, u8 **line_buf, int *line_buf_size)
{
    // printf("%s(), width : %d, bpp : %d, h : %d, height : %d, line_buf : 0x%x, line_buf_size : 0x%x\n", __func__, width, bpp, h, height, (u32)*line_buf, (u32)*line_buf_size);

    return 0;
}


// typedef struct {
//     lv_draw_sw_ctx_t base_sw_ctx;
//     /*Add custom GPU specific fields here*/
//     pJLGPUTaskHead_t pTaskHead;
//     lv_lru_t * label_lru;
//     int cnt;
//     uint64_t protected_access_count_start;
//     uint8_t use_lru;
// } lv_draw_custom_gpu_ctx_t;

void * get_ctx_pTaskHead(void * p){
    lv_draw_custom_gpu_ctx_t * pp = p;
    return pp->pTaskHead;
}

void * get_ctx_cache(void * p){
    lv_draw_custom_gpu_ctx_t * pp = p;
    return pp->label_lru;
}

bool lv_jlparse_take_to_buf(jlparse_dsc_t * dsc, lv_obj_t * obj, lv_img_cf_t cf, bool perf, void * ext_cache)
{
    LV_ASSERT_NULL(obj);
    LV_ASSERT_NULL(dsc);
    

    if(dsc) {
        printf("jlgpu_delete_task_list_head dsc->taskp.data %p\n",dsc->taskp.data);
        if(dsc->taskp.data) {
            // 释放旧的任务链
            jlgpu_delete_task_list_head(dsc->taskp.data); 
            dsc->taskp.data = NULL;
        }
    }


    LV_ASSERT_NULL(dsc);

    /*Width and height determine jlparse image size.*/
    // lv_coord_t w = lv_obj_get_width(obj);
    // lv_coord_t h = lv_obj_get_height(obj);
    lv_coord_t ext_size = _lv_obj_get_ext_draw_size(obj);
    // w += ext_size * 2;
    // h += ext_size * 2;

    // printf("wh %d %d", w, h);

    lv_area_t jlparse_area;
    lv_obj_get_coords(obj, &jlparse_area);
    // lv_area_increase(&jlparse_area, ext_size, ext_size);

    // printf("wh %d %d %d %d", jlparse_area.x1, jlparse_area.y1, jlparse_area.x2, jlparse_area.y2);

    // lv_memset_00(dsc, sizeof(jlparse_dsc_t));

    lv_disp_t * obj_disp = lv_obj_get_disp(obj);
    lv_disp_drv_t driver;
    lv_disp_drv_init(&driver);

    // 用离屏渲染器，不带LRU管理的
    extern void jlparse_lv_draw_custom_gpu_ctx_init(struct _lv_disp_drv_t * drv, lv_draw_ctx_t * draw_ctx);
    driver.draw_ctx_init = jlparse_lv_draw_custom_gpu_ctx_init;

    /*In lack of a better idea use the resolution of the object's display*/
    driver.hor_res = lv_disp_get_hor_res(obj_disp);
    driver.ver_res = lv_disp_get_ver_res(obj_disp);

    // printf("dispwh %d %d", driver.hor_res, driver.ver_res);
    

    //  离屏句柄
    lv_disp_t fake_disp;
    lv_memset_00(&fake_disp, sizeof(lv_disp_t));
    fake_disp.driver = &driver;

    // 离屏渲染器
    lv_draw_ctx_t * draw_ctx = lv_mem_alloc(fake_disp.driver->draw_ctx_size);
    lv_memset_00(draw_ctx, fake_disp.driver->draw_ctx_size);
    lv_draw_custom_gpu_ctx_t * dcgc = (lv_draw_custom_gpu_ctx_t *)draw_ctx;
    LV_ASSERT_MALLOC(draw_ctx);
    fake_disp.driver->draw_ctx_init(fake_disp.driver, draw_ctx);
    fake_disp.driver->draw_ctx = draw_ctx;

    driver.draw_ctx = draw_ctx;

    lv_matrix_identity(&dcgc->matrix);

    if(ext_cache){
        dcgc->label_lru = ext_cache;
    } else {
        if(dsc->cache == NULL)   dsc->cache = lv_lru_create(10*1024*1024, 1024*1024, lv_img_buf_free, lv_mem_free);
        LV_ASSERT_MALLOC(dsc->cache);
        dcgc->label_lru = dsc->cache;        
    }

    dcgc->use_lru = 1;


    // 备份原来的渲染器并替换为离屏渲染器
    lv_disp_t * refr_ori = _lv_refr_get_disp_refreshing();
    _lv_refr_set_disp_refreshing(&fake_disp);

    
    /* 任务链格式 */
    if(cf == JLGPU_TASK_LIST) {
        /* 设置渲染器区域 */
        draw_ctx->clip_area = &jlparse_area;
        draw_ctx->buf_area = &jlparse_area;
        draw_ctx->buf = NULL; // NULL推送任务链
        /* 创建任务头 */
        void * buf = jlgpu_create_task_list_head();
        if(buf == NULL) {
            // lv_mem_free(draw_ctx);
            printf("jlgpu_create_task_list_head failed");
            LV_ASSERT_NULL(buf);
        }
        /* 渲染器补充任务头 */
        dcgc->pTaskHead = buf;  
        printf("func:%s ,jlgpu_create_task_list_head 0x%x", __func__ , (int)dcgc->pTaskHead);
        /* 配置LV图像头信息 */
        // jlgpu_task_list_t * list = lv_mem_alloc(sizeof(jlgpu_task_list_t));
        // LV_ASSERT_NULL(list);
        // list->pTaskHead = dcgc->pTaskHead;
        // list->cache = dcgc->label_lru;
        // dsc->cache = dcgc->label_lru;
        dsc->taskp.data = dcgc->pTaskHead;
        dsc->taskp.data_size = 0;
        dsc->taskp.header.w = lv_area_get_width(&jlparse_area);
        dsc->taskp.header.h = lv_area_get_height(&jlparse_area);
        dsc->taskp.header.cf = JLGPU_TASK_LIST;
        /* GPU输出格式，这个应该没意义 */
        jlgpu_set_task_list_out_format(dcgc->pTaskHead, GPU_FORMAT_RGB565);
        /* 创建GPU背景任务 */
        struct rect bg_rect;
        bg_rect.left   = draw_ctx->clip_area->x1;
        bg_rect.top    = draw_ctx->clip_area->y1;
        bg_rect.width  = lv_area_get_width(draw_ctx->clip_area);//  __this->info.width;	// 背景任务绘制区域为全屏
        bg_rect.height = lv_area_get_height(draw_ctx->clip_area);//     __this->info.height;
        extern void gpu_port_demo_create_bg_task(pJLGPUTaskHead_t p, struct rect draw_rect, u32 color);
        gpu_port_demo_create_bg_task(dcgc->pTaskHead, bg_rect, 0x00);
        /* 软件合成输出设置成ARGB8565 */
        lv_disp_drv_use_generic_set_px_cb(&driver, LV_IMG_CF_TRUE_COLOR_ALPHA); 
        /* 渲染器收集GPU任务 */
        lv_obj_redraw(draw_ctx, obj);    
    } 
    
    
    // else {
    //     ASSERT(0, "JLGPU_ZIP_A8 与JLGPU_ZIP_ARGB没做好");
    //     /* 图像格式 */
    //     enum JLGPU_COMPRESS_FORMAT gpu_fmt;
    //     if(cf == JLGPU_ZIP_ARGB) {
    //         lv_disp_drv_use_generic_set_px_cb(&driver, LV_IMG_CF_TRUE_COLOR_ALPHA); 
    //         if(LV_COLOR_DEPTH == 16) {
    //             gpu_fmt = JLGPU_COMPRESS_FORMAT_ARGB8565;
    //         } else {
    //             gpu_fmt = JLGPU_COMPRESS_FORMAT_ARGB8888;
    //         }
    //     } else if(cf == JLGPU_ZIP_A8) {
    //         lv_disp_drv_use_generic_set_px_cb(&driver, LV_IMG_CF_ALPHA_8BIT); 
    //         gpu_fmt = JLGPU_COMPRESS_FORMAT_A8;
    //     } 
            
    //     /* 传递到压缩回调 */
    //     block_line_start = 0;
    //     block_line_end = -1;
    //     blend_ctx = draw_ctx;
    //     blend_area = &jlparse_area;
    //     blend_obj = obj;
    //     _mydrawcb = NULL;

    //     /* 设置渲染器区域 */
    //     lv_area_t _draw_area = jlparse_area;
    //     draw_ctx->clip_area = &_draw_area;
    //     draw_ctx->buf_area = &_draw_area;
    //     draw_ctx->buf = block_buf; 
        
    //     struct compress_info compress_info = {0};
    //     jlgpu_image_compress(lv_area_get_width(&jlparse_area), lv_area_get_height(&jlparse_area), gpu_fmt, 
    //             perf, NULL,NULL, line_in_callback, line_out_callback, 0x1000, 0x400, &compress_info);

    //     lv_mem_buf_release(block_buf);
    //     block_buf = NULL;

    //     // printf("compress size %d mode %d", compress_info.compress_size, compress_info.compress_mode);
    //     // put_buf(compress_info.compress_buf, compress_info.compress_size);

    //     /* 配置LV图像头信息 */
    //     dsc->dsc.data = compress_info.compress_buf;
    //     dsc->dsc.data_size = (compress_info.compress_size | ((uint32_t)compress_info.compress_mode<<24));
    //     dsc->dsc.header.w = lv_area_get_width(&jlparse_area);
    //     dsc->dsc.header.h = lv_area_get_height(&jlparse_area);
    //     dsc->dsc.header.cf = cf;
    // }




    // 恢复原来的渲染器
    _lv_refr_set_disp_refreshing(refr_ori);
    obj_disp->driver->draw_ctx_deinit(fake_disp.driver, draw_ctx);
    lv_mem_free(draw_ctx);



    return LV_RES_OK;
}

/** Take jlparse for object with its children, alloc the memory needed.
 *
 * @param obj    The object to generate jlparse.
 * @param cf     color format for generated image.
 *
 * @return a pointer to an image descriptor, or NULL if failed.
 */
bool lv_jlparse_take(jlparse_dsc_t * dsc, lv_obj_t * obj, lv_img_cf_t cf, bool perf, void * ext_cache)
{
    lv_obj_update_layout(obj);

    LV_ASSERT_NULL(obj);
    return lv_jlparse_take_to_buf(dsc, obj, cf, perf, ext_cache);
}

jlparse_dsc_t * lv_jlparse_alloc(){
    jlparse_dsc_t * dsc = lv_mem_alloc(sizeof(jlparse_dsc_t));
    LV_ASSERT_NULL(dsc);
    lv_memset_00(dsc, sizeof(jlparse_dsc_t));
    return dsc;
}

/** Free the jlparse image returned by @ref lv_jlparse_take
 *
 * It will firstly free the data image takes, then the image descriptor.
 *
 * @param dsc    The image descriptor generated by lv_jlparse_take.
 *
 */
void lv_jlparse_free(jlparse_dsc_t * dsc)
{
    if(!dsc)
        return;

    /* 任务链格式 */
    if(dsc->taskp.header.cf == JLGPU_TASK_LIST) {
        /* 释放任务链 */
        if(dsc->taskp.data) {
            printf("func:%s jlgpu_delete_task_list_head 0x%x\n",__func__ , (int)dsc->taskp.data);
            jlgpu_delete_task_list_head(dsc->taskp.data);  
        }  

        if(dsc->cache) {
            lv_lru_del(dsc->cache);
        }
        
        lv_mem_free(dsc);
    } else {
        // ASSERT(0, "JLGPU_ZIP_A8 与JLGPU_ZIP_ARGB没做好");
        // lv_mem_free(dsc);
        // lv_img_buf_free(dsc);
    }
}

void __set_px_cb_alpha8(lv_disp_drv_t * disp_drv, uint8_t * buf, lv_coord_t buf_w, lv_coord_t x, lv_coord_t y,
                             lv_color_t color, lv_opa_t opa)
{
    if( opa<= LV_OPA_MIN) return;
    uint8_t br = lv_color_brightness(color);
    lv_img_dsc_t d;
    d.data = buf;
    d.header.w = buf_w;
    d.header.cf = LV_IMG_CF_ALPHA_8BIT;
    d.header.always_zero = 0;
    d.header.h = 1;    /*Doesn't matter*/
    if(opa < LV_OPA_MAX) {
        uint8_t bg = lv_img_buf_get_px_alpha(&d, x, y);
        br = (uint16_t)((uint16_t)br * opa + (bg * (255 - opa))) >> 8;
    }
    buf[buf_w * y + x]  = br;
}


void *jlgpu_image_compress_malloc(size_t size)
{
    return lv_mem_alloc(size);
}

void *jlgpu_image_compress_realloc(void *__ptr, size_t __size)
{
    return lv_mem_realloc(__ptr, __size);
}

// void *my_gpu_malloc(size_t size)
// {
//     return malloc(size);
// }

lv_img_dsc_t * lv_jlparse_take_ctx(lv_draw_ctx_t * draw_ctx, myzipdraw mydrawcb, lv_obj_t * myobj, lv_area_t jlparse_area, lv_img_cf_t cf, bool perf)
{
    if(cf == JLGPU_TASK_LIST) return NULL;

    lv_img_dsc_t * dsc = lv_mem_alloc(sizeof(lv_img_dsc_t));
    lv_memset_00(dsc, sizeof(lv_img_dsc_t));
    lv_disp_t * d = _lv_refr_get_disp_refreshing();

    /* 备份 */
    lv_area_t *ori_buf_area = draw_ctx->buf_area;
    lv_area_t *ori_clip_area = draw_ctx->clip_area;
    void * oribuf = draw_ctx->buf;
    void * ori_set_px_cb = d->driver->set_px_cb;

    /* 图像格式 */
    enum JLGPU_COMPRESS_FORMAT gpu_fmt;
    if(cf == JLGPU_ZIP_ARGB) {
        lv_disp_drv_use_generic_set_px_cb(d->driver, LV_IMG_CF_TRUE_COLOR_ALPHA);
        if(LV_COLOR_DEPTH == 16) {
            gpu_fmt = JLGPU_COMPRESS_FORMAT_ARGB8565;
        } else {
            gpu_fmt = JLGPU_COMPRESS_FORMAT_ARGB8888;
        }
    } else if(cf == JLGPU_ZIP_A8) {
        // lv_disp_drv_use_generic_set_px_cb(d->driver, LV_IMG_CF_ALPHA_4BIT);
        d->driver->set_px_cb = __set_px_cb_alpha8; // 稍微优化一下
        gpu_fmt = JLGPU_COMPRESS_FORMAT_A8;
    } 
    
    /* 传递到压缩回调 */
    block_line_start = 0;
    block_line_end = -1;
    blend_ctx = draw_ctx;
    blend_area = &jlparse_area;
    blend_obj = myobj;
    _mydrawcb = mydrawcb;

    /* 设置渲染器区域 */
    lv_area_t _draw_area = jlparse_area;
    draw_ctx->clip_area = &_draw_area;
    draw_ctx->buf_area = &_draw_area;
    draw_ctx->buf = block_buf; 
    
    struct compress_info compress_info = {0};
    // printf("func:%s line:%d\n", __func__, __LINE__);
    // int diff_us = 0;
    // int start_us = get_system_us();
    jlgpu_image_compress(lv_area_get_width(&jlparse_area), lv_area_get_height(&jlparse_area), gpu_fmt, 
            perf, NULL,NULL, line_in_callback, line_out_callback, 0x100, 0x100, &compress_info);
    // diff_us = get_system_us() - start_us;
    lv_mem_free(block_buf);
    block_buf = NULL;
    last_block_size = 0;

    /* 还原 */
    draw_ctx->buf_area = ori_buf_area;
    draw_ctx->clip_area = ori_clip_area;
    draw_ctx->buf = oribuf;
    d->driver->set_px_cb = ori_set_px_cb;   

    // printf("compress size %d mode %d", compress_info.compress_size, compress_info.compress_mode);
    // put_buf(compress_info.compress_buf, compress_info.compress_size);

    if(compress_info.compress_buf == NULL){
        LV_ASSERT_NULL(compress_info.compress_buf);
    }

    /* 配置LV图像头信息 */
    dsc->data = compress_info.compress_buf;
    dsc->data_size = (compress_info.compress_size | ((uint32_t)compress_info.compress_mode<<24));
    dsc->header.w = lv_area_get_width(&jlparse_area);
    dsc->header.h = lv_area_get_height(&jlparse_area);
    dsc->header.cf = cf;

// psram环境 或者lvgl内存池 拷贝到lv malloc内存
    // if (__TCFG_PSRAM_DEV_ENABLE || __LV_MEM_CUSTOM==0){
    //     uint8_t * _imgdata = lv_mem_alloc(compress_info.compress_size);
    //     if(_imgdata == NULL) {
    //         LV_ASSERT_NULL(_imgdata);
    //         free(compress_info.compress_buf);
    //         lv_mem_free(_imgdata);
    //         return NULL;
    //     }
    //     memcpy(_imgdata, compress_info.compress_buf, compress_info.compress_size);
    //     free(compress_info.compress_buf);
    //     dsc->data = _imgdata;
    // }

    return dsc;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

#endif /*LV_USE_jlparse*/
