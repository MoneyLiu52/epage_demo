/**
 * @file lv_jlresenc.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "jlres.h"
#if LV_USE_jlres
#include "app_config.h" //新增：引入LV_RES_IN_MODE_PARTITION宏(lv_res存放分区开关)

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS    &lv_jlres_class

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_jlres_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_jlres_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void next_frame_task_cb(lv_timer_t * t);


/**********************
 *  STATIC VARIABLES
 **********************/
const lv_obj_class_t lv_jlres_class = {
    .constructor_cb = lv_jlres_constructor,
    .destructor_cb = lv_jlres_destructor,
    .instance_size = sizeof(lv_jlres_t),
    .base_class = &lv_img_class
};

/**********************
 *      MACROS
 **********************/
extern int get_res_width(void *p);
extern int get_res_height(void *p);
extern void * get_res_buf(void *p);
extern int get_res_has_next_frame(void *p);
extern int resming_get_frameCount(void *ap);
extern void resmig_close(void *ap);
extern void * resmig_open(char *name, int window_id, void *arg);

extern void resmig_set_repeat(void *ap, int repeat);
extern void resmig_reset(void *ap);


// static void gpu_port_demo_create_jlimg_task(struct img_info_jl *imgjl)
// {

//     //获取文件的flash table
//     struct flash_file_info file_info;
//     // 获取总文件表
//     ui_res_flash_info_get(&file_info, imgjl->path, "res", true);
//     jlgpu_task_texture_param_init(0, 0);
//     //获取图片信息
//     // 通过ID去获取image信息
//     int err = jlui_res_get_image_info(0, (imgjl->image_id & 0xffff), fp, &task_param.image, &task_param.info);
//     if (err) {
//         ASSERT(0);
//     }
//     printf("<%s>--------format:%d, offset:0x%x\n", __func__, task_param.image.format, task_param.image.offset);

//     if ((task_param.image.format == PIXEL_FMT_AL88)
//         || (task_param.image.format == PIXEL_FMT_AL44)
//         || (task_param.image.format == PIXEL_FMT_AL22)
//         || (task_param.image.format == PIXEL_FMT_L8)
//         || (task_param.image.format == PIXEL_FMT_L4)
//         || (task_param.image.format == PIXEL_FMT_L2)
//         || (task_param.image.format == PIXEL_FMT_L1)
//         || (task_param.image.format == PIXEL_FMT_A8)
//         || (task_param.image.format == PIXEL_FMT_A4)
//         || (task_param.image.format == PIXEL_FMT_A2)
//         || (task_param.image.format == PIXEL_FMT_A1)
//        ) {
//         int tab_size = get_clut_format_tabsize(task_param.image.format, task_param.image.clut_format);
//         task_param.image.offset += tab_size;
//         task_param.image.len -= tab_size;
//     }

//     // 通过image获取当前图片的info
//     ui_res_get_image_flash_info(&task_param.info, &file_info, &task_param.image);

//     printf("<%s>--------format:%d, offset:0x%x\n", __func__, task_param.image.format, task_param.info.offset);

//     printf("<%s>--------size:%d * %d\n", __func__, task_param.image.width, task_param.image.height);

//     task_param.draw.width = task_param.image.width;
//     task_param.draw.height = task_param.image.height;
//     task_param.draw.left = imgjl->left;
//     task_param.draw.top = imgjl->top;
//     jlgpu_get_win_rect(&task_param.area);	// 限制区域是整个GPU窗口区域

//     if (task_param.image.format == PIXEL_FMT_JPEG) {
//         //暂未处理
//     } else {
//         task_param.format = res_format_to_gpu(task_param.image.format);
//         task_param.task_type = GPU_TASK_IMAGE;
//     }

//     task_param.clut_format = task_param.image.clut_format;
//     task_param.has_clut = task_param.image.has_clut;
//     task_param.texture.data = (u8 *)task_param.info.offset;
//     task_param.texture.mmu_tab_base = (u8 *)task_param.info.tab;

//     printf("<%s>--------format:%d, offset:0x%08x\n", __func__, task_param.image.format, (u32)task_param.texture.data);
//     //配置图片旋转参数
//     if (imgjl->rotate_en) {
//         task_param.rotate_en = 1;
//         task_param.texture.tran.rotate_cx = imgjl->rotate_cx;	//图片旋转中心(这里的坐标是相对于图片而不是相对于屏幕)
//         task_param.texture.tran.rotate_cy = imgjl->rotate_cy;
//         task_param.texture.tran.rotate_dx = imgjl->rotate_dx;	//旋转之后中心点的坐标
//         task_param.texture.tran.rotate_dy = imgjl->rotate_dy;
//         task_param.texture.tran.rotate_angle = imgjl->rotate_angle;
//     }

