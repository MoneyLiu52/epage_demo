/**
 * @file lv_jlanienc.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "jlani.h"
#if LV_USE_JLANI

#include "os/os_api.h"
//新增：向量B UAF 修复 —— 引用计数 cookie 所需的原子计数与跨任务安全堆
#include "generic/atomic.h"
#include "malloc.h"

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS    &lv_jlani_class

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_jlani_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_jlani_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void next_frame_task_cb(lv_timer_t * t);
void lv_jlani_set_next_frame(int obj_addr);
//新增：供 animig_close 在释放 MV_DRAW 前回写置空 ani，断开 ui 队列残留 Q_CALLBACK 的 UAF
void lv_jlani_invalidate_ani(int obj_addr);

/**********************
 *  STATIC VARIABLES
 **********************/
const lv_obj_class_t lv_jlani_class = {
    .constructor_cb = lv_jlani_constructor,
    .destructor_cb = lv_jlani_destructor,
    .instance_size = sizeof(lv_jlani_t),
    .base_class = &lv_img_class
};

//新增：引用计数 cookie —— 解耦"AVI 解码回调判 obj 死活"与 LVGL 析构对 obj 本体的释放（向量B UAF）。
//      回调(redrawid)携带 cookie 而非 obj 指针；cookie 由 obj/md/每条 in-flight Q_CALLBACK 三方持有，
//      归零才 free。析构置 obj=NULL，in-flight 回调见 NULL 安全返回。判空读 cookie->obj（cookie 保活→有效），
//      不再读已释放的 obj 本体内存，断开"判空即 UAF"的循环论证。
typedef struct {
    atomic_t ref;       //跨任务原子计数（P 解码任务 vs C/D ui 任务）
    lv_jlani_t * obj;   //反查 obj；obj 死后置 NULL（仅 ui 任务写）
} jlani_cookie_t;

void jlani_cookie_ref(void * p)
{
    jlani_cookie_t * ck = (jlani_cookie_t *)p;
    if(ck) atomic_inc(&ck->ref);
}

void jlani_cookie_unref(void * p)
{
    jlani_cookie_t * ck = (jlani_cookie_t *)p;
    if(ck && atomic_dec_and_test(&ck->ref)) {
        free(ck);   //obj/md/所有 in-flight 都释放后才 free
    }
}

/**********************
 *      MACROS
 **********************/
extern int get_ani_width(void *p);
extern int get_ani_height(void *p);
extern void * get_ani_buf(void *p);
extern int get_ani_has_next_frame(void *p);
extern int animing_get_frameCount(void *ap);
extern void animig_close(void *ap);
extern void * animig_open(char *name, int window_id, void *arg);

extern void animig_set_repeat(void *ap, int repeat);
extern void animig_reset(void *ap);

lv_res_t lv_jlani_decoder_built_in_info(lv_img_decoder_t * decoder, const void * src, lv_img_header_t * header)
{
    LV_UNUSED(decoder); /*Unused*/

    // printf("lv_jlani_decoder_built_in_info");

    lv_img_src_t src_type = lv_img_src_get_type(src);
    // printf("%d", src_type);
    if(src_type == LV_IMG_SRC_VARIABLE) {
        lv_img_cf_t cf = ((lv_img_dsc_t *)src)->header.cf;
        // printf("cf %d", cf);
        if(cf >= LV_IMG_CF_RESERVED_15 && cf <= LV_IMG_CF_USER_ENCODED_1) {
            header->w  = ((lv_img_dsc_t *)src)->header.w;
            header->h  = ((lv_img_dsc_t *)src)->header.h;
            header->cf = ((lv_img_dsc_t *)src)->header.cf;
            // printf("whcf %d %d %d", header->w, header->h, header->cf);
            return LV_RES_OK;            
        }
    }
    
    return LV_RES_INV;
}
void _lv_jlani_decoder_init(void)
{

    lv_img_decoder_t *decoder;

    /*Create a decoder for the built in color format*/
    decoder = lv_img_decoder_create();
    LV_ASSERT_MALLOC(decoder);
    if (decoder == NULL) {
        LV_LOG_WARN("lv_img_decoder_init: out of memory");
        return;
    }

    lv_img_decoder_set_info_cb(decoder, lv_jlani_decoder_built_in_info);
    // lv_img_decoder_set_open_cb(decoder, lv_img_decoder_built_in_open);
    // lv_img_decoder_set_read_line_cb(decoder, lv_img_decoder_built_in_read_line);
    // lv_img_decoder_set_close_cb(decoder, lv_img_decoder_built_in_close);

    // extern void __frame_sem_init();
    // __frame_sem_init();
}



