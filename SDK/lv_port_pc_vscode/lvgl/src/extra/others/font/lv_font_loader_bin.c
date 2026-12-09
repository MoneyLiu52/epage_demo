#if 1 //fixme

#define BOOL_DEFINE_CONFLICT
#include "../../libs/jlres/jlres.h"
#include "lv_font_loader_bin.h"
// #include "lv_port_fs.h"
#include "fs/fs.h"           // 需要使用fopen和fget_attrs
// #include "fs/sdfile.h"
#include "ui/jlui/res/resfile.h"  // 需要使用ui_res_flash_info_get

#define FPGA_TEST 0
#define USE_NOR_FLASH 0

/*extern SDFILE *sdfile_open(const char *path, const char *mode);*/

#if FPGA_TEST

/*#define CONFIG_FONT_BIN_PATH "storage/sd0/C/" //SD卡资源路径*/
#define CONFIG_FONT_BIN_PATH "mnt/sdfile/res/" //内置flash资源路径

uint8_t __attribute__((aligned(4)))ptr[1024 * 6]  = {0}; //根据字体bin文件调整大小

lv_res_t lv_load_font_from_sd(const char *src, char *ptr, int len) //从SD卡读取文件数据
{
    char route[128] = CONFIG_FONT_BIN_PATH;
    strcat(route, src);
    FILE *profile_fp = fopen(route, "r");

    if (profile_fp == NULL) {
        LV_LOG_ERROR("user_get_sd_file ERROR!!!\r\n");
        return LV_RES_INV;
    }

    fread(profile_fp, ptr, len);
    fclose(profile_fp);
    return LV_RES_OK;
}

#else

#if USE_NOR_FLASH
#define CONFIG_FONT_BIN_PATH "storage/res_nor/C/res/" //外置flash资源路径
#else
#define CONFIG_FONT_BIN_PATH "storage/virfat_flash/C/"//"mnt/sdfile/res/res/" //内置flash资源路径
#endif

//通过文件名获取到flash地址
static u32 lv_load_font_from_flash(const char *src)
{
    u32 test_addr = 0;
    /* 注意：src已经是完整路径（如"storage/virfat_flash/C/34000000.bin"），
       由gui_get_res_path()函数返回，不需要再拼接前缀 */

#if 0  // 原res_fopen方式（不适用于虚拟文件系统中的独立文件）
    UI_RESFILE *fp = res_fopen(src, "r");//res_fopen
    if (fp == NULL) {
        LV_LOG_ERROR("[lv_font] res_fopen failed: %s\n", src);
        return 0;
    }
    test_addr = fp->in_addr;
    LV_LOG_INFO("[lv_font] res_fopen OK: %s, in_addr=0x%x\n", src, test_addr);
#else  // 新增：使用标准fopen+fget_attrs方式获取虚拟文件系统中的文件地址
    FILE *profile_fp = fopen(src, "r");
    if (profile_fp == NULL) {
        LV_LOG_ERROR("[lv_font] fopen failed: %s\n", src);
        return 0;
    }

    struct vfs_attr file_attr;
    fget_attrs(profile_fp, &file_attr);
    fclose(profile_fp);

#if USE_NOR_FLASH
    extern u32 sfc1_flash_addr2cpu_addr(u32 offset);
    test_addr = sfc1_flash_addr2cpu_addr(file_attr.sclust);//sfc转换
#else
    test_addr = file_attr.sclust;
#endif

    LV_LOG_INFO("[lv_font] fopen OK: %s, sclust=0x%x\n", src, test_addr);
#endif

    return test_addr;
}
#endif

//新增：获取文件在Flash中的物理地址（参考myFont.c的实现）
static u32 lv_get_flash_phy_addr(const char *font_name)
{
    struct flash_file_info file_info;
    int ret = ui_res_flash_info_get(&file_info, (char *)font_name, "res", 1);
    if (ret != 0) {
        LV_LOG_ERROR("[lv_font] ui_res_flash_info_get failed: %s\n", font_name);
        return 0;
    }

    u32 phy_addr = file_info.tab[0] + file_info.offset;
    LV_LOG_INFO("[lv_font] flash phy_addr: 0x%x for %s\n", phy_addr, font_name);

    ui_res_flash_info_free(&file_info, "res");
    return phy_addr;
}