//     //配置图片缩放参数
//     if (imgjl->scale_en) {
//         task_param.scale_en = 1;
//         task_param.texture.tran.ratio_w = imgjl->ratio_w;		//宽的缩放倍数
//         task_param.texture.tran.ratio_h = imgjl->ratio_h;		//高的缩放倍数
//     }

//     jlgpu_create_task(__this->gpu_task_head, &task_param);

//     if (fp) {
//         res_fclose(fp);
//     }
// }

static void dump_rle_info(rle_info_t* p_rle) {
    // printf("===== RLE info dump =====\n");
    // printf("width:    %u\n", p_rle->width);
    // printf("height:   %u\n", p_rle->height);
    // printf("format:   %u\n", p_rle->format);
    // printf("block:    %u\n", p_rle->block);
    // printf("lut_format: %u\n", p_rle->lut_format);
    // printf("nop:      %u\n", p_rle->nop);
    // printf("stride:   %u\n", p_rle->stride);
    // printf("lut_addr: 0x%X\n", p_rle->lut_addr); // 地址仍用十六进制更直观
    // printf("lut_len:  %u\n", p_rle->lut_len);
    // printf("addr:     0x%X\n", p_rle->addr);
    // printf("len:      %u\n", p_rle->len);
    // printf("=========================\n");
}

static int lv_cf_to_gpu_format(int lv_format) {
    if (lv_format >= LV_IMG_CF_INDEXED_1BIT && lv_format <= LV_IMG_CF_INDEXED_8BIT) {
        return GPU_FORMAT_L1 - (lv_format - LV_IMG_CF_INDEXED_1BIT);
    }
    if (lv_format >= LV_IMG_CF_ALPHA_1BIT && lv_format <= LV_IMG_CF_ALPHA_8BIT) {
        return GPU_FORMAT_A1 - (lv_format - LV_IMG_CF_ALPHA_1BIT);
    }
    return GPU_FORMAT_ARGB8565;
}

//移植自internal 45f7cba0(代码整理规范): RLE资源格式跨版本兼容
/*
 * rle_info.format 字段在不同版本打包工具中的编号不一致：
 *   顺序编号(jlres.h的rle_info枚举): 6=AL88 7=AL44 8=L8 9=A8
 *   旧注释编号:                      8=AL88 9=AL44 10=L8 11=A8
 *   GPU编号(jlgpu_driver.h):          0x08=AL88 0x10=AL44 0x11=AL22 0x12=L8 ... 0x19=A1
 * 其中 0~5(ARGB8888~RGB565) 三种编号一致。其余值结合 stride(每行字节数)与
 * lut_len(颜色表字节数)推断实际格式，统一换算为 GPU_format_t 后返回，
 * 供 main_gpu.c 的 JLGPU_JLBUILDER 分支直接作为 GPU 纹理格式使用。
 * 无法识别时返回 -1。
 */
static int rle_format_to_gpu(rle_info_t *rle_head) {
    uint32_t width = rle_head->width;
    uint32_t stride = rle_head->stride;
    uint32_t lut_len = rle_head->lut_len;

    switch (rle_head->format) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return rle_head->format;        // ARGB8888/ARGB8565/ARGB1555/ARGB4444/RGB888/RGB565
    case 6:
        return GPU_FORMAT_AL88;         // 顺序编号
    case 7:
        return GPU_FORMAT_AL44;         // 顺序编号
    case 8:                             // 顺序编号=L8(8bpp)，GPU/旧注释编号=AL88(16bpp)
        if (width && stride >= width * 2) {
            return GPU_FORMAT_AL88;
        }
        return GPU_FORMAT_L8;
    case 9:                             // 顺序编号=A8(无颜色表)，旧注释编号=AL44(带16项颜色表)
        if (lut_len) {
            return GPU_FORMAT_AL44;
        }
        return GPU_FORMAT_A8;
    case 10:
        return GPU_FORMAT_L8;           // 旧注释编号
    case 11:
        return GPU_FORMAT_A8;           // 旧注释编号
    case 0x10:
        return GPU_FORMAT_AL44;
    case 0x11:
        return GPU_FORMAT_AL22;
    case 0x12:
        return GPU_FORMAT_L8;
    case 0x13:
        return GPU_FORMAT_L4;
    case 0x14:
        return GPU_FORMAT_L2;
    case 0x15:
        return GPU_FORMAT_L1;
    case 0x16:
        return GPU_FORMAT_A8;
    case 0x17:
        return GPU_FORMAT_A4;
    case 0x18:
        return GPU_FORMAT_A2;
    case 0x19:
        return GPU_FORMAT_A1;
    default:
        return -1;
    }
}