/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_jlani_create(lv_obj_t * parent)
{

    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}


// ctrl = 1播放 ，ctrl = 2暂停
void ani_play_ctrl(lv_obj_t * obj, int ctrl){
    lv_jlani_t * aniobj = (lv_jlani_t *) obj;
    if(aniobj->ani)os_taskq_post(((char*)aniobj->ani) + 4, 1, ctrl); 
}


    

void retry_open(void *p){
    lv_jlani_t * aniobj = p;
    lv_jlani_set_src(aniobj, aniobj->img.obj.user_data);
    printf("retry_open");
}
int __gb_ani_obj;
void lv_jlani_set_src(lv_obj_t * obj, const void * src)
{
    lv_jlani_t * aniobj = (lv_jlani_t *) obj;

    // 不支持数组

    // malloc_list_status_printf_all(0,  200);




    /*Close previous ani if any*/
    if(aniobj->ani) {
        lv_img_cache_invalidate_src(&aniobj->imgdsc);
        
        animig_close(aniobj->ani);

        aniobj->ani = NULL;
        aniobj->imgdsc.data = NULL;
    }

    if(src == NULL) {
        return;
    }

    //  检查新视频在其他对象有没有在运行，如果有，清除旧TASK
    char* taskname = strrchr(src, '/');
    taskname = taskname ? taskname + 1 : src;
    printf("have taskname %s ?", taskname);


    OS_SEM get_sem = {0};
    os_sem_create(&get_sem, 0);
    int __obj_ret = 0;
    int ret = os_taskq_post(taskname, 3, 3, &__obj_ret, &get_sem);
    if(ret == 0){ // 任务已经在运行，异步启动
        printf("task %s is running", taskname);

        // __gb_ani_obj;

        os_sem_pend(&get_sem, 0);
        os_sem_del(&get_sem, 0);
        printf("GET %x", __obj_ret);

        //新增：__obj_ret 现为同名任务旧实例的 cookie(由 md->drawid 回填)，经 cookie->obj 取旧 obj 关闭之
        if(__obj_ret) {
            lv_jlani_t * old_aniobj = ((jlani_cookie_t *)__obj_ret)->obj;
            if(old_aniobj) lv_jlani_set_src((lv_obj_t *)old_aniobj, NULL);
        }


    }  else {
        os_sem_del(&get_sem, 0);
    }


    if(lv_img_src_get_type(src) == LV_IMG_SRC_FILE) {
        printf("%s %d", __func__,__LINE__);
        #if TCFG_PSRAM_DEV_ENABLE
        aniobj->ani = animig_open(src, (int)aniobj->cookie, 3|0x80); //新增：window_id 传 cookie（原传 aniobj）
        #else
        aniobj->ani = animig_open(src, (int)aniobj->cookie, 2|0x80); //新增：window_id 传 cookie（原传 aniobj）
        #endif
        printf("%s %d", __func__,__LINE__);
    }
    if(aniobj->ani == NULL) {
        printf("%s %d", __func__,__LINE__);
        LV_LOG_WARN("Could't load the source");
        return;
    }

    //  等待第一帧加载出来
    int start = jiffies_msec();
    uint8_t overtime = 0;
    while(1){
        printf("%s %d", __func__,__LINE__);
        if((get_ani_width(aniobj->ani) && get_ani_height(aniobj->ani))){
            break;
        } 
        if(jiffies_msec()-start>1000){
            overtime = 1;
        }
        os_time_dly(1);
    }
printf("%s %d overtime %d", __func__,__LINE__, overtime);
    if(overtime){
        animig_close(aniobj->ani);
        aniobj->ani = NULL;
        printf("%s %d", __func__,__LINE__);
        LV_LOG_WARN("Could't load the source buf");
        return;
    }
// printf("%s %d", __func__,__LINE__);
    aniobj->imgdsc.data = (aniobj->ani);
    aniobj->imgdsc.header.always_zero = 0;
    aniobj->imgdsc.header.cf = get_ani_format(aniobj->ani) ; 
    aniobj->imgdsc.header.w = get_ani_width(aniobj->ani);
    aniobj->imgdsc.header.h = get_ani_height(aniobj->ani);
    printf("wh %d %d", aniobj->imgdsc.header.w, aniobj->imgdsc.header.h);
    aniobj->last_call = lv_tick_get();

    // printf(">>> %d", aniobj->imgdsc.header.cf);

    lv_img_set_src(obj, &aniobj->imgdsc);


    //新增：set_src 末尾刷首帧。set_next_frame 现以 cookie 为参且末尾会 unref，故同步调用前先 ref 配对
    if(aniobj->cookie) {
        jlani_cookie_ref(aniobj->cookie);
        lv_jlani_set_next_frame((int)aniobj->cookie);
    }
    // lv_timer_resume(aniobj->timer);
    // lv_timer_reset(aniobj->timer);
// printf("%s %d", __func__,__LINE__);
    // next_frame_task_cb(aniobj->timer);
// printf("%s %d", __func__,__LINE__);
}

