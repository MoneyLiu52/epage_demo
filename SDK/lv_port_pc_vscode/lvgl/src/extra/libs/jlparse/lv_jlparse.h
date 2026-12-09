/**
 * @file lv_jlparse.h
 *
 */

#ifndef LV_jlparse_H
#define LV_jlparse_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stddef.h>

#include "../../../lv_conf_internal.h"
#include "../../../core/lv_obj.h"
#include "../../../../../lvgl/src/misc/lv_lru.h"

#include "gpu_port.h"		// module head file
/*********************
 *      DEFINES
 *********************/

#if LV_USE_jlparse
/**********************
 *      TYPEDEFS
 **********************/
    // LV_IMG_CF_RESERVED_22,      arc自定义绘图        /**< Reserved for further use.*/
    // LV_IMG_CF_RESERVED_23,      rect自定义绘图        /**< Reserved for further use.*/

    // LV_IMG_CF_USER_ENCODED_0,    ani      /**< User holder encoding format.*/
    // LV_IMG_CF_USER_ENCODED_1,    avi


#define JLGPU_TASK_LIST         LV_IMG_CF_RESERVED_21
#define JLGPU_ZIP_A8            LV_IMG_CF_RESERVED_20  // 没做好
#define JLGPU_ZIP_ARGB          LV_IMG_CF_RESERVED_19  // 没做好

// typedef struct {
//     pJLGPUTaskHead_t pTaskHead;
//     void * cache;
// } jlgpu_task_list_t;

// 部分A8压缩
// LRU内存占用情况  
// A8+A2           A8      A2
// 数字表盘：16K    19K    18K
// 指针表盘：10K    13K    8K
// 电话页：16K      20K    17K
// 血氧页：29K      31K    27K
// 血氧值：15K      17K    13K
// 测量页：27K      30K    28K
// 天气页：13K      15K    10K
// 天气列表：12K    17K    10K


#include "../../../../../../lv_port_pc_vscode/lvgl/src/draw/sw/lv_draw_sw.h"
#include "lv_matrix.h"

// 
/**********************
 * GLOBAL PROTOTYPES
 **********************/


typedef struct {
    lv_draw_sw_ctx_t base_sw_ctx;
    /*Add custom GPU specific fields here*/
    pJLGPUTaskHead_t pTaskHead;
    lv_lru_t * label_lru;
    int cnt;
    uint64_t protected_access_count_start;
    uint8_t use_lru;
    lv_matrix_t matrix;
} lv_draw_custom_gpu_ctx_t;


// 仅支持JLGPU_TASK_LIST输入
typedef struct {
    lv_img_dsc_t taskp;
    void * cache;
} jlparse_dsc_t;

typedef struct {
    jlparse_dsc_t *list;
    lv_obj_t * obj;
} _dsc_obj;

typedef struct {
    lv_lru_t * cache;
    uint16_t cachenum;
    uint16_t  pagenum;
    _dsc_obj *pageinfo;
    uint64_t cache_cnt;
    uint64_t low_cnt;
} gpu3d_task;

bool lv_jlparse_take(jlparse_dsc_t * dsc, lv_obj_t * obj, lv_img_cf_t cf, bool perf, void * ext_cache);
jlparse_dsc_t * lv_jlparse_alloc();
// 释放任务链
void lv_jlparse_free(jlparse_dsc_t * dsc);


// 底层使用，其他数据是底层malloc的，需要转移到lv_mem_alloc，再调用
typedef void (*myzipdraw)(lv_draw_ctx_t *ctx);
lv_img_dsc_t * lv_jlparse_take_ctx(lv_draw_ctx_t * draw_ctx, myzipdraw mydrawcb, lv_obj_t * myobj, lv_area_t jlparse_area, lv_img_cf_t cf, bool perf);
void __set_px_cb_alpha8(lv_disp_drv_t * disp_drv, uint8_t * buf, lv_coord_t buf_w, lv_coord_t x, lv_coord_t y,
                             lv_color_t color, lv_opa_t opa);
/**********************
 *      MACROS
 **********************/
#endif /*LV_USE_jlparse*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
