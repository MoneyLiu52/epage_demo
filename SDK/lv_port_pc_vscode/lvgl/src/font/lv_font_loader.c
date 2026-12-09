//新增：本文件自qiguo SDK整文件移植(2026-10-21)，用于lv_res迁移MODE分区后的fnt字体Flash直寻加载
//新增：来源：AC707N/AC707N_SDK/PublicTemplateSDK/707_v200_Lvglv8_InternalDeveloper/707-watch-standard-lv8/SDK/lv_port_pc_vscode/lvgl/src/font/lv_font_loader.c
//新增：目的：lv_font_load()在嵌入式分支直接以Flash物理地址解析fnt字体(配合ui_resource.c按路径前缀选MODE/VIRFAT分区)，替代原lv_fs整文件加载
//新增：说明：原EB版lv_fs加载逻辑完整保留于LV_USE_GUIBUILDER_SIMULATOR仿真分支(固件编译该宏恒未定义，走Flash直寻分支)；回退用git即可
/**
 * @file lv_font_loader.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "../lvgl.h"
#include "../misc/lv_fs.h"
#include "lv_font_loader.h"

//新增：嵌入式模式下需要Flash地址获取接口
#if !LV_USE_GUIBUILDER_SIMULATOR
#include "ui/jlui/res/resfile.h"
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_fs_file_t * fp;
    int8_t bit_pos;
    uint8_t byte_value;
} bit_iterator_t;

typedef struct font_header_bin {
    uint32_t version;
    uint16_t tables_count;
    uint16_t font_size;
    uint16_t ascent;
    int16_t descent;
    uint16_t typo_ascent;
    int16_t typo_descent;
    uint16_t typo_line_gap;
    int16_t min_y;
    int16_t max_y;
    uint16_t default_advance_width;
    uint16_t kerning_scale;
    uint8_t index_to_loc_format;
    uint8_t glyph_id_format;
    uint8_t advance_width_format;
    uint8_t bits_per_pixel;
    uint8_t xy_bits;
    uint8_t wh_bits;
    uint8_t advance_width_bits;
    uint8_t compression_id;
    uint8_t subpixels_mode;
    uint8_t padding;
    int16_t underline_position;
    uint16_t underline_thickness;
} font_header_bin_t;

typedef struct cmap_table_bin {
    uint32_t data_offset;
    uint32_t range_start;
    uint16_t range_length;
    uint16_t glyph_id_start;
    uint16_t data_entries_count;
    uint8_t format_type;
    uint8_t padding;
} cmap_table_bin_t;

//新增：Flash直接寻址字体上下文结构体
typedef struct {
    const uint8_t *flash_base;      // fnt文件在Flash中的起始地址
    font_header_bin_t header;       // 字体头部参数（从head段解析）
    const uint8_t *loca_data;       // loca段数据起始指针（直指Flash）
    const uint8_t *glyf_data;       // glyf段数据起始指针（跳过length+label，直指Flash）
    uint32_t glyf_length;           // glyf数据段长度
    uint32_t loca_count;            // 字形数量
    int nbits;                      // 每字形头部总位数
    lv_font_fmt_txt_cmap_t *cmaps;  // cmap结构体数组（RAM中分配，数据指针可指向Flash）
    uint16_t cmap_num;              // cmap表数量
    const void *kern_dsc;           // kern数据（RAM中分配的小结构体）
    uint8_t kern_classes;           // 0=kern_pair, 1=kern_classes
    uint16_t kern_scale;            // kern缩放因子
    lv_font_fmt_txt_glyph_cache_t cache; // 内嵌glyph缓存（避免额外分配）
} lv_font_flash_ctx_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/
static bit_iterator_t init_bit_iterator(lv_fs_file_t * fp);
static bool lvgl_load_font(lv_fs_file_t * fp, lv_font_t * font);
int32_t load_kern(lv_fs_file_t * fp, lv_font_fmt_txt_dsc_t * font_dsc, uint8_t format, uint32_t start);

static int read_bits_signed(bit_iterator_t * it, int n_bits, lv_fs_res_t * res);
static unsigned int read_bits(bit_iterator_t * it, int n_bits, lv_fs_res_t * res);

//新增：Flash直接寻址相关函数声明
#if !LV_USE_GUIBUILDER_SIMULATOR
static uint32_t lv_font_get_flash_addr(const char *font_name);
static bool lv_font_load_from_flash(const uint8_t *flash_base, lv_font_t *font);
static int32_t flash_read_label(const uint8_t *base, uint32_t offset, const char *label);
static unsigned int flash_read_bits(const uint8_t *base, uint32_t bit_offset, int n_bits);
static int flash_read_bits_signed(const uint8_t *base, uint32_t bit_offset, int n_bits);
static uint32_t flash_get_glyph_offset(const lv_font_flash_ctx_t *ctx, uint32_t glyph_id);
static uint32_t flash_get_glyph_id(const lv_font_flash_ctx_t *ctx, uint32_t letter);
static bool lv_font_flash_get_glyph_dsc(const struct _lv_font_t *font,
    lv_font_glyph_dsc_t *dsc_out, uint32_t letter, uint32_t letter_next);
static const uint8_t *lv_font_flash_get_bitmap(const struct _lv_font_t *font, uint32_t letter);
static bool flash_load_cmaps(lv_font_flash_ctx_t *ctx, const uint8_t *base, uint32_t cmaps_start);
static bool flash_load_kern(lv_font_flash_ctx_t *ctx, const uint8_t *base, uint32_t kern_start);
//新增：Flash字体上下文清理辅助函数声明（供lv_font_load_from_flash失败路径调用）
static void flash_ctx_free(lv_font_flash_ctx_t *ctx, lv_font_t *font);
#endif

/**********************
 *      MACROS
 **********************/

/**********************
 *   STATIC VARIABLES
 **********************/
//新增：Flash直接寻址模式下，非字节对齐位图提取的共享静态缓冲区
//LVGL单线程保证安全，所有Flash字体共用一个缓冲区
#if !LV_USE_GUIBUILDER_SIMULATOR
//#define FNT_FLASH_BMP_BUF_SIZE  1024 //新增前原值：80px满宽汉字位图(80*80*2bpp/8=1600B)已超限，截断后消费端按box_w/box_h读取会越界访问BSS，故弃用
#define FNT_FLASH_BMP_BUF_SIZE  2048 //新增：扩容到2048字节，覆盖80px@2bpp满宽字形(1600B)并留裕量；缓冲在BSS，LVGL单线程共用安全
static uint8_t s_flash_bmp_buf[FNT_FLASH_BMP_BUF_SIZE];
#endif

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/**
 * Loads a `lv_font_t` object from a binary font file
 * @param font_name filename where the font file is located
 * @return a pointer to the font or NULL in case of error
 */