static int is_jieli_gui_builder(const uint8_t * raw_data, size_t len) {
    const uint8_t test[] = {0x4a,0x4c,0x08,0x00};
    return !memcmp(test, raw_data, sizeof(test));
}

static int is_png(const uint8_t * raw_data, size_t len) {
    const uint8_t test[] = {0x89,0x50,0x4e,0x47, 0x0d, 0x0a, 0x1a, 0x0a};
    printf("is_png check");
    put_buf(raw_data, 10);
    return !memcmp(test, raw_data, sizeof(test));
}


static int is_jpg(const uint8_t * raw_data, size_t len)
{
    const uint8_t jpg_signature[] = {0xFF, 0xD8, 0xFF,  0xE0,  0x00,  0x10, 0x4A,  0x46, 0x49, 0x46};
    if(len < sizeof(jpg_signature)) return false;
    return memcmp(jpg_signature, raw_data, sizeof(jpg_signature)) == 0;
}

static int is_ru(const uint8_t * raw_data, size_t len)
{
    const uint8_t ru_signature[] = {0x52, 0x55};
    if(len < sizeof(ru_signature)) return false;
    return memcmp(ru_signature, raw_data, sizeof(ru_signature)) == 0;
}


lv_res_t lv_jlres_decoder_built_in_info(lv_img_decoder_t * decoder, const void * src, lv_img_header_t * header)
{
    LV_UNUSED(decoder); /*Unused*/

    // printf("lv_jlres_decoder_built_in_info");

    lv_img_src_t src_type = lv_img_src_get_type(src);
    // printf("%d", src_type);
    if(src_type != LV_IMG_SRC_FILE) return LV_RES_INV;
    printf("%s %d %s\n", __func__, __LINE__, src);
    UI_RESFILE *fp = res_fopen(src, "r");   // add1
    if (!fp) {
        printf("%s fp is null", __func__);
        return LV_RES_INV;
    }
    
    res_fseek(fp, 0, SEEK_SET);
    uint8_t head[64] = {0};
    size_t headlen = res_fread(fp, head, sizeof(head)-1);
    size_t filelen = res_flen(fp);
    res_fseek(fp, 0, SEEK_SET);

    
    //  校验文件头
    if(is_jpg(head, headlen)) {
        printf("%s %d",__func__,__LINE__);

        _jl_jpg_t * jpg = lv_mem_alloc(sizeof(_jl_jpg_t));  //add2
        LV_ASSERT_NULL(jpg);
        memset(jpg, 0, sizeof(_jl_jpg_t));

#if LV_RES_IN_MODE_PARTITION //新增：lv_res迁移MODE分区后，res_nor_mode路径同样走flash MMU tab(与原virfat路径同待遇)
        void * usr_mmu = strstr(src, "virfat_flash") ? (void *)1 : (strstr(src, "res_nor_mode") ? (void *)1 : (void *)0);
#else
        void * usr_mmu = strstr(src, "virfat_flash"); //如果是little，usr_mmu置为1 true置为false
#endif
        if(usr_mmu){
            ui_res_flash_info_get(&jpg->ff, src, "res", true);  //add3
        } else {
            jpg->ff.offset = lv_mem_alloc(filelen); //add3
            jpg->ff.last_tab_data_len = filelen;
            if(jpg->ff.offset == NULL) {
                res_fclose(fp);
                lv_mem_free(jpg);
                return LV_RES_INV;
            }
            res_fread(fp, jpg->ff.offset, jpg->ff.last_tab_data_len);
        }

        jpg->opj = jpeg_malloc(sizeof(jdec_opj));  //add4
        LV_ASSERT_NULL(jpg->opj);
        memset(jpg->opj, 0, sizeof(jdec_opj));

        jpg->opj->device = &jpg->ff;

        extern int jpeg_module_opj_init(void *priv);
        int ret = jpeg_module_opj_init(jpg->opj);
        if (ret) {

            jljpeg_decode_release(jpg->opj, 0);
            ui_res_flash_info_free(jpg->opj->device, "res");
            jpeg_free(jpg->opj);
            jpg->opj = NULL;
            res_fclose(fp);
            lv_mem_free(jpg);

            return LV_RES_INV;
        }

        // 更新信息
        header->cf = JLGPU_JPG;
        header->w = jpg->opj->width;
        header->h = jpg->opj->height;

        // 释放
        jljpeg_decode_release(jpg->opj, 0);
        ui_res_flash_info_free(jpg->opj->device, "res");
        jpeg_free(jpg->opj);
        jpg->opj = NULL;
        res_fclose(fp);
        lv_mem_free(jpg);

        return LV_RES_OK;     
    } else if(is_ru(head, headlen)) {
        struct image_file image = {0};

        int id = 1;; // 

        jlui_res_get_image_info(0, id, fp, &image, NULL);

        // 更新信息
        header->cf = JLGPU_RU;
        header->w = image.width;
        header->h = image.height;
        printf("i %d %d", header->w, header->h);

        // 释放
        res_fclose(fp);
        return LV_RES_OK;     
    } else if (is_jieli_gui_builder(head, headlen)) {
        jieli_builder_head_t *jl_head = (jieli_builder_head_t*)head;

        header->cf = JLGPU_JLBUILDER;
        header->w = jl_head->lv_dsc.header.w;
        header->h = jl_head->lv_dsc.header.h;
        res_fclose(fp);
        return LV_RES_OK;
    } else {
        res_fclose(fp); 
        return LV_RES_INV;   
    }
}

