/**
 * @file lv_imgbtn.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lv_imgbtn.h"

#if LV_USE_IMGBTN != 0

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS &lv_imgbtn_class

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_imgbtn_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void draw_main(lv_event_t * e);
static void lv_imgbtn_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void refr_img(lv_obj_t * imgbtn);
static lv_imgbtn_state_t suggest_state(lv_obj_t * imgbtn, lv_imgbtn_state_t state);
lv_imgbtn_state_t get_state(const lv_obj_t * imgbtn);

/**********************
 *  STATIC VARIABLES
 **********************/
const lv_obj_class_t lv_imgbtn_class = {
    .base_class = &lv_obj_class,
    .instance_size = sizeof(lv_imgbtn_t),
    .constructor_cb = lv_imgbtn_constructor,
    .event_cb = lv_imgbtn_event,
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/**
 * Create an image button object
 * @param parent pointer to an object, it will be the parent of the new image button
 * @return pointer to the created image button
 */
lv_obj_t * lv_imgbtn_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

/*=====================
 * Setter functions
 *====================*/

/**
 * Set images for a state of the image button
 * @param obj pointer to an image button object
 * @param state for which state set the new image
 * @param src_left pointer to an image source for the left side of the button (a C array or path to
 * a file)
 * @param src_mid pointer to an image source for the middle of the button (ideally 1px wide) (a C
 * array or path to a file)
 * @param src_right pointer to an image source for the right side of the button (a C array or path
 * to a file)
 */
void lv_imgbtn_set_src(lv_obj_t * obj, lv_imgbtn_state_t state, const void * src_left, const void * src_mid,
                       const void * src_right)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;
    printf("state %d src_left: %s, src_mid: %s, src_right: %s\n", state, src_left, src_mid, src_right);
    imgbtn->img_src_left[state] = src_left;
    imgbtn->img_src_mid[state] = src_mid;
    imgbtn->img_src_right[state] = src_right;

    refr_img(obj);
}

void lv_imgbtn_set_state(lv_obj_t * obj, lv_imgbtn_state_t state)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    lv_state_t obj_state = LV_STATE_DEFAULT;
    if(state == LV_IMGBTN_STATE_PRESSED || state == LV_IMGBTN_STATE_CHECKED_PRESSED) obj_state |= LV_STATE_PRESSED;
    if(state == LV_IMGBTN_STATE_DISABLED || state == LV_IMGBTN_STATE_CHECKED_DISABLED) obj_state |= LV_STATE_DISABLED;
    if(state == LV_IMGBTN_STATE_CHECKED_DISABLED || state == LV_IMGBTN_STATE_CHECKED_PRESSED ||
       state == LV_IMGBTN_STATE_CHECKED_RELEASED) {
        obj_state |= LV_STATE_CHECKED;
    }

    lv_obj_clear_state(obj, LV_STATE_CHECKED | LV_STATE_PRESSED | LV_STATE_DISABLED);
    lv_obj_add_state(obj, obj_state);

    refr_img(obj);
}

/*=====================
 * Getter functions
 *====================*/

/**
 * Get the left image in a given state
 * @param obj pointer to an image button object
 * @param state the state where to get the image (from `lv_btn_state_t`) `
 * @return pointer to the left image source (a C array or path to a file)
 */
const void * lv_imgbtn_get_src_left(lv_obj_t * obj, lv_imgbtn_state_t state)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);

    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;

    return imgbtn->img_src_left[state];
}

/**
 * Get the middle image in a given state
 * @param obj pointer to an image button object
 * @param state the state where to get the image (from `lv_btn_state_t`) `
 * @return pointer to the middle image source (a C array or path to a file)
 */
const void * lv_imgbtn_get_src_middle(lv_obj_t * obj, lv_imgbtn_state_t state)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;

    return imgbtn->img_src_mid[state];
}

/**
 * Get the right image in a given state
 * @param obj pointer to an image button object
 * @param state the state where to get the image (from `lv_btn_state_t`) `
 * @return pointer to the left image source (a C array or path to a file)
 */