void lv_jlani_restart(lv_obj_t * obj)
{
    lv_jlani_t * aniobj = (lv_jlani_t *) obj;
    // gd_rewind(aniobj->ani);
    if(aniobj->ani != NULL) {
        animig_set_repeat(aniobj->ani, -1); // 重复
        animig_reset(aniobj->ani);

        // lv_timer_resume(aniobj->timer);
        // lv_timer_reset(aniobj->timer);
    }
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_jlani_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    lv_jlani_t * aniobj = (lv_jlani_t *) obj;

    aniobj->ani = NULL;
    //新增：分配 cookie 并置 obj 那份引用(ref=1)。obj 本体由 LVGL 释放，cookie 独立存活到引用归零。
    aniobj->cookie = zalloc(sizeof(jlani_cookie_t));
    if(aniobj->cookie) {
        jlani_cookie_t * ck = (jlani_cookie_t *)aniobj->cookie;
        atomic_set(&ck->ref, 1);   //obj 持有一份
        ck->obj = aniobj;
    }
    // aniobj->timer = lv_timer_create(next_frame_task_cb, 0, obj);
    // lv_timer_pause(aniobj->timer);
}

static void lv_jlani_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_jlani_t * aniobj = (lv_jlani_t *) obj;
    lv_img_cache_invalidate_src(&aniobj->imgdsc);
    if(aniobj->ani)
        animig_close(aniobj->ani);   //内部 invalidate(ani=NULL)+task_kill+avi_close+free(md)+unref(md 那份)
    aniobj->ani = NULL; //新增：兜底置空（animig_close 内已置空，此处双保险），防 ui 队列残留 Q_CALLBACK 解引用已释放 ani
    //新增：cookie 解耦收尾 —— obj 本体即将被 LVGL 释放，先断开 cookie->obj（in-flight 回调见 NULL 安全 return），
    //      再释放 obj 持有的那份引用。cookie 是否真正 free 由"obj+md+in-flight 全部 unref 归零"决定。
    if(aniobj->cookie) {
        jlani_cookie_t * ck = (jlani_cookie_t *)aniobj->cookie;
        ck->obj = NULL;
        aniobj->cookie = NULL;
        jlani_cookie_unref(ck);
    }
    // lv_timer_del(aniobj->timer);

    // if(aniobj->img.obj.user_data){
    //     lv_mem_free(aniobj->img.obj.user_data);
    //     aniobj->img.obj.user_data = NULL;
    // }
    // lv_async_call_cancel(retry_open, aniobj);
}