lv_res_t lv_jlres_decoder_built_in_open(lv_img_decoder_t * decoder, lv_img_decoder_dsc_t * dsc)
{
    /*Open the file if it's a file*/
    if(dsc->src_type != LV_IMG_SRC_FILE)  return LV_RES_INV; 
    printf("%s %d %s\n", __func__, __LINE__, dsc->src);
    UI_RESFILE *fp = res_fopen(dsc->src, "r");   // add1
    if (!fp) {
        printf("%s fp is null", __func__);
        return LV_RES_INV;
    }
    
    res_fseek(fp, 0, SEEK_SET);
    uint8_t head[64] = {0};
    size_t headlen = res_fread(fp, head, sizeof(head)-1);
    size_t filelen = res_flen(fp);
    res_fseek(fp, 0, SEEK_SET);

    // 这里需要增加cache的情况直接解压
    
    //  校验文件头
    if(is_jpg(head, headlen)) {

printf("%s %d",__func__,__LINE__);
        _jl_jpg_t * jpg = lv_mem_alloc(sizeof(_jl_jpg_t));  //add2
        LV_ASSERT_NULL(jpg);
        memset(jpg, 0, sizeof(_jl_jpg_t));

        void * usr_mmu = strstr(dsc->src, "virfat_flash"); //如果是little，usr_mmu置为1 true置为false

        usr_mmu = 0;
        if(usr_mmu){
            ui_res_flash_info_get(&jpg->ff, dsc->src, "res", true);  //add3
        } else {
            jpg->ff.offset = lv_mem_alloc(filelen); //add3
            jpg->ff.last_tab_data_len = filelen;
            if(jpg->ff.offset == NULL) {
                res_fclose(fp);
                lv_mem_free(jpg);
                return LV_RES_INV;
            }
            res_fread(fp, jpg->ff.offset, jpg->ff.last_tab_data_len);
        }

        jpg->opj = jpeg_malloc(sizeof(jdec_opj));  //add4
        LV_ASSERT_NULL(jpg->opj);
        memset(jpg->opj, 0, sizeof(jdec_opj));

        jpg->opj->device = &jpg->ff;

        extern int jpeg_module_opj_init(void *priv);
        int ret = jpeg_module_opj_init(jpg->opj);
        if (ret) {

            jljpeg_decode_release(jpg->opj, 0);
            ui_res_flash_info_free(jpg->opj->device, "res");
            jpeg_free(jpg->opj);
            jpg->opj = NULL;
            res_fclose(fp);
            lv_mem_free(jpg);

            return LV_RES_INV;
        }

        // 更新信息
        dsc->header.cf = JLGPU_JPG;
        dsc->header.w = jpg->opj->width;
        dsc->header.h = jpg->opj->height;
        dsc->img_data = jpg;

        printf("%d %d", dsc->header.w, dsc->header.h);

        // dsc->img_data_size = 0;

        // 释放
        // jljpeg_decode_release(jpg->opj, 0);
        // ui_res_flash_info_free(jpg->opj->device, "res");
        // jpeg_free(jpg->opj);
        // jpg->opj = NULL;
        res_fclose(fp);
        // lv_mem_free(jpg);

        return LV_RES_OK;     
    } else if(is_ru(head, headlen)) {

        
        
        // 解码端：mmu判断同上
        // 先分离 src 与 id
        // opencache(src)拿到总tab，然后id定位 //nor
        // opencache(src) +frame 拷贝到ram  传到总tab表  //sd卡  //这个要评估，暂时不做

        // 释放时需要等GPU空闲

        _jl_ru_t * ru = lv_mem_alloc(sizeof(_jl_ru_t));  //add2
        lv_memset_00(ru, sizeof(_jl_ru_t));

#if LV_RES_IN_MODE_PARTITION //新增：lv_res迁移MODE分区后，res_nor_mode路径同样走flash MMU tab(RU动画逐帧定位依赖tab，不可整读RAM)
        void * usr_mmu = strstr(dsc->src, "virfat_flash") ? (void *)1 : (strstr(dsc->src, "res_nor_mode") ? (void *)1 : (void *)0);
#else
        void * usr_mmu = strstr(dsc->src, "virfat_flash"); //如果是little，usr_mmu置为1 true置为false
#endif
        if(usr_mmu){
            ui_res_flash_info_get(&ru->ff, dsc->src, "res", true);  //add3
            // int id = 1;; // 
            jlui_res_get_image_info(0, dsc->frame_id==0?1:dsc->frame_id, fp, &ru->image, NULL);
        } else {
            // TODO
            jlui_res_get_image_info(0, dsc->frame_id==0?1:dsc->frame_id, fp, &ru->image, NULL);
            ru->ff.offset = lv_mem_alloc(ru->image.len); //add3
            ru->ff.last_tab_data_len = ru->image.len;
            res_fseek(fp, ru->image.offset, SEEK_SET);
            res_fread(fp, ru->ff.offset, ru->ff.last_tab_data_len);
            ru->image.offset = 0;

        }

        // 更新信息
        dsc->header.cf = JLGPU_RU;
        dsc->header.w = ru->image.width; //不知道大小，建议从ru获取
        dsc->header.h = ru->image.height;
        dsc->img_data = ru;



        // 更新信息
        // header->cf = JLGPU_JPG;
        // header->w = image.width;
        // header->h = image.height;

        // 释放
        res_fclose(fp);
        return LV_RES_OK;     
    } else if (is_jieli_gui_builder(head, headlen)) {
        jl_head_img_data_t* img_data = lv_mem_alloc(sizeof(jl_head_img_data_t));
        ASSERT(img_data);
        lv_memset_00(img_data, sizeof(jl_head_img_data_t));
        jieli_builder_head_t* head_bin = (jieli_builder_head_t*)head;
        
        img_data->image.strpic_mode = 0; //no data reflect
        img_data->image.data_crc = head_bin->jl_bin_header.jl_header.res_crc;
        img_data->image.width = head_bin->lv_dsc.header.w;
        img_data->image.height = head_bin->lv_dsc.header.h;
        img_data->image.unzipOffset = 0;
        img_data->image.unzipLen = 0;
        // typedef enum {
        //     ENCODE_NONE = 0,              // 0: 不压缩，原始数据
        //     ENCODE_RLE_BLOCK_64x1,        // 1: RLE压缩，64x1块大小
        //     ENCODE_RLE_BLOCK_8x8,         // 2: RLE压缩，8x8块大小
        //     ENCODE_RLE_BLOCK_256x1,       // 3: RLE压缩，256x1块大小
        //     ENCODE_RLE_BLOCK_16x16,       // 4: RLE压缩，16x16块大小
        //     ENCODE_RAW_BLOCK_64x1,        // 5: 原始数据，64x1块存储
        //     ENCODE_RAW_BLOCK_8x8,         // 6: 原始数据，8x8块存储
        //     ENCODE_RAW_BLOCK_256x1,       // 7: 原始数据，256x1块存储
        //     ENCODE_RAW_BLOCK_16x16,       // 8: 原始数据，16x16块存储
        //     ENCODE_ETC2,                  // 9: ETC2纹理压缩格式
        //     ENCODE_LZW                    // 10: LZW通用数据压缩格式
        // } EncodeType;
        switch (head_bin->jl_bin_header.jl_header.res_compress) {
            case COMPRESS_TYPE_BIN:
                // printf("COMPRESS_TYPE_BIN");
                img_data->image.compress = 0;
                // if (head_bin->lv_dsc.header.cf <= LV_IMG_CF_RGB565A8) {
                //     dsc->header.cf = head_bin->lv_dsc.header.cf;
                // }
                img_data->image.format = lv_cf_to_gpu_format(head_bin->lv_dsc.header.cf);
                img_data->image.offset = sizeof(jieli_builder_head_t);
                img_data->image.len = head_bin->lv_dsc.data_size;

                if (img_data->image.format >= GPU_FORMAT_L8 && img_data->image.format <= GPU_FORMAT_L1) {
                    img_data->image.has_clut = CLUT_TAB_FROM_FLASH;///CLUT_TAB_FROM_RAM;
                    // uint32_t palette_size = 1 << lv_img_cf_get_px_size(head_bin->lv_dsc.header.cf);
                    if ((head_bin->jl_bin_header.jl_header.nop.image.block != 0xff)) { //  ? 0 : 1;
                        img_data->image.compress = head_bin->jl_bin_header.jl_header.nop.image.block + 4;
                        // img_data->image.strpic_mode = 1; // adr = 1
                    }
                    img_data->image.clut_format = GPU_CLUT_FORMAT_ARGB8888;//LV_COLOR_DEPTH == 16 ? 3 : 0; //默认色表格式ARGB8888
                    img_data->image.offset += gpu_format_to_lut_size(img_data->image.format, img_data->image.clut_format); //palette_size * 4; //256 * LV_COLOR_DEPTH / 8;
                    img_data->image.len -= gpu_format_to_lut_size(img_data->image.format, img_data->image.clut_format); // palette_size * 4; //256 * LV_COLOR_DEPTH / 8;
                }

                break;

            case COMPRESS_TYPE_RLE:
                rle_info_t* rle_head = (rle_info_t*)(head + sizeof(jieli_builder_head_t));
                // if (rle_head->format == 0x16) {
                //     img_data->image.format = PIXEL_FMT_A8;
                // } else {
                //     img_data->image.format = PIXEL_FMT_ARGB8565;
                // }
#if 0 //移植自internal 45f7cba0: 原直取rle_head->format不做跨版本换算,保留备查
                img_data->image.format = rle_head->format;
#else
                //移植自internal 45f7cba0: 打包工具版本编号不一致,结合stride/lut_len推断
                //实际格式换算为GPU格式(无法识别时打印告警并沿用原值)
                {
                    int gpu_fmt = rle_format_to_gpu(rle_head);
                    if (gpu_fmt < 0) {
                        printf("%s: unknown rle format %d, use raw value\n", __func__, rle_head->format);
                        gpu_fmt = rle_head->format;
                    }
                    img_data->image.format = gpu_fmt;
                }
#endif
                img_data->image.compress = rle_head->block + 1;
                img_data->image.has_clut = rle_head->lut_len ? 1 : 0;
                img_data->image.clut_format = rle_head->lut_format;
                img_data->image.offset = rle_head->addr + sizeof(jieli_builder_head_t);
                img_data->image.len = head_bin->lv_dsc.data_size - sizeof(rle_info_t) - rle_head->lut_len;
                dump_rle_info(rle_head);
                break;

            case COMPRESS_TYPE_ETC2:
                etc_info_t* etc_head = (etc_info_t*)(head + sizeof(jieli_builder_head_t));
                img_data->image.format = etc_head->format;
                img_data->image.compress = 9;
                img_data->image.has_clut = head_bin->jl_bin_header.jl_header.nop.image.has_table;
                img_data->image.clut_format = img_data->image.has_clut ? img_data->image.clut_format : 0;
                img_data->image.offset = sizeof(jieli_builder_head_t) + sizeof(etc_info_t);
                img_data->image.len = head_bin->lv_dsc.data_size - sizeof(etc_info_t);
                break;
                
            default:
                break;
        }
        
        // ui_res_flash_info_get(&(img_data->info), dsc->src, "res", true);
        // struct flash_file_info info = {};
        
        // ui_res_get_image_flash_info(&info, &(img_data->info), &(img_data->image));

        // extern void dump_flash_info(struct flash_file_info* info);
        // dump_flash_info(&info);

#if LV_RES_IN_MODE_PARTITION //新增：lv_res迁移MODE分区后，res_nor_mode路径同样走flash MMU tab(JLBUILDER图片GPU直读依赖tab)
        void * usr_mmu = strstr(dsc->src, "virfat_flash") ? (void *)1 : (strstr(dsc->src, "res_nor_mode") ? (void *)1 : (void *)0);
#else
        void * usr_mmu = strstr(dsc->src, "virfat_flash"); //如果是little，usr_mmu置为1 true置为false
#endif
        if(usr_mmu) {
            ui_res_flash_info_get(&(img_data->info), dsc->src, "res", true);
        } else {
            img_data->info.offset = lv_mem_alloc(img_data->image.len); //add3
            img_data->info.last_tab_data_len = img_data->image.len;
            res_fseek(fp, img_data->image.offset, SEEK_SET);
            res_fread(fp, img_data->info.offset, img_data->info.last_tab_data_len);
            img_data->image.offset = 0;
        }

        dsc->header.cf = JLGPU_JLBUILDER;
        dsc->header.w = head_bin->lv_dsc.header.w;
        dsc->header.h = head_bin->lv_dsc.header.h;
        dsc->img_data = img_data;

        res_fclose(fp);
        return LV_RES_OK;
    } else if (is_png(head, headlen)) {
        printf("png_original_fmt is not support by gpu");

        // PNG_IHDR_Header* png_header = (PNG_IHDR_Header*)head;
        // jl_head_img_data_t* img_data = lv_mem_alloc(sizeof(jl_head_img_data_t));
        // ASSERT(img_data);
        // lv_memset_00(img_data, sizeof(jl_head_img_data_t));

        // img_data->image.strpic_mode = 0; //no data reflect
        // img_data->image.data_crc = png_header->crc;
        // img_data->image.width = png_header->width;
        // img_data->image.height = png_header->height;

        // dsc->header.cf = JLGPU_PNG;
        // dsc->header.w = png_header->width;
        // dsc->header.h = png_header->height;
        // dsc->img_data = img_data;
    }
        
    return LV_RES_INV;   
}