const void * lv_imgbtn_get_src_right(lv_obj_t * obj, lv_imgbtn_state_t state)
{
    LV_ASSERT_OBJ(obj, MY_CLASS);
    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;

    return imgbtn->img_src_right[state];
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_imgbtn_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;

    /* 初始化结构体 */
    lv_memset_00(imgbtn->img_src_mid, sizeof(imgbtn->img_src_mid));
    lv_memset_00(imgbtn->img_src_left, sizeof(imgbtn->img_src_left));
    lv_memset_00(imgbtn->img_src_right, sizeof(imgbtn->img_src_right));
    imgbtn->act_cf = LV_IMG_CF_UNKNOWN;

    /* 关键修改：创建三个内部 img 对象，用于承载你的 lv_img_set_src 逻辑 */
    // 注意：需要在 lv_imgbtn.h 的结构体中添加这三个成员
    imgbtn->img_obj_left = lv_img_create(obj);
    imgbtn->img_obj_mid  = lv_img_create(obj);
    imgbtn->img_obj_right = lv_img_create(obj);

    /* 禁止这些子对象响应输入，且默认不显示（由 imgbtn 控制绘制） */
    lv_obj_add_flag(imgbtn->img_obj_left, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(imgbtn->img_obj_mid, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(imgbtn->img_obj_right, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_HIDDEN);
}

static void lv_imgbtn_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_res_t res = lv_obj_event_base(&lv_imgbtn_class, e);
    if(res != LV_RES_OK) return;

    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);
    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;
    lv_imgbtn_state_t state  = suggest_state(obj, get_state(obj));
    printf("line %d %d img_src_mid %s obj 0x%x", __LINE__, state, imgbtn->img_src_mid[state], obj);
    if(code == LV_EVENT_PRESSED || code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) {
        refr_img(obj);
    }
    else if(code == LV_EVENT_DRAW_MAIN) {
        draw_main(e);
    }
    else if(code == LV_EVENT_COVER_CHECK) {
        lv_cover_check_info_t * info = lv_event_get_param(e);
        if(info->res != LV_COVER_RES_MASKED) info->res = LV_COVER_RES_NOT_COVER;
    }
    else if(code == LV_EVENT_GET_SELF_SIZE) {
        lv_point_t * p = lv_event_get_self_size_info(e);
        lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;
        lv_imgbtn_state_t state  = suggest_state(obj, get_state(obj));
        if(imgbtn->img_src_left[state] == NULL &&
           imgbtn->img_src_mid[state] != NULL &&
           imgbtn->img_src_right[state] == NULL) {
            lv_img_header_t header;
            printf("line %d %d img_src_mid %s", __LINE__, state, imgbtn->img_src_mid[state]);
            lv_img_decoder_get_info(imgbtn->img_src_mid[state], &header);
            printf("line %d %d img_src_mid %s", __LINE__, state, imgbtn->img_src_mid[state]);
            p->x = LV_MAX(p->x, header.w);
        }
    }
    /*Sent when the widget is checked due to LV_OBJ_FLAG_CHECKABLE */
    else if(code == LV_EVENT_VALUE_CHANGED) {
        if(lv_obj_has_state(obj, LV_STATE_CHECKED)) {
            lv_imgbtn_set_state(obj, LV_IMGBTN_STATE_CHECKED_RELEASED);
        }
        else {
            lv_imgbtn_set_state(obj, LV_IMGBTN_STATE_RELEASED);
        }
    }
}

static void draw_main(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;
    lv_draw_ctx_t * draw_ctx = lv_event_get_draw_ctx(e);
    
    /* 从子 img 对象中获取已经过 lv_img_set_src 处理后的 src (可能是 dsc) */
    lv_img_t * img_l = (lv_img_t *)imgbtn->img_obj_left;
    lv_img_t * img_m = (lv_img_t *)imgbtn->img_obj_mid;
    lv_img_t * img_r = (lv_img_t *)imgbtn->img_obj_right;

    lv_area_t coords;
    lv_area_copy(&coords, &obj->coords);

    lv_draw_img_dsc_t img_dsc;
    lv_draw_img_dsc_init(&img_dsc);
    lv_obj_init_draw_img_dsc(obj, LV_PART_MAIN, &img_dsc);

    lv_coord_t left_w = 0;
    lv_coord_t right_w = 0;

    /* 绘制左侧 */
    if(img_l->src) {
        left_w = img_l->w;
        lv_area_t area_l = {coords.x1, coords.y1, coords.x1 + img_l->w - 1, coords.y1 + img_l->h - 1};
        lv_draw_img(draw_ctx, &img_dsc, &area_l, img_l->src);
    }

    /* 绘制右侧 */
    if(img_r->src) {
        right_w = img_r->w;
        lv_area_t area_r = {coords.x2 - img_r->w + 1, coords.y1, coords.x2, coords.y1 + img_r->h - 1};
        lv_draw_img(draw_ctx, &img_dsc, &area_r, img_r->src);
    }

    /* 绘制中间（平铺逻辑保持，但 src 使用 img_m->src） */
    if(img_m->src) {
        lv_area_t mid_area = {coords.x1 + left_w, coords.y1, coords.x2 - right_w, coords.y1 + img_m->h - 1};
        
        const lv_area_t * clip_ori = draw_ctx->clip_area;
        lv_area_t clip_new;
        if(_lv_area_intersect(&clip_new, &mid_area, clip_ori)) {
            draw_ctx->clip_area = &clip_new;
            lv_area_t part_area = {mid_area.x1, mid_area.y1, mid_area.x1 + img_m->w - 1, mid_area.y1 + img_m->h - 1};
            
            while(part_area.x1 <= mid_area.x2) {
                lv_draw_img(draw_ctx, &img_dsc, &part_area, img_m->src);
                part_area.x1 += img_m->w;
                part_area.x2 += img_m->w;
            }
            draw_ctx->clip_area = clip_ori;
        }
    }
}

