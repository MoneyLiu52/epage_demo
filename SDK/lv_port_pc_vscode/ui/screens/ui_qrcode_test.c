#include "../ui.h"
#include "gpu_port.h"
#include "football.h"
#include "../../lvgl/src/extra/libs/jlparse/lv_jlparse.h"
#include "../../ui/ui_get_res.h"


#define QR_DEBUG      printf

#define QR_URL        "https://www.zh-jieli.com/"   

lv_obj_t * ui_page_qrcode_init(void)
{
    QR_DEBUG("ui_page_qrcode_init\n");
    qrcode_page = lv_obj_create(NULL);
    lv_obj_clear_flag(qrcode_page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(qrcode_page, lv_color_hex(0x0000ff), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(qrcode_page, LV_OPA_100, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_size(qrcode_page, 320, 385);

    lv_label_t * label = lv_label_create(qrcode_page);
    lv_label_set_text(label, "Scan QR Code");
    lv_obj_set_style_text_color(label , lv_color_hex(0x000000), 0);
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 10);
    int width = 170; //二维码大小
    lv_obj_t * qrcode = lv_qrcode_create(qrcode_page,width, lv_color_hex(0x000000), lv_color_hex(0xFFFFFF));
    lv_qrcode_update(qrcode, QR_URL, strlen(QR_URL));
    lv_obj_align(qrcode, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_size(qrcode, width, width);


    lv_obj_set_style_border_side(qrcode, 8, 0);  // 边框宽度2px
    lv_obj_set_style_border_color(qrcode, lv_color_hex(0xFFFFFF), 0);  // 蓝色边框

    return qrcode_page;
}