/**
 * Close the pending decoding. Free resources etc.
 * @param decoder pointer to the decoder the function associated with
 * @param dsc pointer to decoder descriptor
 */
void lv_jlres_decoder_built_in_close(lv_img_decoder_t * decoder, lv_img_decoder_dsc_t * dsc)
{
    LV_UNUSED(decoder); /*Unused*/

    // 等待GPU空闲
    extern OS_SEM lv_gpu_sem;
    os_sem_pend(&lv_gpu_sem, 0);
    os_sem_post(&lv_gpu_sem);

    if(dsc->header.cf == JLGPU_JPG) {
        jljpeg_get_decode_hd_clr();
        _jl_jpg_t * jpg = dsc->img_data;
        jljpeg_decode_release(jpg->opj, 0);
        if(jpg->ff.tab) {
            ui_res_flash_info_free(jpg->opj->device, "res");
        } else {
            if(jpg->ff.offset) {
                lv_mem_free(jpg->ff.offset);
                jpg->ff.offset = NULL;
            }
        }
        
        jpeg_free(jpg->opj);
        jpg->opj = NULL;
        // res_fclose(fp);
        lv_mem_free(jpg);
    }

    else if(dsc->header.cf == JLGPU_RU) {
        _jl_ru_t * ru = dsc->img_data;
        if(ru->ff.tab) {
            ui_res_flash_info_free(&ru->ff, "res");
        } else {
            if(ru->ff.offset) {
                lv_mem_free(ru->ff.offset);
                ru->ff.offset = NULL;
            }
        }
        
        lv_mem_free(ru);
    }

    else if (dsc->header.cf == JLGPU_JLBUILDER) {
        jl_head_img_data_t* img_data = dsc->img_data;
        if (img_data->info.tab) {
            ui_res_flash_info_free(&(img_data->info), "res");
        } else {
            if (img_data->info.offset) {
                lv_mem_free(img_data->info.offset);
                img_data->info.offset = NULL;
            }
        }
        lv_mem_free(img_data);
    }

    else {
        // 解压资源直接释放
        if(dsc->img_data) {
            lv_mem_free(dsc->img_data);
        }
    }
}