lv_font_t * lv_font_load(const char * font_name)
{
#if LV_USE_GUIBUILDER_SIMULATOR
    //PC模拟器模式：保持原有文件加载方式（不变）
    lv_fs_file_t file;

    // 新增：在font_name头部拼接"P:"驱动器标识，用于LVGL文件系统访问
    char full_font_path[LV_FS_MAX_PATH_LENGTH];
    snprintf(full_font_path, sizeof(full_font_path), "P:%s", font_name);

    lv_fs_res_t res = lv_fs_open(&file, full_font_path, LV_FS_MODE_RD);
    if(res != LV_FS_RES_OK)
        return NULL;

    lv_font_t * font = lv_mem_alloc(sizeof(lv_font_t));
    if(font) {
        memset(font, 0, sizeof(lv_font_t));
        if(!lvgl_load_font(&file, font)) {
            LV_LOG_WARN("Error loading font file: %s\n", font_name);
            /*
            * When `lvgl_load_font` fails it can leak some pointers.
            * All non-null pointers can be assumed as allocated and
            * `lv_font_free` should free them correctly.
            */
            lv_font_free(font);
            font = NULL;
        }
    }

    lv_fs_close(&file);

    return font;
#else
    //新增：嵌入式模式，Flash直接寻址加载fnt字体
    uint32_t phy_addr = lv_font_get_flash_addr(font_name);
    if(phy_addr == 0) {
        LV_LOG_ERROR("Flash font addr failed: %s\n", font_name);
        return NULL;
    }

    lv_font_t * font = lv_mem_alloc(sizeof(lv_font_t));
    if(font) {
        memset(font, 0, sizeof(lv_font_t));
        if(!lv_font_load_from_flash((const uint8_t *)phy_addr, font)) {
            LV_LOG_WARN("Error loading flash font: %s\n", font_name);
            lv_font_free(font);
            font = NULL;
        }
    }

    return font;
#endif
}

/**
 * Frees the memory allocated by the `lv_font_load()` function
 * @param font lv_font_t object created by the lv_font_load function
 */