lv_font_t *lv_font_load_bin(const char *font_name)
{
    //修改：获取文件在Flash中的物理地址，直接访问而不是加载到RAM
    u32 phy_addr = lv_get_flash_phy_addr(font_name);
    if (phy_addr == 0) {
        LV_LOG_ERROR("lv load file data from flash error");
        return NULL;
    }

    //将物理地址转换为指针（直接访问Flash，不占用RAM）
    uint8_t *ptr = (uint8_t *)phy_addr;

    //JLBinResource
    JLBinResource *JL_head = (JLBinResource *)ptr;
    //lv_font_bin_offset
    lv_font_bin_offset *offset = (lv_font_bin_offset *)(ptr + sizeof(JLBinResource));
    //lv_offset_cmaps_list
    lv_offset_cmaps_list *offset_cmaps_list_arr = (lv_offset_cmaps_list *)(ptr + sizeof(JLBinResource) + sizeof(lv_font_bin_offset));

    //lv_font_t - 只分配结构体本身，数据指针指向Flash
    lv_font_t *font = malloc(sizeof(lv_font_t));
    if (font == NULL) {
        LV_LOG_ERROR("[font_loader] user_malloc_ERROR!!!\r\n");
        return NULL;
    }
    memcpy(font, (ptr + offset->offset_font), sizeof(lv_font_t));
    font->get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt;
    font->get_glyph_bitmap = lv_font_get_bitmap_fmt_txt;

    //font_dsc
    lv_font_fmt_txt_dsc_t *font_dsc = malloc(sizeof(lv_font_fmt_txt_dsc_t));
    if (font_dsc == NULL) {
        LV_LOG_ERROR("[font_loader] user_malloc_ERROR!!!\r\n");
        return NULL;
    }
    memcpy(font_dsc, (ptr + offset->offset_dsc), sizeof(lv_font_fmt_txt_dsc_t));
    font->dsc = font_dsc;
    font_dsc->glyph_bitmap = (uint8_t *)(ptr + offset->offset_glyph_bitmap);
    font_dsc->glyph_dsc = (void *)(ptr + offset->offset_glyph_dsc);

    //cmaps
    lv_font_fmt_txt_cmap_t *cmaps =  malloc(sizeof(lv_font_fmt_txt_cmap_t) * (font_dsc->cmap_num));
    if (cmaps == NULL) {
        LV_LOG_ERROR("[font_loader] user_malloc_ERROR!!!\r\n");
        return NULL;
    }
    memcpy(cmaps, (ptr + offset->offset_cmaps), sizeof(lv_font_fmt_txt_cmap_t) * (font_dsc->cmap_num));
    for (int i = 0; i < font_dsc->cmap_num; i++) {
        cmaps[i].unicode_list = (uint16_t *)(ptr + offset_cmaps_list_arr[i].offset_unicode_list_arr);
        cmaps[i].glyph_id_ofs_list = (ptr + offset_cmaps_list_arr[i].offset_glyph_id_ofs_list_arr);
    }
    font_dsc->cmaps = (lv_font_fmt_txt_cmap_t *)cmaps;

    //kern_dsc
    if (offset->offset_kern_dsc_class != offset->offset_values) { //kern_dsc == NULL
        if (font_dsc->kern_classes) {
            lv_font_fmt_txt_kern_classes_t *kern_classes =  malloc(sizeof(lv_font_fmt_txt_kern_classes_t));
            if (kern_classes == NULL) {
                LV_LOG_ERROR("[font_loader] user_malloc_ERROR!!!\r\n");
                return NULL;
            }
            memcpy(kern_classes, (ptr + offset->offset_kern_dsc_class), sizeof(lv_font_fmt_txt_kern_classes_t));
            kern_classes->class_pair_values = (int8_t *)(ptr +  offset->offset_class_pair_values);
            kern_classes->left_class_mapping = (uint8_t *)(ptr +  offset->offset_left_class_mapping);
            kern_classes->right_class_mapping = (uint8_t *)(ptr + offset->offset_right_class_mapping);
            font_dsc->kern_dsc = kern_classes;
        } else {
            lv_font_fmt_txt_kern_pair_t *kern_pairs =  malloc(sizeof(lv_font_fmt_txt_kern_pair_t));
            if (kern_pairs == NULL) {
                LV_LOG_ERROR("[font_loader] user_malloc_ERROR!!!\r\n");
                return NULL;
            }
            memcpy(kern_pairs, (ptr + offset->offset_kern_dsc_pair), sizeof(lv_font_fmt_txt_kern_pair_t));
            kern_pairs->glyph_ids = (ptr + offset->offset_glyph_ids);
            kern_pairs->values = (int8_t *)(ptr + offset->offset_values);
            font_dsc->kern_dsc = kern_pairs;
        }
    } else {
        font_dsc->kern_dsc = NULL;
    }
    //cache
    font_dsc->cache = NULL;

    return font;
}

/**
 * Frees the memory allocated by the `lv_load_font_from_flash()` function
 * @param font lv_font_t object created by the lv_font_load function
 */

void lv_font_free_bin(lv_font_t *font)
{
    if (NULL != font) {
        lv_font_fmt_txt_dsc_t *dsc = (lv_font_fmt_txt_dsc_t *)font->dsc;
        if (NULL != dsc) {
            if (NULL != dsc->kern_dsc) {
                /*free(dsc->kern_dsc);*/
                LV_LOG_INFO("free(dsc->kern_dsc)");
            }
            if (NULL != dsc->cmaps) {
                /*free(dsc->cmaps);*/
                LV_LOG_INFO("free(dsc->cmaps)");
            }
            /*free(dsc);*/
            LV_LOG_INFO("free(dsc)");
        }
        /*free(font);*/
        LV_LOG_INFO("free(font)");
    }
}
#endif