void _lv_jlres_decoder_init(void)
{

    lv_img_decoder_t *decoder;

    /*Create a decoder for the built in color format*/
    decoder = lv_img_decoder_create();
    LV_ASSERT_MALLOC(decoder);
    if (decoder == NULL) {
        LV_LOG_WARN("lv_img_decoder_init: out of memory");
        return;
    }

    lv_img_decoder_set_info_cb(decoder, lv_jlres_decoder_built_in_info);
    lv_img_decoder_set_open_cb(decoder, lv_jlres_decoder_built_in_open);
    lv_img_decoder_set_close_cb(decoder, lv_jlres_decoder_built_in_close);

    // extern void __frame_sem_init();
    // __frame_sem_init();
}

lv_img_dsc_t *alloc_res_dsc(char * path){
    lv_img_decoder_dsc_t _img_dec = {0};
    _img_dec.src_type = LV_IMG_SRC_FILE;
    _img_dec.src = path;     
    _img_dec.frame_id = 1;   
    lv_res_t res = lv_jlres_decoder_built_in_open(NULL, &_img_dec); //默认1就好，其他外部修改，这个主要缓存tab表
    if(res == LV_RES_INV) {
        LV_LOG_WARN("Could't load the source");
        return NULL;
    }        

    if(_img_dec.img_data == NULL || _img_dec.header.w==0){
        LV_LOG_WARN("Could't load the source");
        lv_jlres_decoder_built_in_close(NULL, &_img_dec);
        return NULL;
    }

    lv_img_dsc_t * dsc = lv_mem_alloc(sizeof(lv_img_dsc_t));

    if(dsc == NULL) return NULL;

    dsc->header.always_zero = 0;
    dsc->header = _img_dec.header;
    dsc->data_size = _img_dec.frame_id;
    dsc->data = (_img_dec.img_data);

    dsc->header.reserved |= BIT(0);

    return dsc;
}

