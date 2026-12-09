/**
 * @file lv_jlani.h
 *
 */

#ifndef LV_JLANI_H
#define LV_JLANI_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../../../lvgl.h"
#if LV_USE_JLANI

// #include "gifdec.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    lv_img_t img;
    void * ani;
    lv_timer_t * timer;
    lv_img_dsc_t imgdsc;
    uint32_t last_call;
    int frame_count;
    void * cookie; //新增：引用计数 cookie，解耦"回调判 obj 死活"与 LVGL 管不到的 obj 本体释放（向量B UAF 修复）
} lv_jlani_t;

extern const lv_obj_class_t lv_jlani_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * lv_jlani_create(lv_obj_t * parent);
void lv_jlani_set_src(lv_obj_t * obj, const void * src);
void lv_jlani_restart(lv_obj_t * gif);
//新增：供 animig_close 在释放 MV_DRAW 前回写置空 ani，断开 ui 队列残留 Q_CALLBACK 的 UAF
//      参数语义已由 obj 指针改为 cookie 指针（见 jlani.c jlani_cookie_t）
void lv_jlani_invalidate_ani(int cookie_addr);
//新增：cookie 引用计数接口（向量B UAF 修复）。obj/md/每条 in-flight Q_CALLBACK 三方持有，归零才 free cookie
void jlani_cookie_ref(void * ck);
void jlani_cookie_unref(void * ck);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_JLANI*/

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /*LV_JLANI_H*/