static void refr_img(lv_obj_t * obj)
{
    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;
    lv_imgbtn_state_t state = suggest_state(obj, get_state(obj));

    /* 使用你修改后的 lv_img_set_src，这会触发 alloc_res_dsc 等资源操作 */
    printf("LINE %d state %d imgbtn->img_src_left[state] %s, imgbtn->img_src_mid[state] %s, imgbtn->img_src_right[state] %s\n", \
           __LINE__, state, imgbtn->img_src_left[state], imgbtn->img_src_mid[state], imgbtn->img_src_right[state]);
    if(imgbtn->img_src_left[state]) {
        lv_img_set_src(imgbtn->img_obj_left, imgbtn->img_src_left[state]);
    }
    if(imgbtn->img_src_mid[state]) {
        lv_img_set_src(imgbtn->img_obj_mid, imgbtn->img_src_mid[state]);
    }
    if(imgbtn->img_src_right[state]) {
        lv_img_set_src(imgbtn->img_obj_right, imgbtn->img_src_right[state]);
    }

    /* 刷新自身大小（以中间图片的高度为准） */
    lv_img_t * img_mid_data = (lv_img_t *)imgbtn->img_obj_mid;
    if(img_mid_data->src) {
        imgbtn->act_cf = img_mid_data->cf;
        lv_obj_set_height(obj, img_mid_data->h);
    }

    lv_obj_invalidate(obj);
    printf("LINE %d state %d imgbtn->img_src_left[state] %s, imgbtn->img_src_mid[state] %s, imgbtn->img_src_right[state] %s\n", \
           __LINE__, state, imgbtn->img_src_left[state], imgbtn->img_src_mid[state], imgbtn->img_src_right[state]);
}

/**
 * If `src` is not defined for the current state try to get a state which is related to the current but has `src`.
 * E.g. if the PRESSED src is not set but the RELEASED does, use the RELEASED.
 * @param imgbtn pointer to an image button
 * @param state the state to convert
 * @return the suggested state
 */
static lv_imgbtn_state_t suggest_state(lv_obj_t * obj, lv_imgbtn_state_t state)
{
    lv_imgbtn_t * imgbtn = (lv_imgbtn_t *)obj;
    if(imgbtn->img_src_mid[state] == NULL) {
        switch(state) {
            case LV_IMGBTN_STATE_PRESSED:
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_RELEASED]) return LV_IMGBTN_STATE_RELEASED;
                break;
            case LV_IMGBTN_STATE_CHECKED_RELEASED:
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_RELEASED]) return LV_IMGBTN_STATE_RELEASED;
                break;
            case LV_IMGBTN_STATE_CHECKED_PRESSED:
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_CHECKED_RELEASED]) return LV_IMGBTN_STATE_CHECKED_RELEASED;
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_PRESSED]) return LV_IMGBTN_STATE_PRESSED;
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_RELEASED]) return LV_IMGBTN_STATE_RELEASED;
                break;
            case LV_IMGBTN_STATE_DISABLED:
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_RELEASED]) return LV_IMGBTN_STATE_RELEASED;
                break;
            case LV_IMGBTN_STATE_CHECKED_DISABLED:
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_CHECKED_RELEASED]) return LV_IMGBTN_STATE_CHECKED_RELEASED;
                if(imgbtn->img_src_mid[LV_IMGBTN_STATE_RELEASED]) return LV_IMGBTN_STATE_RELEASED;
                break;
            default:
                break;
        }
    }

    return state;
}

lv_imgbtn_state_t get_state(const lv_obj_t * imgbtn)
{
    LV_ASSERT_OBJ(imgbtn, MY_CLASS);

    lv_state_t obj_state = lv_obj_get_state(imgbtn);

    if(obj_state & LV_STATE_DISABLED) {
        if(obj_state & LV_STATE_CHECKED) return LV_IMGBTN_STATE_CHECKED_DISABLED;
        else return LV_IMGBTN_STATE_DISABLED;
    }

    if(obj_state & LV_STATE_CHECKED) {
        if(obj_state & LV_STATE_PRESSED) return LV_IMGBTN_STATE_CHECKED_PRESSED;
        else return LV_IMGBTN_STATE_CHECKED_RELEASED;
    }
    else {
        if(obj_state & LV_STATE_PRESSED) return LV_IMGBTN_STATE_PRESSED;
        else return LV_IMGBTN_STATE_RELEASED;
    }
}

#endif