void free_res_dsc(lv_img_dsc_t* dsc){
    lv_img_decoder_dsc_t _img_dec = {0};
    _img_dec.img_data = dsc->data;
    _img_dec.header = dsc->header;
    lv_jlres_decoder_built_in_close(NULL, &_img_dec);
    lv_mem_free(dsc);
}

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_jlres_create(lv_obj_t * parent)
{

    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

void lv_jlres_set_src(lv_obj_t * obj, const void * src)
{
    lv_jlres_t * resobj = (lv_jlres_t *) obj;

    /*Close previous res if any*/
    if(resobj->imgdsc.data) {
        lv_img_decoder_dsc_t _img_dec = {0};
        _img_dec.img_data = resobj->imgdsc.data;
        _img_dec.header = resobj->imgdsc.header;
        lv_jlres_decoder_built_in_close(NULL, &_img_dec);
        resobj->imgdsc.data = NULL;
    }

    if(lv_img_src_get_type(src) == LV_IMG_SRC_FILE) {
        


        lv_img_decoder_dsc_t _img_dec = {0};

        _img_dec.src_type = LV_IMG_SRC_FILE;
        _img_dec.src = src;     
        _img_dec.frame_id = 1;   
        lv_res_t res = lv_jlres_decoder_built_in_open(NULL, &_img_dec); //默认1就好，其他外部修改，这个主要缓存tab表
        if(res == LV_RES_INV) {
            LV_LOG_WARN("Could't load the source");
            return;
        }        

        if(_img_dec.img_data == NULL || _img_dec.header.w==0){
            LV_LOG_WARN("Could't load the source");
            lv_jlres_decoder_built_in_close(NULL, &_img_dec);
            return;
        }

        resobj->imgdsc.header.always_zero = 0;
        resobj->imgdsc.header = _img_dec.header;
        resobj->imgdsc.data_size = _img_dec.frame_id;
        resobj->imgdsc.data = (_img_dec.img_data);
        

        lv_img_set_src(obj, &resobj->imgdsc);
        
    }
}

// 切换帧，针对RU帧动画
void lv_jlres_set_index(lv_obj_t * obj, int id){
    lv_jlres_t * resobj = (lv_jlres_t *) obj;
    if(resobj->imgdsc.data) {
        if(resobj->imgdsc.header.cf == JLGPU_RU) {
            _jl_ru_t * ru = resobj->imgdsc.data; 
            // ru->id = id;            
        }
    }
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_jlres_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    lv_jlres_t * resobj = (lv_jlres_t *) obj;

    resobj->imgdsc.data = NULL;

}

static void lv_jlres_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_jlres_t * resobj = (lv_jlres_t *) obj;
    // lv_img_cache_invalidate_src(&resobj->imgdsc);
    if(resobj->imgdsc.data) {
        lv_img_decoder_dsc_t _img_dec = {0};
        _img_dec.img_data = resobj->imgdsc.data;
        _img_dec.header = resobj->imgdsc.header;
        lv_jlres_decoder_built_in_close(NULL, &_img_dec);
        resobj->imgdsc.data = NULL;
    }
}


#endif /*LV_USE_jlres*/