void lv_font_free(lv_font_t * font)
{
    if(NULL != font) {
#if !LV_USE_GUIBUILDER_SIMULATOR
        //新增：Flash直接寻址模式的释放逻辑
        if(font->get_glyph_dsc == lv_font_flash_get_glyph_dsc) {
            lv_font_flash_ctx_t *ctx = (lv_font_flash_ctx_t *)font->dsc;
            if(NULL != ctx) {
                //释放kern结构体（数据指针指向Flash，不释放）
                if(ctx->kern_dsc) {
                    lv_mem_free((void *)ctx->kern_dsc);
                }
                //释放cmap结构体数组（数据指针指向Flash，不释放）
                if(ctx->cmaps) {
                    lv_mem_free(ctx->cmaps);
                }
                //释放ctx本身
                lv_mem_free(ctx);
            }
            //释放font本身
            lv_mem_free(font);
            return;
        }
#endif
        //原有释放逻辑（PC模拟器模式 或 非Flash直寻模式）
        lv_font_fmt_txt_dsc_t * dsc = (lv_font_fmt_txt_dsc_t *)font->dsc;

        if(NULL != dsc) {

            if(dsc->kern_classes == 0) {
                lv_font_fmt_txt_kern_pair_t * kern_dsc =
                    (lv_font_fmt_txt_kern_pair_t *)dsc->kern_dsc;

                if(NULL != kern_dsc) {
                    if(kern_dsc->glyph_ids)
                        lv_mem_free((void *)kern_dsc->glyph_ids);

                    if(kern_dsc->values)
                        lv_mem_free((void *)kern_dsc->values);

                    lv_mem_free((void *)kern_dsc);
                }
            }
            else {
                lv_font_fmt_txt_kern_classes_t * kern_dsc =
                    (lv_font_fmt_txt_kern_classes_t *)dsc->kern_dsc;

                if(NULL != kern_dsc) {
                    if(kern_dsc->class_pair_values)
                        lv_mem_free((void *)kern_dsc->class_pair_values);

                    if(kern_dsc->left_class_mapping)
                        lv_mem_free((void *)kern_dsc->left_class_mapping);

                    if(kern_dsc->right_class_mapping)
                        lv_mem_free((void *)kern_dsc->right_class_mapping);

                    lv_mem_free((void *)kern_dsc);
                }
            }

            lv_font_fmt_txt_cmap_t * cmaps =
                (lv_font_fmt_txt_cmap_t *)dsc->cmaps;

            if(NULL != cmaps) {
                for(int i = 0; i < dsc->cmap_num; ++i) {
                    if(NULL != cmaps[i].glyph_id_ofs_list)
                        lv_mem_free((void *)cmaps[i].glyph_id_ofs_list);
                    if(NULL != cmaps[i].unicode_list)
                        lv_mem_free((void *)cmaps[i].unicode_list);
                }
                lv_mem_free(cmaps);
            }

            if(NULL != dsc->glyph_bitmap) {
                lv_mem_free((void *)dsc->glyph_bitmap);
            }
            if(NULL != dsc->glyph_dsc) {
                lv_mem_free((void *)dsc->glyph_dsc);
            }
            lv_mem_free(dsc);
        }
        lv_mem_free(font);
    }
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static bit_iterator_t init_bit_iterator(lv_fs_file_t * fp)
{
    bit_iterator_t it;
    it.fp = fp;
    it.bit_pos = -1;
    it.byte_value = 0;
    return it;
}

static unsigned int read_bits(bit_iterator_t * it, int n_bits, lv_fs_res_t * res)
{
    unsigned int value = 0;
    while(n_bits--) {
        it->byte_value = it->byte_value << 1;
        it->bit_pos--;

        if(it->bit_pos < 0) {
            it->bit_pos = 7;
            *res = lv_fs_read(it->fp, &(it->byte_value), 1, NULL);
            if(*res != LV_FS_RES_OK) {
                return 0;
            }
        }
        int8_t bit = (it->byte_value & 0x80) ? 1 : 0;

        value |= (bit << n_bits);
    }
    *res = LV_FS_RES_OK;
    return value;
}

static int read_bits_signed(bit_iterator_t * it, int n_bits, lv_fs_res_t * res)
{
    unsigned int value = read_bits(it, n_bits, res);
    if(value & (1 << (n_bits - 1))) {
        value |= ~0u << n_bits;
    }
    return value;
}

static int read_label(lv_fs_file_t * fp, int start, const char * label)
{
    lv_fs_seek(fp, start, LV_FS_SEEK_SET);

    uint32_t length;
    char buf[4];

    if(lv_fs_read(fp, &length, 4, NULL) != LV_FS_RES_OK
       || lv_fs_read(fp, buf, 4, NULL) != LV_FS_RES_OK
       || memcmp(label, buf, 4) != 0) {
        LV_LOG_WARN("Error reading '%s' label.", label);
        return -1;
    }

    return length;
}

static bool load_cmaps_tables(lv_fs_file_t * fp, lv_font_fmt_txt_dsc_t * font_dsc,
                              uint32_t cmaps_start, cmap_table_bin_t * cmap_table)
{
    if(lv_fs_read(fp, cmap_table, font_dsc->cmap_num * sizeof(cmap_table_bin_t), NULL) != LV_FS_RES_OK) {
        return false;
    }

    for(unsigned int i = 0; i < font_dsc->cmap_num; ++i) {
        lv_fs_res_t res = lv_fs_seek(fp, cmaps_start + cmap_table[i].data_offset, LV_FS_SEEK_SET);
        if(res != LV_FS_RES_OK) {
            return false;
        }

        lv_font_fmt_txt_cmap_t * cmap = (lv_font_fmt_txt_cmap_t *) & (font_dsc->cmaps[i]);

        cmap->range_start = cmap_table[i].range_start;
        cmap->range_length = cmap_table[i].range_length;
        cmap->glyph_id_start = cmap_table[i].glyph_id_start;
        cmap->type = cmap_table[i].format_type;

        switch(cmap_table[i].format_type) {
            case LV_FONT_FMT_TXT_CMAP_FORMAT0_FULL: {
                    uint8_t ids_size = sizeof(uint8_t) * cmap_table[i].data_entries_count;
                    uint8_t * glyph_id_ofs_list = lv_mem_alloc(ids_size);

                    cmap->glyph_id_ofs_list = glyph_id_ofs_list;

                    if(lv_fs_read(fp, glyph_id_ofs_list, ids_size, NULL) != LV_FS_RES_OK) {
                        return false;
                    }

                    cmap->list_length = cmap->range_length;
                    break;
                }
            case LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY:
                break;
            case LV_FONT_FMT_TXT_CMAP_SPARSE_FULL:
            case LV_FONT_FMT_TXT_CMAP_SPARSE_TINY: {
                    uint32_t list_size = sizeof(uint16_t) * cmap_table[i].data_entries_count;
                    uint16_t * unicode_list = (uint16_t *)lv_mem_alloc(list_size);

                    cmap->unicode_list = unicode_list;
                    cmap->list_length = cmap_table[i].data_entries_count;

                    if(lv_fs_read(fp, unicode_list, list_size, NULL) != LV_FS_RES_OK) {
                        return false;
                    }

                    if(cmap_table[i].format_type == LV_FONT_FMT_TXT_CMAP_SPARSE_FULL) {
                        uint16_t * buf = lv_mem_alloc(sizeof(uint16_t) * cmap->list_length);

                        cmap->glyph_id_ofs_list = buf;

                        if(lv_fs_read(fp, buf, sizeof(uint16_t) * cmap->list_length, NULL) != LV_FS_RES_OK) {
                            return false;
                        }
                    }
                    break;
                }
            default:
                LV_LOG_WARN("Unknown cmaps format type %d.", cmap_table[i].format_type);
                return false;
        }
    }
    return true;
}

static int32_t load_cmaps(lv_fs_file_t * fp, lv_font_fmt_txt_dsc_t * font_dsc, uint32_t cmaps_start)
{
    int32_t cmaps_length = read_label(fp, cmaps_start, "cmap");
    if(cmaps_length < 0) {
        return -1;
    }

    uint32_t cmaps_subtables_count;
    if(lv_fs_read(fp, &cmaps_subtables_count, sizeof(uint32_t), NULL) != LV_FS_RES_OK) {
        return -1;
    }

    lv_font_fmt_txt_cmap_t * cmaps =
        lv_mem_alloc(cmaps_subtables_count * sizeof(lv_font_fmt_txt_cmap_t));

    memset(cmaps, 0, cmaps_subtables_count * sizeof(lv_font_fmt_txt_cmap_t));

    font_dsc->cmaps = cmaps;
    font_dsc->cmap_num = cmaps_subtables_count;

    cmap_table_bin_t * cmaps_tables = lv_mem_alloc(sizeof(cmap_table_bin_t) * font_dsc->cmap_num);

    bool success = load_cmaps_tables(fp, font_dsc, cmaps_start, cmaps_tables);

    lv_mem_free(cmaps_tables);

    return success ? cmaps_length : -1;
}

static int32_t load_glyph(lv_fs_file_t * fp, lv_font_fmt_txt_dsc_t * font_dsc,
                          uint32_t start, uint32_t * glyph_offset, uint32_t loca_count, font_header_bin_t * header)
{
    int32_t glyph_length = read_label(fp, start, "glyf");
    if(glyph_length < 0) {
        return -1;
    }

    lv_font_fmt_txt_glyph_dsc_t * glyph_dsc = (lv_font_fmt_txt_glyph_dsc_t *)
                                              lv_mem_alloc(loca_count * sizeof(lv_font_fmt_txt_glyph_dsc_t));

    memset(glyph_dsc, 0, loca_count * sizeof(lv_font_fmt_txt_glyph_dsc_t));

    font_dsc->glyph_dsc = glyph_dsc;

    int cur_bmp_size = 0;

    for(unsigned int i = 0; i < loca_count; ++i) {
        lv_font_fmt_txt_glyph_dsc_t * gdsc = &glyph_dsc[i];

        lv_fs_res_t res = lv_fs_seek(fp, start + glyph_offset[i], LV_FS_SEEK_SET);
        if(res != LV_FS_RES_OK) {
            return -1;
        }

        bit_iterator_t bit_it = init_bit_iterator(fp);

        if(header->advance_width_bits == 0) {
            gdsc->adv_w = header->default_advance_width;
        }
        else {
            gdsc->adv_w = read_bits(&bit_it, header->advance_width_bits, &res);
            if(res != LV_FS_RES_OK) {
                return -1;
            }
        }

        if(header->advance_width_format == 0) {
            gdsc->adv_w *= 16;
        }

        gdsc->ofs_x = read_bits_signed(&bit_it, header->xy_bits, &res);
        if(res != LV_FS_RES_OK) {
            return -1;
        }

        gdsc->ofs_y = read_bits_signed(&bit_it, header->xy_bits, &res);
        if(res != LV_FS_RES_OK) {
            return -1;
        }

        gdsc->box_w = read_bits(&bit_it, header->wh_bits, &res);
        if(res != LV_FS_RES_OK) {
            return -1;
        }

        gdsc->box_h = read_bits(&bit_it, header->wh_bits, &res);
        if(res != LV_FS_RES_OK) {
            return -1;
        }

        int nbits = header->advance_width_bits + 2 * header->xy_bits + 2 * header->wh_bits;
        int next_offset = (i < loca_count - 1) ? glyph_offset[i + 1] : (uint32_t)glyph_length;
        int bmp_size = next_offset - glyph_offset[i] - nbits / 8;

        if(i == 0) {
            gdsc->adv_w = 0;
            gdsc->box_w = 0;
            gdsc->box_h = 0;
            gdsc->ofs_x = 0;
            gdsc->ofs_y = 0;
        }

        gdsc->bitmap_index = cur_bmp_size;
        if(gdsc->box_w * gdsc->box_h != 0) {
            cur_bmp_size += bmp_size;
        }
    }

    uint8_t * glyph_bmp = (uint8_t *)lv_mem_alloc(sizeof(uint8_t) * cur_bmp_size);

    font_dsc->glyph_bitmap = glyph_bmp;

    cur_bmp_size = 0;

    for(unsigned int i = 1; i < loca_count; ++i) {
        lv_fs_res_t res = lv_fs_seek(fp, start + glyph_offset[i], LV_FS_SEEK_SET);
        if(res != LV_FS_RES_OK) {
            return -1;
        }
        bit_iterator_t bit_it = init_bit_iterator(fp);

        int nbits = header->advance_width_bits + 2 * header->xy_bits + 2 * header->wh_bits;

        read_bits(&bit_it, nbits, &res);
        if(res != LV_FS_RES_OK) {
            return -1;
        }

        if(glyph_dsc[i].box_w * glyph_dsc[i].box_h == 0) {
            continue;
        }

        int next_offset = (i < loca_count - 1) ? glyph_offset[i + 1] : (uint32_t)glyph_length;
        int bmp_size = next_offset - glyph_offset[i] - nbits / 8;

        if(nbits % 8 == 0) {  /*Fast path*/
            if(lv_fs_read(fp, &glyph_bmp[cur_bmp_size], bmp_size, NULL) != LV_FS_RES_OK) {
                return -1;
            }
        }
        else {
            for(int k = 0; k < bmp_size - 1; ++k) {
                glyph_bmp[cur_bmp_size + k] = read_bits(&bit_it, 8, &res);
                if(res != LV_FS_RES_OK) {
                    return -1;
                }
            }
            glyph_bmp[cur_bmp_size + bmp_size - 1] = read_bits(&bit_it, 8 - nbits % 8, &res);
            if(res != LV_FS_RES_OK) {
                return -1;
            }

            /*The last fragment should be on the MSB but read_bits() will place it to the LSB*/
            glyph_bmp[cur_bmp_size + bmp_size - 1] = glyph_bmp[cur_bmp_size + bmp_size - 1] << (nbits % 8);

        }

        cur_bmp_size += bmp_size;
    }
    return glyph_length;
}

/*
 * Loads a `lv_font_t` from a binary file, given a `lv_fs_file_t`.
 *
 * Memory allocations on `lvgl_load_font` should be immediately zeroed and
 * the pointer should be set on the `lv_font_t` data before any possible return.
 *
 * When something fails, it returns `false` and the memory on the `lv_font_t`
 * still needs to be freed using `lv_font_free`.
 *
 * `lv_font_free` will assume that all non-null pointers are allocated and
 * should be freed.
 */
static bool lvgl_load_font(lv_fs_file_t * fp, lv_font_t * font)
{
    lv_font_fmt_txt_dsc_t * font_dsc = (lv_font_fmt_txt_dsc_t *)
                                       lv_mem_alloc(sizeof(lv_font_fmt_txt_dsc_t));

    memset(font_dsc, 0, sizeof(lv_font_fmt_txt_dsc_t));

    font->dsc = font_dsc;

    /*header*/
    int32_t header_length = read_label(fp, 0, "head");
    if(header_length < 0) {
        return false;
    }

    font_header_bin_t font_header;
    if(lv_fs_read(fp, &font_header, sizeof(font_header_bin_t), NULL) != LV_FS_RES_OK) {
        return false;
    }

    font->base_line = -font_header.descent;
    font->line_height = font_header.ascent - font_header.descent;
    font->get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt;
    font->get_glyph_bitmap = lv_font_get_bitmap_fmt_txt;
    font->subpx = font_header.subpixels_mode;
    font->underline_position = font_header.underline_position;
    font->underline_thickness = font_header.underline_thickness;

    font_dsc->bpp = font_header.bits_per_pixel;
    font_dsc->kern_scale = font_header.kerning_scale;
    font_dsc->bitmap_format = font_header.compression_id;

    /*cmaps*/
    uint32_t cmaps_start = header_length;
    int32_t cmaps_length = load_cmaps(fp, font_dsc, cmaps_start);
    if(cmaps_length < 0) {
        return false;
    }

    /*loca*/
    uint32_t loca_start = cmaps_start + cmaps_length;
    int32_t loca_length = read_label(fp, loca_start, "loca");
    if(loca_length < 0) {
        return false;
    }

    uint32_t loca_count;
    if(lv_fs_read(fp, &loca_count, sizeof(uint32_t), NULL) != LV_FS_RES_OK) {
        return false;
    }

    bool failed = false;
    uint32_t * glyph_offset = lv_mem_alloc(sizeof(uint32_t) * (loca_count + 1));

    if(font_header.index_to_loc_format == 0) {
        for(unsigned int i = 0; i < loca_count; ++i) {
            uint16_t offset;
            if(lv_fs_read(fp, &offset, sizeof(uint16_t), NULL) != LV_FS_RES_OK) {
                failed = true;
                break;
            }
            glyph_offset[i] = offset;
        }
    }
    else if(font_header.index_to_loc_format == 1) {
        if(lv_fs_read(fp, glyph_offset, loca_count * sizeof(uint32_t), NULL) != LV_FS_RES_OK) {
            failed = true;
        }
    }
    else {
        LV_LOG_WARN("Unknown index_to_loc_format: %d.", font_header.index_to_loc_format);
        failed = true;
    }

    if(failed) {
        lv_mem_free(glyph_offset);
        return false;
    }

    /*glyph*/
    uint32_t glyph_start = loca_start + loca_length;
    int32_t glyph_length = load_glyph(
                               fp, font_dsc, glyph_start, glyph_offset, loca_count, &font_header);

    lv_mem_free(glyph_offset);

    if(glyph_length < 0) {
        return false;
    }

    if(font_header.tables_count < 4) {
        font_dsc->kern_dsc = NULL;
        font_dsc->kern_classes = 0;
        font_dsc->kern_scale = 0;
        return true;
    }

    uint32_t kern_start = glyph_start + glyph_length;

    int32_t kern_length = load_kern(fp, font_dsc, font_header.glyph_id_format, kern_start);

    return kern_length >= 0;
}

int32_t load_kern(lv_fs_file_t * fp, lv_font_fmt_txt_dsc_t * font_dsc, uint8_t format, uint32_t start)
{
    int32_t kern_length = read_label(fp, start, "kern");
    if(kern_length < 0) {
        return -1;
    }

    uint8_t kern_format_type;
    int32_t padding;
    if(lv_fs_read(fp, &kern_format_type, sizeof(uint8_t), NULL) != LV_FS_RES_OK ||
       lv_fs_read(fp, &padding, 3 * sizeof(uint8_t), NULL) != LV_FS_RES_OK) {
        return -1;
    }

    if(0 == kern_format_type) { /*sorted pairs*/
        lv_font_fmt_txt_kern_pair_t * kern_pair = lv_mem_alloc(sizeof(lv_font_fmt_txt_kern_pair_t));

        memset(kern_pair, 0, sizeof(lv_font_fmt_txt_kern_pair_t));

        font_dsc->kern_dsc = kern_pair;
        font_dsc->kern_classes = 0;

        uint32_t glyph_entries;
        if(lv_fs_read(fp, &glyph_entries, sizeof(uint32_t), NULL) != LV_FS_RES_OK) {
            return -1;
        }

        int ids_size;
        if(format == 0) {
            ids_size = sizeof(int8_t) * 2 * glyph_entries;
        }
        else {
            ids_size = sizeof(int16_t) * 2 * glyph_entries;
        }

        uint8_t * glyph_ids = lv_mem_alloc(ids_size);
        int8_t * values = lv_mem_alloc(glyph_entries);

        kern_pair->glyph_ids_size = format;
        kern_pair->pair_cnt = glyph_entries;
        kern_pair->glyph_ids = glyph_ids;
        kern_pair->values = values;

        if(lv_fs_read(fp, glyph_ids, ids_size, NULL) != LV_FS_RES_OK) {
            return -1;
        }

        if(lv_fs_read(fp, values, glyph_entries, NULL) != LV_FS_RES_OK) {
            return -1;
        }
    }
    else if(3 == kern_format_type) { /*array M*N of classes*/

        lv_font_fmt_txt_kern_classes_t * kern_classes = lv_mem_alloc(sizeof(lv_font_fmt_txt_kern_classes_t));

        memset(kern_classes, 0, sizeof(lv_font_fmt_txt_kern_classes_t));

        font_dsc->kern_dsc = kern_classes;
        font_dsc->kern_classes = 1;

        uint16_t kern_class_mapping_length;
        uint8_t kern_table_rows;
        uint8_t kern_table_cols;

        if(lv_fs_read(fp, &kern_class_mapping_length, sizeof(uint16_t), NULL) != LV_FS_RES_OK ||
           lv_fs_read(fp, &kern_table_rows, sizeof(uint8_t), NULL) != LV_FS_RES_OK ||
           lv_fs_read(fp, &kern_table_cols, sizeof(uint8_t), NULL) != LV_FS_RES_OK) {
            return -1;
        }

        int kern_values_length = sizeof(int8_t) * kern_table_rows * kern_table_cols;

        uint8_t * kern_left = lv_mem_alloc(kern_class_mapping_length);
        uint8_t * kern_right = lv_mem_alloc(kern_class_mapping_length);
        int8_t * kern_values = lv_mem_alloc(kern_values_length);

        kern_classes->left_class_mapping  = kern_left;
        kern_classes->right_class_mapping = kern_right;
        kern_classes->left_class_cnt = kern_table_rows;
        kern_classes->right_class_cnt = kern_table_cols;
        kern_classes->class_pair_values = kern_values;

        if(lv_fs_read(fp, kern_left, kern_class_mapping_length, NULL) != LV_FS_RES_OK ||
           lv_fs_read(fp, kern_right, kern_class_mapping_length, NULL) != LV_FS_RES_OK ||
           lv_fs_read(fp, kern_values, kern_values_length, NULL) != LV_FS_RES_OK) {
            return -1;
        }
    }
    else {
        LV_LOG_WARN("Unknown kern_format_type: %d", kern_format_type);
        return -1;
    }

    return kern_length;
}

/*============================================================================
 * 新增：Flash直接寻址字体加载实现
 * 仅在嵌入式模式下编译（非PC模拟器）
 *============================================================================*/
#if !LV_USE_GUIBUILDER_SIMULATOR

/**
 * 从Flash中读取段标签（替代read_label的内存版本）
 * @param base Flash中fnt文件的基址
 * @param offset 段起始偏移
 * @param label 期望的标签名（如"head", "cmap", "loca", "glyf", "kern"）
 * @return 段长度（含length+label头部的8字节），-1表示失败
 */
static int32_t flash_read_label(const uint8_t *base, uint32_t offset, const char *label)
{
    uint32_t length;
    char buf[4];
    //从Flash中读取4字节长度和4字节标签
    memcpy(&length, base + offset, 4);
    memcpy(buf, base + offset + 4, 4);
    if(memcmp(label, buf, 4) != 0) {
        LV_LOG_WARN("Flash font: expected '%s' but got '%.4s' at offset %u", label, buf, offset);
        return -1;
    }
    return (int32_t)length;
}

/**
 * 从Flash中的位压缩数据读取无符号值（MSB first）
 * @param base 数据基址（字形数据起始）
 * @param bit_offset 从基址开始的位偏移
 * @param n_bits 要读取的位数（1-32）
 * @return 读取到的无符号值
 */
static unsigned int flash_read_bits(const uint8_t *base, uint32_t bit_offset, int n_bits)
{
    unsigned int value = 0;
    uint32_t byte_pos = bit_offset >> 3;    // 起始字节位置
    uint32_t bit_pos = 7 - (bit_offset & 7); // 当前字节中的位索引（MSB=7）

    while(n_bits--) {
        uint8_t byte = base[byte_pos];
        int bit = (byte >> bit_pos) & 1;
        value = (value << 1) | bit;
        if(bit_pos == 0) {
            bit_pos = 7;
            byte_pos++;
        } else {
            bit_pos--;
        }
    }
    return value;
}

/**
 * 从Flash中的位压缩数据读取有符号值
 * 与flash_read_bits相同，但对最高位进行符号扩展
 */
static int flash_read_bits_signed(const uint8_t *base, uint32_t bit_offset, int n_bits)
{
    unsigned int value = flash_read_bits(base, bit_offset, n_bits);
    //如果最高位为1，进行符号扩展
    if(value & (1u << (n_bits - 1))) {
        value |= ~0u << n_bits;
    }
    return (int)value;
}

/**
 * 从Flash中的loca表读取字形偏移
 * @param ctx Flash字体上下文
 * @param glyph_id 字形ID（0-based，0为not found字形）
 * @return 该字形在glyf数据区中的偏移（字节）
 */
static uint32_t flash_get_glyph_offset(const lv_font_flash_ctx_t *ctx, uint32_t glyph_id)
{
    if(glyph_id >= ctx->loca_count) {
        return 0;
    }
    if(ctx->header.index_to_loc_format == 0) {
        //16位偏移格式
        uint16_t offset;
        memcpy(&offset, ctx->loca_data + glyph_id * sizeof(uint16_t), sizeof(uint16_t));
        return offset;
    } else {
        //32位偏移格式
        uint32_t offset;
        memcpy(&offset, ctx->loca_data + glyph_id * sizeof(uint32_t), sizeof(uint32_t));
        return offset;
    }
}

/**
 * 从cmap表查找unicode字符对应的glyph_id
 * 复用LVGL标准cmap查找逻辑，数据指针可指向Flash
 * @param ctx Flash字体上下文
 * @param letter Unicode字符
 * @return glyph_id，0表示未找到
 */
static uint32_t flash_get_glyph_id(const lv_font_flash_ctx_t *ctx, uint32_t letter)
{
    if(letter == '\0') return 0;

    //检查缓存
    if(letter == ctx->cache.last_letter) {
        return ctx->cache.last_glyph_id;
    }

    uint32_t glyph_id = 0;
    for(uint16_t i = 0; i < ctx->cmap_num; i++) {
        const lv_font_fmt_txt_cmap_t *cmap = &ctx->cmaps[i];
        uint32_t rcp = letter - cmap->range_start;
        if(rcp > cmap->range_length) continue;

        if(cmap->type == LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY) {
            //Tiny格式：直接计算
            glyph_id = cmap->glyph_id_start + rcp;
        }
        else if(cmap->type == LV_FONT_FMT_TXT_CMAP_FORMAT0_FULL) {
            //Full格式：通过偏移表查找（数据在Flash中，直接读取）
            const uint8_t *gid_ofs_8 = (const uint8_t *)cmap->glyph_id_ofs_list;
            glyph_id = cmap->glyph_id_start + gid_ofs_8[rcp];
        }
        else if(cmap->type == LV_FONT_FMT_TXT_CMAP_SPARSE_TINY) {
            //稀疏Tiny格式：在unicode_list中二分查找
            uint16_t key = (uint16_t)rcp;
            const uint16_t *unicode_list = cmap->unicode_list;
            int32_t low = 0, high = cmap->list_length - 1;
            while(low <= high) {
                int32_t mid = (low + high) / 2;
                if(unicode_list[mid] < key) {
                    low = mid + 1;
                } else if(unicode_list[mid] > key) {
                    high = mid - 1;
                } else {
                    glyph_id = cmap->glyph_id_start + mid;
                    break;
                }
            }
        }
        else if(cmap->type == LV_FONT_FMT_TXT_CMAP_SPARSE_FULL) {
            //稀疏Full格式：先找unicode_list索引，再查glyph_id_ofs_list
            uint16_t key = (uint16_t)rcp;
            const uint16_t *unicode_list = cmap->unicode_list;
            int32_t low = 0, high = cmap->list_length - 1;
            int32_t found_idx = -1;
            while(low <= high) {
                int32_t mid = (low + high) / 2;
                if(unicode_list[mid] < key) {
                    low = mid + 1;
                } else if(unicode_list[mid] > key) {
                    high = mid - 1;
                } else {
                    found_idx = mid;
                    break;
                }
            }
            if(found_idx >= 0) {
                const uint16_t *gid_ofs_16 = (const uint16_t *)cmap->glyph_id_ofs_list;
                glyph_id = cmap->glyph_id_start + gid_ofs_16[found_idx];
            }
        }

        //更新缓存
        ((lv_font_flash_ctx_t *)ctx)->cache.last_letter = letter;
        ((lv_font_flash_ctx_t *)ctx)->cache.last_glyph_id = glyph_id;
        return glyph_id;
    }

    //未找到，更新缓存
    ((lv_font_flash_ctx_t *)ctx)->cache.last_letter = letter;
    ((lv_font_flash_ctx_t *)ctx)->cache.last_glyph_id = 0;
    return 0;
}

/**
 * 自定义get_glyph_dsc回调
 * 从Flash中按需解码位压缩的字形头部数据
 * 不使用预分配的glyph_dsc数组，每次调用实时解码
 */
static bool lv_font_flash_get_glyph_dsc(const struct _lv_font_t *font,
    lv_font_glyph_dsc_t *dsc_out, uint32_t letter, uint32_t letter_next)
{
    lv_font_flash_ctx_t *ctx = (lv_font_flash_ctx_t *)font->dsc;

    //Tab键替换为空格
    bool is_tab = (letter == '\t');
    if(is_tab) letter = ' ';

    //1. 通过cmap查找glyph_id
    uint32_t gid = flash_get_glyph_id(ctx, letter);
    if(!gid) return false;

    //2. 从loca获取字形在glyf段中的偏移
    uint32_t glyph_offset = flash_get_glyph_offset(ctx, gid);
    uint32_t next_offset = (gid < ctx->loca_count - 1) ?
        flash_get_glyph_offset(ctx, gid + 1) : ctx->glyf_length;

    //3. 从Flash中的位压缩头部解码字形参数
    const uint8_t *glyph_data = ctx->glyf_data + glyph_offset;
    const font_header_bin_t *hdr = &ctx->header;

    uint32_t adv_w;
    if(hdr->advance_width_bits == 0) {
        adv_w = hdr->default_advance_width;
    } else {
        adv_w = flash_read_bits(glyph_data, 0, hdr->advance_width_bits);
    }
    if(hdr->advance_width_format == 0) {
        adv_w *= 16;
    }

    int16_t ofs_x = (int16_t)flash_read_bits_signed(glyph_data, hdr->advance_width_bits, hdr->xy_bits);
    int16_t ofs_y = (int16_t)flash_read_bits_signed(glyph_data, hdr->advance_width_bits + hdr->xy_bits, hdr->xy_bits);
    uint16_t box_w = (uint16_t)flash_read_bits(glyph_data, hdr->advance_width_bits + 2 * hdr->xy_bits, hdr->wh_bits);
    uint16_t box_h = (uint16_t)flash_read_bits(glyph_data, hdr->advance_width_bits + 2 * hdr->xy_bits + hdr->wh_bits, hdr->wh_bits);

    //4. glyph 0是"not found"特殊字形，全零
    if(gid == 0) {
        adv_w = 0;
        ofs_x = 0;
        ofs_y = 0;
        box_w = 0;
        box_h = 0;
    }

    //5. 计算kern值
    int8_t kvalue = 0;
    if(ctx->kern_dsc) {
        uint32_t gid_next = flash_get_glyph_id(ctx, letter_next);
        if(gid_next) {
            //通过标准LVGL kern查找逻辑获取kern值
            if(ctx->kern_classes == 0) {
                //kern_pair类型
                const lv_font_fmt_txt_kern_pair_t *kdsc =
                    (const lv_font_fmt_txt_kern_pair_t *)ctx->kern_dsc;
                //简化实现：线性搜索（对于少量kern pair足够快）
                if(kdsc->glyph_ids_size == 0) {
                    const uint8_t *ids = (const uint8_t *)kdsc->glyph_ids;
                    for(uint32_t k = 0; k < kdsc->pair_cnt; k++) {
                        if(ids[k * 2] == gid && ids[k * 2 + 1] == gid_next) {
                            kvalue = ((const int8_t *)kdsc->values)[k];
                            break;
                        }
                    }
                } else {
                    const uint16_t *ids = (const uint16_t *)kdsc->glyph_ids;
                    for(uint32_t k = 0; k < kdsc->pair_cnt; k++) {
                        if(ids[k * 2] == gid && ids[k * 2 + 1] == gid_next) {
                            kvalue = ((const int8_t *)kdsc->values)[k];
                            break;
                        }
                    }
                }
            } else {
                //kern_classes类型
                const lv_font_fmt_txt_kern_classes_t *kdsc =
                    (const lv_font_fmt_txt_kern_classes_t *)ctx->kern_dsc;
                if(gid < kdsc->left_class_cnt && gid_next < kdsc->right_class_cnt) {
                    uint8_t left_class = kdsc->left_class_mapping[gid];
                    uint8_t right_class = kdsc->right_class_mapping[gid_next];
                    if(left_class > 0 && right_class > 0) {
                        kvalue = kdsc->class_pair_values[(left_class - 1) * kdsc->right_class_cnt + (right_class - 1)];
                    }
                }
            }
        }
    }

    //6. 填充dsc_out
    int32_t kv = ((int32_t)((int32_t)kvalue * ctx->kern_scale) >> 4);
    uint32_t final_adv_w = adv_w;
    if(is_tab) final_adv_w *= 2;
    final_adv_w += kv;
    final_adv_w = (final_adv_w + (1 << 3)) >> 4;

    dsc_out->adv_w = final_adv_w;
    dsc_out->box_h = box_h;
    dsc_out->box_w = box_w;
    if(is_tab) dsc_out->box_w = box_w * 2;
    dsc_out->ofs_x = ofs_x;
    dsc_out->ofs_y = ofs_y;
    dsc_out->bpp = (uint8_t)hdr->bits_per_pixel;
    dsc_out->is_placeholder = false;

    return true;
}

/**
 * 自定义get_glyph_bitmap回调
 * 从Flash中按需提取字形位图数据
 * 对于字节对齐情况直接返回Flash指针（零拷贝）
 * 对于非字节对齐情况提取到静态缓冲区
 */
static const uint8_t *lv_font_flash_get_bitmap(const struct _lv_font_t *font, uint32_t letter)
{
    lv_font_flash_ctx_t *ctx = (lv_font_flash_ctx_t *)font->dsc;

    if(letter == '\t') letter = ' ';

    //1. 查找glyph_id
    uint32_t gid = flash_get_glyph_id(ctx, letter);
    if(!gid) return NULL;

    //2. 获取字形偏移和下一个字形偏移
    uint32_t glyph_offset = flash_get_glyph_offset(ctx, gid);
    uint32_t next_offset = (gid < ctx->loca_count - 1) ?
        flash_get_glyph_offset(ctx, gid + 1) : ctx->glyf_length;

    //3. 解码头部获取box_w和box_h（用于判断空字形）
    const uint8_t *glyph_data = ctx->glyf_data + glyph_offset;
    const font_header_bin_t *hdr = &ctx->header;
    int nbits = ctx->nbits;

    uint16_t box_w = (uint16_t)flash_read_bits(glyph_data,
        hdr->advance_width_bits + 2 * hdr->xy_bits, hdr->wh_bits);
    uint16_t box_h = (uint16_t)flash_read_bits(glyph_data,
        hdr->advance_width_bits + 2 * hdr->xy_bits + hdr->wh_bits, hdr->wh_bits);

    //空字形（包括glyph 0）
    if(box_w * box_h == 0) return NULL;

    //4. 计算位图在glyf数据中的位置和大小
    int header_bytes = nbits / 8;
    int bmp_size = (int)(next_offset - glyph_offset) - header_bytes;

    if(bmp_size <= 0) return NULL;

    //安全性检查：防止缓冲区溢出
#if 1 //新增：位图超限时改为返回NULL走LVGL缺字占位，宁可缺字不可越界读（原实现静默截断，消费端按box_w/box_h读取会越界访问BSS导致花字/死机风险）
    if(bmp_size > FNT_FLASH_BMP_BUF_SIZE) {
        LV_LOG_WARN("Flash font: bitmap too large (%d > %d), glyph_id=%u",
                    bmp_size, FNT_FLASH_BMP_BUF_SIZE, gid);
        //新增：超限字形直接放弃渲染，LVGL将绘制缺字占位框
        return NULL;
    }
#else
    //新增前原实现：截断后继续写入静态缓冲区（隐患代码，保留备查）
    if(bmp_size > FNT_FLASH_BMP_BUF_SIZE) {
        LV_LOG_WARN("Flash font: bitmap too large (%d > %d), glyph_id=%u",
                    bmp_size, FNT_FLASH_BMP_BUF_SIZE, gid);
        bmp_size = FNT_FLASH_BMP_BUF_SIZE;
    }
#endif

    const uint8_t *src = ctx->glyf_data + glyph_offset + header_bytes;
    int shift = nbits % 8;

    //5. 根据字节对齐情况处理
    if(shift == 0) {
        //字节对齐：直接返回Flash指针（零拷贝！）
        return src;
    }

    //非字节对齐：用位移公式提取到静态缓冲区
    //公式：out[k] = (src[k] << shift) | (src[k+1] >> (8-shift))
    //最后一个字节只有(8-shift)个有效位，左移到MSB位置
    for(int k = 0; k < bmp_size - 1; k++) {
        s_flash_bmp_buf[k] = (src[k] << shift) | (src[k + 1] >> (8 - shift));
    }
    s_flash_bmp_buf[bmp_size - 1] = src[bmp_size - 1] << shift;

    return s_flash_bmp_buf;
}

/**
 * 从Flash解析cmap表
 * cmap结构体数组分配在RAM中（小量），数据指针指向Flash（避免RAM拷贝）
 */
static bool flash_load_cmaps(lv_font_flash_ctx_t *ctx, const uint8_t *base, uint32_t cmaps_start)
{
    //读取cmap子表数量
    uint32_t cmaps_subtables_count;
    memcpy(&cmaps_subtables_count, base + cmaps_start + 8, sizeof(uint32_t));

    //分配cmap结构体数组
    lv_font_fmt_txt_cmap_t *cmaps =
        (lv_font_fmt_txt_cmap_t *)lv_mem_alloc(cmaps_subtables_count * sizeof(lv_font_fmt_txt_cmap_t));
    if(!cmaps) return false;
    memset(cmaps, 0, cmaps_subtables_count * sizeof(lv_font_fmt_txt_cmap_t));

    ctx->cmaps = cmaps;
    ctx->cmap_num = (uint16_t)cmaps_subtables_count;

    //读取cmap_table_bin_t数组（紧跟在count后面）
    const cmap_table_bin_t *cmap_tables =
        (const cmap_table_bin_t *)(base + cmaps_start + 8 + sizeof(uint32_t));

    for(uint32_t i = 0; i < cmaps_subtables_count; i++) {
        lv_font_fmt_txt_cmap_t *cmap = &cmaps[i];

        cmap->range_start = cmap_tables[i].range_start;
        cmap->range_length = cmap_tables[i].range_length;
        cmap->glyph_id_start = cmap_tables[i].glyph_id_start;
        cmap->type = (lv_font_fmt_txt_cmap_type_t)cmap_tables[i].format_type;

        //cmap数据在Flash中的绝对位置
        const uint8_t *cmap_data_base = base + cmaps_start + cmap_tables[i].data_offset;

        switch(cmap_tables[i].format_type) {
            case LV_FONT_FMT_TXT_CMAP_FORMAT0_FULL: {
                //glyph_id_ofs_list是uint8_t数组，直接指向Flash
                cmap->glyph_id_ofs_list = cmap_data_base;
                cmap->list_length = cmap->range_length;
                break;
            }
            case LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY:
                //Tiny格式不需要额外数据
                break;
            case LV_FONT_FMT_TXT_CMAP_SPARSE_FULL:
            case LV_FONT_FMT_TXT_CMAP_SPARSE_TINY: {
                //unicode_list直接指向Flash
                uint32_t list_size = sizeof(uint16_t) * cmap_tables[i].data_entries_count;
                cmap->unicode_list = (const uint16_t *)cmap_data_base;
                cmap->list_length = cmap_tables[i].data_entries_count;

                if(cmap_tables[i].format_type == LV_FONT_FMT_TXT_CMAP_SPARSE_FULL) {
                    //glyph_id_ofs_list紧跟在unicode_list后面
                    cmap->glyph_id_ofs_list = cmap_data_base + list_size;
                }
                break;
            }
            default:
                LV_LOG_WARN("Flash font: unknown cmap format %d", cmap_tables[i].format_type);
                return false;
        }
    }
    return true;
}

/**
 * 从Flash解析kern数据
 * kern结构体分配在RAM中，数据指针指向Flash
 */
static bool flash_load_kern(lv_font_flash_ctx_t *ctx, const uint8_t *base, uint32_t kern_start)
{
    int32_t kern_length = flash_read_label(base, kern_start, "kern");
    if(kern_length < 0) return true; //无kern段不算错误

    //读取kern格式类型（跳过length+label的8字节）
    uint8_t kern_format_type;
    memcpy(&kern_format_type, base + kern_start + 8, sizeof(uint8_t));

    const uint8_t *kern_data = base + kern_start + 8 + 4; //跳过length+label(8) + format_type(1) + padding(3)

    if(kern_format_type == 0) {
        //sorted pairs
        lv_font_fmt_txt_kern_pair_t *kern_pair =
            (lv_font_fmt_txt_kern_pair_t *)lv_mem_alloc(sizeof(lv_font_fmt_txt_kern_pair_t));
        if(!kern_pair) return false;
        memset(kern_pair, 0, sizeof(lv_font_fmt_txt_kern_pair_t));

        ctx->kern_dsc = kern_pair;
        ctx->kern_classes = 0;

        uint32_t glyph_entries;
        memcpy(&glyph_entries, kern_data, sizeof(uint32_t));
        kern_data += sizeof(uint32_t);

        kern_pair->glyph_ids_size = ctx->header.glyph_id_format;
        kern_pair->pair_cnt = glyph_entries;

        //glyph_ids和values直接指向Flash
        int ids_size = (ctx->header.glyph_id_format == 0) ?
            (sizeof(int8_t) * 2 * glyph_entries) : (sizeof(int16_t) * 2 * glyph_entries);
        kern_pair->glyph_ids = kern_data;
        kern_pair->values = (const int8_t *)(kern_data + ids_size);
    }
    else if(kern_format_type == 3) {
        //class-based kerning
        lv_font_fmt_txt_kern_classes_t *kern_classes =
            (lv_font_fmt_txt_kern_classes_t *)lv_mem_alloc(sizeof(lv_font_fmt_txt_kern_classes_t));
        if(!kern_classes) return false;
        memset(kern_classes, 0, sizeof(lv_font_fmt_txt_kern_classes_t));

        ctx->kern_dsc = kern_classes;
        ctx->kern_classes = 1;

        uint16_t kern_class_mapping_length;
        uint8_t kern_table_rows;
        uint8_t kern_table_cols;

        memcpy(&kern_class_mapping_length, kern_data, sizeof(uint16_t));
        kern_data += sizeof(uint16_t);
        memcpy(&kern_table_rows, kern_data, sizeof(uint8_t));
        kern_data += sizeof(uint8_t);
        memcpy(&kern_table_cols, kern_data, sizeof(uint8_t));
        kern_data += sizeof(uint8_t);

        int kern_values_length = sizeof(int8_t) * kern_table_rows * kern_table_cols;

        //所有kern数据直接指向Flash
        kern_classes->left_class_mapping = kern_data;
        kern_classes->right_class_mapping = kern_data + kern_class_mapping_length;
        kern_classes->left_class_cnt = kern_table_rows;
        kern_classes->right_class_cnt = kern_table_cols;
        kern_classes->class_pair_values = (const int8_t *)(kern_data + kern_class_mapping_length * 2);
    }
    else {
        LV_LOG_WARN("Flash font: unknown kern format %d", kern_format_type);
        //未知kern格式不算致命错误，仅跳过kern
    }

    return true;
}

/**
 * 获取fnt文件在Flash中的物理地址
 * 参考lv_font_loader_bin.c中的lv_get_flash_phy_addr实现
 */
static uint32_t lv_font_get_flash_addr(const char *font_name)
{
    struct flash_file_info file_info;
    int ret = ui_res_flash_info_get(&file_info, (char *)font_name, "res", 1);
    if(ret != 0) {
        LV_LOG_ERROR("[lv_font] ui_res_flash_info_get failed: %s\n", font_name);
        return 0;
    }

    uint32_t phy_addr = file_info.tab[0] + file_info.offset;
    LV_LOG_INFO("[lv_font] flash phy_addr: 0x%x for %s\n", phy_addr, font_name);

    ui_res_flash_info_free(&file_info, "res");
    return phy_addr;
}

/**
 * 新增：Flash字体上下文清理辅助函数
 * 供lv_font_load_from_flash加载中途失败时调用，释放已分配的RAM资源
 * 释放链与lv_font_free()中Flash分支保持一致（kern结构体/cmaps数组/ctx本身）
 * 释放后将font->dsc置NULL：外层lv_font_free()因get_glyph_dsc未设置走fmt_txt路径，
 * 该路径对dsc==NULL有安全判断（仅free font本身），避免ctx被错当lv_font_fmt_txt_dsc_t解释
 */
static void flash_ctx_free(lv_font_flash_ctx_t *ctx, lv_font_t *font)
{
    if(NULL != ctx) {
        //释放kern结构体（数据指针指向Flash，不释放）
        if(ctx->kern_dsc) {
            lv_mem_free((void *)ctx->kern_dsc);
        }
        //释放cmap结构体数组（数据指针指向Flash，不释放）
        if(ctx->cmaps) {
            lv_mem_free(ctx->cmaps);
        }
        //释放ctx本身
        lv_mem_free(ctx);
    }
    //dsc置NULL，外层lv_font_free()走安全空路径
    if(NULL != font) {
        font->dsc = NULL;
    }
}

/**
 * Flash直接寻址加载主函数
 * 解析fnt文件的各个段，设置自定义回调
 * 所有大数据（glyph_dsc、glyph_bitmap、loca、cmap数据）保留在Flash中
 */
static bool lv_font_load_from_flash(const uint8_t *flash_base, lv_font_t *font)
{
    //分配Flash字体上下文
    lv_font_flash_ctx_t *ctx = (lv_font_flash_ctx_t *)lv_mem_alloc(sizeof(lv_font_flash_ctx_t));
    if(!ctx) return false;
    memset(ctx, 0, sizeof(lv_font_flash_ctx_t));

    font->dsc = ctx;
    ctx->flash_base = flash_base;

    /*----- 1. 解析head段 -----*/
    int32_t head_length = flash_read_label(flash_base, 0, "head");
    if(head_length < 0) {
        LV_LOG_ERROR("Flash font: head section not found");
        //新增：失败路径释放已分配的ctx，防止外层lv_font_free()释放路径错位（下同）
        flash_ctx_free(ctx, font);
        return false;
    }
    //head段数据在length(4)+label(4)之后
    memcpy(&ctx->header, flash_base + 8, sizeof(font_header_bin_t));

    //设置font基本属性
    font->base_line = -ctx->header.descent;
    font->line_height = ctx->header.ascent - ctx->header.descent;
    font->subpx = ctx->header.subpixels_mode;
    font->underline_position = ctx->header.underline_position;
    font->underline_thickness = ctx->header.underline_thickness;

    //预计算每字形头部总位数
    ctx->nbits = ctx->header.advance_width_bits + 2 * ctx->header.xy_bits + 2 * ctx->header.wh_bits;

    /*----- 2. 解析cmap段 -----*/
    uint32_t cmap_start = (uint32_t)head_length;
    int32_t cmap_length = flash_read_label(flash_base, cmap_start, "cmap");
    if(cmap_length < 0) {
        LV_LOG_ERROR("Flash font: cmap section not found");
        //新增：失败路径释放已分配的ctx，防止外层lv_font_free()释放路径错位
        flash_ctx_free(ctx, font);
        return false;
    }
    if(!flash_load_cmaps(ctx, flash_base, cmap_start)) {
        //新增：cmap解析失败路径（cmaps数组已在flash_load_cmaps内挂到ctx，可能已分配）
        flash_ctx_free(ctx, font);
        return false;
    }

    /*----- 3. 解析loca段 -----*/
    uint32_t loca_start = cmap_start + (uint32_t)cmap_length;
    int32_t loca_length = flash_read_label(flash_base, loca_start, "loca");
    if(loca_length < 0) {
        LV_LOG_ERROR("Flash font: loca section not found");
        //新增：失败路径释放已分配的ctx与cmaps，防止外层lv_font_free()释放路径错位
        flash_ctx_free(ctx, font);
        return false;
    }
    //读取loca_count（在length+label之后）
    memcpy(&ctx->loca_count, flash_base + loca_start + 8, sizeof(uint32_t));
    //loca数据紧接在count之后，直接指向Flash
    ctx->loca_data = flash_base + loca_start + 8 + sizeof(uint32_t);

    /*----- 4. 记录glyf段位置 -----*/
    uint32_t glyf_start = loca_start + (uint32_t)loca_length;
    int32_t glyf_length = flash_read_label(flash_base, glyf_start, "glyf");
    if(glyf_length < 0) {
        LV_LOG_ERROR("Flash font: glyf section not found");
        //新增：失败路径释放已分配的ctx与cmaps，防止外层lv_font_free()释放路径错位
        flash_ctx_free(ctx, font);
        return false;
    }
    //注意：loca表中的偏移是相对于glyf段起始（包含length+label的8字节头部）
    //glyph_offset[0] = 8，即第一个字形数据紧跟在头部之后
    //所以glyf_data必须指向段起始，使 offset[0]+glyf_data 正确定位
    ctx->glyf_data = flash_base + glyf_start;
    ctx->glyf_length = (uint32_t)glyf_length; //与原始read_label返回值一致

    /*----- 5. 可选：解析kern段 -----*/
    ctx->kern_scale = ctx->header.kerning_scale;
    if(ctx->header.tables_count >= 4) {
        uint32_t kern_start = glyf_start + (uint32_t)glyf_length;
        flash_load_kern(ctx, flash_base, kern_start);
    }

    /*----- 6. 设置自定义回调 -----*/
    font->get_glyph_dsc = lv_font_flash_get_glyph_dsc;
    font->get_glyph_bitmap = lv_font_flash_get_bitmap;

    //初始化glyph缓存
    ctx->cache.last_letter = 0;
    ctx->cache.last_glyph_id = 0;

    LV_LOG_INFO("Flash font loaded: %u glyphs, nbits=%d, bpp=%u, loca_fmt=%u",
                ctx->loca_count, ctx->nbits, ctx->header.bits_per_pixel,
                ctx->header.index_to_loc_format);

    return true;
}

#endif /* !LV_USE_GUIBUILDER_SIMULATOR */