//新增：参数语义由 obj 指针改为 cookie 指针(向量B UAF 修复)。
//      AVI 解码任务把本函数+cookie 打包成 Q_CALLBACK 投到 ui 队列；cookie 保活到所有 in-flight 回调消费完，
//      故此处 ck->obj 读取始终有效。obj 已死时 ck->obj==NULL，安全返回。末尾 unref 释放这条 in-flight 引用。
void lv_jlani_set_next_frame(int cookie_addr) {
    jlani_cookie_t * ck = (jlani_cookie_t *)(cookie_addr);
    lv_jlani_t * aniobj = ck ? ck->obj : NULL;
    if(aniobj == NULL || aniobj->ani == NULL) {
        if(ck) jlani_cookie_unref(ck);
        return;
    }
    aniobj->last_call = lv_tick_get();

    aniobj->frame_count = animing_get_frameCount(aniobj->ani);
    aniobj->imgdsc.data = (aniobj->ani);
    aniobj->imgdsc.header.always_zero = 0;
    aniobj->imgdsc.header.cf = get_ani_format(aniobj->ani);
    aniobj->imgdsc.header.w = get_ani_width(aniobj->ani);
    aniobj->imgdsc.header.h = get_ani_height(aniobj->ani);
    lv_img_set_src((lv_obj_t *)aniobj, &aniobj->imgdsc);
    lv_img_cache_invalidate_src(lv_img_get_src((lv_obj_t *)aniobj));
    lv_obj_invalidate((lv_obj_t *)aniobj);
    jlani_cookie_unref(ck);   //新增：消费完这条 in-flight 引用
}

//新增：把 lv_jlani 对象的 ani 置 NULL。
//      AVI 解码任务每解出一帧，会在 display_mjpeg 里把 lv_jlani_set_next_frame 打包成 Q_CALLBACK
//      投递到 ui 任务队列；animig_close 释放 MV_DRAW 后，task_kill 不会清空 ui 队列里已排队的回调。
//      若 ani 仍是非 NULL 悬垂指针，ui 任务取出残留回调时会逃过 set_next_frame 的 NULL 检查，
//      解引用已释放 PSRAM → hmem 读异常死机。故 animig_close 在 free 前先调本函数置空 ani。
void lv_jlani_invalidate_ani(int cookie_addr) {
    jlani_cookie_t * ck = (jlani_cookie_t *)(cookie_addr);
    if(ck && ck->obj) ck->obj->ani = NULL;
}

static void next_frame_task_cb(lv_timer_t * t)
{
    lv_obj_t * obj = t->user_data;
    lv_jlani_t * aniobj = (lv_jlani_t *) obj;

    if(aniobj->ani == NULL) return;

    uint32_t elaps = lv_tick_elaps(aniobj->last_call);
    // if(elaps < aniobj->ani->gce.delay * 10) return;

    // printf("next_frame_task_cb");

    aniobj->last_call = lv_tick_get();

    int has_next = get_ani_has_next_frame(aniobj->ani);//gd_get_frame(aniobj->ani);
    if(has_next == 0) {
        /*It was the last repeat*/
        lv_res_t res = lv_event_send(obj, LV_EVENT_READY, NULL);
        lv_timer_pause(t);
        if(res != LV_FS_RES_OK) return;
    }

    //新增：去掉+1，避免dec_fc=0时条件永远为TRUE导致GPU持续占用JPG解码器死锁
    //第一帧由lv_jlani_set_src直接设置lv_img_set_src，不需要这里重复
    // printf("animing_get_frameCount(aniobj->ani) %d, aniobj->frame_count %d", animing_get_frameCount(aniobj->ani), aniobj->frame_count);
    if(animing_get_frameCount(aniobj->ani) != aniobj->frame_count){
        // printf("updata frame");
        aniobj->frame_count = animing_get_frameCount(aniobj->ani);
        aniobj->imgdsc.data = (aniobj->ani);
        aniobj->imgdsc.header.always_zero = 0;
        aniobj->imgdsc.header.cf = get_ani_format(aniobj->ani);
        aniobj->imgdsc.header.w = get_ani_width(aniobj->ani);
        aniobj->imgdsc.header.h = get_ani_height(aniobj->ani);
        lv_img_set_src(obj, &aniobj->imgdsc);
        lv_img_cache_invalidate_src(lv_img_get_src(obj));
        lv_obj_invalidate(obj);
    }

    
}

#endif /*LV_USE_JLANI*/
