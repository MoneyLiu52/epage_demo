#include "../ui.h"
#include "gpu_port.h"
#include "football.h"
#include "../../lvgl/src/extra/libs/jlparse/lv_jlparse.h"
#include "../../ui/ui_get_res.h"


#define  FOOTBALL_DEBUG       //printf

struct usr_football {
    struct football_param football;
    float x_diff; // x方向偏移
    float y_diff; // y方向偏移
};

extern int debug_falg;

// const char football_image[][10] ={
static const char *football_image[] = {
    "0x000001",
    "0x000002",
    "0x000003",
    "0x000004",
    "0x000005",
    "0x000006",
    "0x000007",
    "0x000008",
    "0x000009",
    "0x00000A",
    "0x00000B",
    "0x00000C",
};



static struct usr_football *fball = NULL;

static void obj3d_football_event_cb(lv_event_t * e){
  lv_event_code_t code = lv_event_get_code(e);

  if(code == LV_EVENT_DRAW_MAIN_BEGIN) {
    extern void * get_ctx_pTaskHead(void * p);
    lv_draw_ctx_t * ctx = lv_event_get_draw_ctx(e);
    void * masterhead = get_ctx_pTaskHead(ctx);
    LV_ASSERT_NULL(masterhead);
    
    
    fball->football.head = masterhead;

    fball->x_diff = 2.5;
    fball->y_diff = 2.1;

    fball->football.mask_en = 0;
    fball->football.task_id = 1;
    football_draw(&(fball->football), fball->x_diff, fball->y_diff);

  } else if(code == LV_EVENT_DELETE) {
    // 等待GPU空闲
    extern OS_SEM lv_gpu_sem;
    os_sem_pend(&lv_gpu_sem, 0);
    os_sem_post(&lv_gpu_sem);
  }
}

lv_obj_t * ui_page_football_init(void)
{
    if(fball == NULL) {
        fball = (struct usr_football *)lv_mem_alloc(sizeof(struct usr_football));
        lv_memset_00(fball, sizeof(struct usr_football));
    }
    football_page = lv_obj_create(NULL);
    lv_obj_clear_flag(football_page, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    lv_obj_remove_style_all(football_page);
    lv_obj_set_style_bg_opa(football_page, LV_OPA_TRANSP, 0);
    lv_obj_set_size(football_page, 320, 385);

    fball->football.image_num = sizeof(football_image) / sizeof(char *);
    if(fball->football.image == NULL){
        fball->football.image = (struct ui_image_attrs *)lv_mem_alloc(sizeof(struct ui_image_attrs) * fball->football.image_num);
    }
    for(int i = 0; i < fball->football.image_num; i++) {
        lv_football_get_res_by_id(football_image[i] , &(fball->football.image[i]));
        FOOTBALL_DEBUG("fball->football.image[i].width = %d ,\n\tfball->football.image[i].height:%d\n",fball->football.image[i].width , fball->football.image[i].height);
    }
    struct rect win_rect;
    jlgpu_get_win_rect(&win_rect);
    FOOTBALL_DEBUG("win_rect.left:%d ,\n\twin_rect.top:%d ,\n\twin_rect.width:%d ,\n\twin_rect.height:%d\n", win_rect.left, win_rect.top, win_rect.width, win_rect.height);
    FOOTBALL_DEBUG("fball->football.image_num:%d ,\n\tfball->football.image[0].width = %d ,\n\tfball->football.image[0].height:%d\n", fball->football.image_num, fball->football.image[0].width , fball->football.image[0].height);
    football_init(fball->football.image[0].width , fball->football.image[0].height , 1.1f, 4.0f, win_rect.left, win_rect.top, win_rect.width, win_rect.height);
    lv_obj_add_event_cb(football_page, obj3d_football_event_cb, LV_EVENT_ALL, NULL);
    return football_page;
}



void ui_football_page_update(void)
{
    lv_disp_load_scr(football_page);
}


void ui_football_page_deinit(void)
{
    football_uinit();
    lv_mem_free(fball->football.image);
    lv_mem_free(fball);
    fball->football.image = NULL;
    fball = NULL;
}
