/**
 * @file lv_font_loader_on_demand.c
 * @brief FNT字体按需加载器实现（未完成）
 *
 * @author 拉普兰德
 * @date 2026-03-12
 */
#if 0
/*********************
 *      INCLUDES
 *********************/
#include "lv_font_loader_on_demand.h"
#include "../lvgl.h"
#if LV_USE_GUIBUILDER_SIMULATOR
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#else


#endif

/*********************
 *      DEFINES
 *********************/
// 调试日志宏
#define FONT_ON_DEMAND_DEBUG 1
#ifdef FONT_ON_DEMAND_DEBUG
#define FOD_LOG(...) printf(__VA_ARGS__)
#else
#define FOD_LOG(...)
#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

/**
 * @brief 初始化位迭代器
 */
static bit_iterator_t init_bit_iterator(lv_fs_file_t *fp)
{
    bit_iterator_t it;
    it.fp = fp;
    it.bit_pos = -1;
    it.byte_value = 0;
    return it;
}

/**
 * @brief 从文件中读取指定位数（无符号）
 *
 * @param it 位迭代器
 * @param n_bits 要读取的位数
 * @param res 文件操作结果
 * @return 读取到的值
 */
static unsigned int read_bits(bit_iterator_t *it, int n_bits, lv_fs_res_t *res)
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

/**
 * @brief 从文件中读取指定位数（有符号）
 *
 * @param it 位迭代器
 * @param n_bits 要读取的位数
 * @param res 文件操作结果
 * @return 读取到的值
 */
static int read_bits_signed(bit_iterator_t *it, int n_bits, lv_fs_res_t *res)
{
    unsigned int value = read_bits(it, n_bits, res);
    if(value & (1 << (n_bits - 1))) {
        value |= ~0u << n_bits;
    }
    return value;
}

/**
 * @brief 读取fnt文件的标签块（如"head", "cmap", "loca", "glyf"）
 *
 * fnt文件格式：每个块以4字节长度 + 4字节标签开头
 *
 * @param fp 文件句柄
 * @param start 起始位置
 * @param label 期望的标签（如"head"）
 * @return 成功返回块长度，失败返回-1
 */
static int read_label(lv_fs_file_t *fp, uint32_t start, const char *label)
{
    lv_fs_res_t res;
    uint32_t length;
    char buf[4];

    res = lv_fs_seek(fp, start, LV_FS_SEEK_SET);
    if(res != LV_FS_RES_OK) {
        FOD_LOG("[FOD] seek failed at offset %u\n", start);
        return -1;
    }

    uint32_t br;
    res = lv_fs_read(fp, &length, 4, &br);
    if(res != LV_FS_RES_OK || br != 4) {
        FOD_LOG("[FOD] read length failed\n");
        return -1;
    }

    res = lv_fs_read(fp, buf, 4, &br);
    if(res != LV_FS_RES_OK || br != 4) {
        FOD_LOG("[FOD] read label failed\n");
        return -1;
    }

    if(memcmp(label, buf, 4) != 0) {
        FOD_LOG("[FOD] label mismatch: expected %.4s, got %.4s\n", label, buf);
        return -1;
    }

    return length;
}

/**
 * @brief 加载cmap表（字符映射表）到RAM
 *
 * cmap表用于将unicode字符映射到glyph_id
 *
 * @param fp 文件句柄
 * @param ctx 字体上下文
 * @param cmaps_start cmap块的起始位置
 * @return 成功返回cmap块长度，失败返回-1
 */
static int32_t load_cmaps(lv_fs_file_t *fp, lv_font_on_demand_t *ctx, uint32_t cmaps_start)
{
    lv_fs_res_t res;
    int32_t cmaps_length = read_label(fp, cmaps_start, "cmap");
    if(cmaps_length < 0) {
        FOD_LOG("[FOD] cmap label not found\n");
        return -1;
    }

    uint32_t cmaps_subtables_count;
    uint32_t br;
    res = lv_fs_read(fp, &cmaps_subtables_count, sizeof(uint32_t), &br);
    if(res != LV_FS_RES_OK || br != sizeof(uint32_t)) {
        FOD_LOG("[FOD] read cmap count failed\n");
        return -1;
    }

    FOD_LOG("[FOD] cmap subtables count: %u\n", cmaps_subtables_count);

    // 分配cmap数组
    ctx->cmaps = (cmap_entry_on_demand_t *)lv_mem_alloc(
        cmaps_subtables_count * sizeof(cmap_entry_on_demand_t));
    if(!ctx->cmaps) {
        FOD_LOG("[FOD] alloc cmaps failed\n");
        return -1;
    }
    memset(ctx->cmaps, 0, cmaps_subtables_count * sizeof(cmap_entry_on_demand_t));
    ctx->cmap_num = cmaps_subtables_count;

    // 读取cmap表头信息
    for(uint32_t i = 0; i < cmaps_subtables_count; i++) {
        cmap_entry_on_demand_t *cmap = &ctx->cmaps[i];

        // 读取cmap条目
        uint8_t temp_buf[20];
        res = lv_fs_seek(fp, cmaps_start + 8 + i * 20, LV_FS_SEEK_SET);
        if(res != LV_FS_RES_OK) {
            goto error;
        }

        res = lv_fs_read(fp, temp_buf, 20, &br);
        if(res != LV_FS_RES_OK || br != 20) {
            goto error;
        }

        // 解析cmap条目
        cmap->data_offset = *((uint32_t*)(temp_buf + 0));
        cmap->range_start = *((uint32_t*)(temp_buf + 4));
        cmap->range_length = *((uint16_t*)(temp_buf + 8));
        cmap->glyph_id_start = *((uint16_t*)(temp_buf + 10));
        cmap->data_entries_count = *((uint16_t*)(temp_buf + 12));
        cmap->format_type = temp_buf[14];

        FOD_LOG("[FOD] cmap[%u]: range=0x%04X-0x%04X, type=%d, entries=%u\n",
            i, cmap->range_start, cmap->range_start + cmap->range_length,
            cmap->format_type, cmap->data_entries_count);
    }

    // 读取cmap数据到RAM
    for(uint32_t i = 0; i < cmaps_subtables_count; i++) {
        cmap_entry_on_demand_t *cmap = &ctx->cmaps[i];
        uint32_t data_pos = cmaps_start + 8 + cmaps_subtables_count * 20 + cmap->data_offset;

        res = lv_fs_seek(fp, data_pos, LV_FS_SEEK_SET);
        if(res != LV_FS_RES_OK) {
            goto error;
        }

        switch(cmap->format_type) {
            case 0: // FORMAT0_FULL
            {
                uint32_t ids_size = sizeof(uint8_t) * cmap->data_entries_count;
                cmap->glyph_id_ofs_list = (uint8_t *)lv_mem_alloc(ids_size);
                if(!cmap->glyph_id_ofs_list) {
                    FOD_LOG("[FOD] alloc glyph_id_ofs_list failed\n");
                    goto error;
                }
                res = lv_fs_read(fp, cmap->glyph_id_ofs_list, ids_size, &br);
                if(res != LV_FS_RES_OK || br != ids_size) {
                    lv_mem_free(cmap->glyph_id_ofs_list);
                    cmap->glyph_id_ofs_list = NULL;
                    goto error;
                }
                break;
            }
            case 1: // FORMAT0_TINY
                // 无需额外数据
                break;
            case 2: // SPARSE_FULL
            {
                uint32_t list_size = sizeof(uint16_t) * cmap->data_entries_count;
                cmap->unicode_list = (uint16_t *)lv_mem_alloc(list_size);
                if(!cmap->unicode_list) {
                    FOD_LOG("[FOD] alloc unicode_list failed\n");
                    goto error;
                }
                res = lv_fs_read(fp, cmap->unicode_list, list_size, &br);
                if(res != LV_FS_RES_OK || br != list_size) {
                    lv_mem_free(cmap->unicode_list);
                    cmap->unicode_list = NULL;
                    goto error;
                }

                // 读取glyph_id_ofs_list
                uint32_t ofs_size = sizeof(uint16_t) * cmap->range_length;
                cmap->glyph_id_ofs_list = (uint8_t *)lv_mem_alloc(ofs_size);
                if(!cmap->glyph_id_ofs_list) {
                    lv_mem_free(cmap->unicode_list);
                    cmap->unicode_list = NULL;
                    goto error;
                }
                res = lv_fs_read(fp, cmap->glyph_id_ofs_list, ofs_size, &br);
                if(res != LV_FS_RES_OK || br != ofs_size) {
                    lv_mem_free(cmap->unicode_list);
                    lv_mem_free(cmap->glyph_id_ofs_list);
                    cmap->unicode_list = NULL;
                    cmap->glyph_id_ofs_list = NULL;
                    goto error;
                }
                break;
            }
            case 3: // SPARSE_TINY
            {
                uint32_t list_size = sizeof(uint16_t) * cmap->data_entries_count;
                cmap->unicode_list = (uint16_t *)lv_mem_alloc(list_size);
                if(!cmap->unicode_list) {
                    goto error;
                }
                res = lv_fs_read(fp, cmap->unicode_list, list_size, &br);
                if(res != LV_FS_RES_OK || br != list_size) {
                    lv_mem_free(cmap->unicode_list);
                    cmap->unicode_list = NULL;
                    goto error;
                }
                break;
            }
            default:
                // 新增：遇到未知格式时，跳过该条目但继续加载
                // 某些fnt文件可能包含扩展格式，我们无法处理但不应导致整体失败
                FOD_LOG("[FOD] unknown cmap format type: %d at index %u, skipping\n",
                    cmap->format_type, (unsigned int)i);
                // 将该条目标记为空，后续find_glyph时会跳过
                cmap->format_type = 0xFF; // 标记为无效格式
                cmap->range_length = 0;
                cmap->data_entries_count = 0;
                cmap->glyph_id_ofs_list = NULL;
                cmap->unicode_list = NULL;
                break;
        }
    }

    return cmaps_length;

error:
    // 清理已分配的内存
    for(uint32_t i = 0; i < cmaps_subtables_count; i++) {
        if(ctx->cmaps[i].glyph_id_ofs_list) {
            lv_mem_free(ctx->cmaps[i].glyph_id_ofs_list);
        }
        if(ctx->cmaps[i].unicode_list) {
            lv_mem_free(ctx->cmaps[i].unicode_list);
        }
    }
    lv_mem_free(ctx->cmaps);
    ctx->cmaps = NULL;
    return -1;
}

/**
 * @brief 加载loca表（位置索引表）到RAM
 *
 * loca表用于记录每个glyph在glyf块中的偏移位置
 *
 * @param fp 文件句柄
 * @param ctx 字体上下文
 * @param loca_start loca块的起始位置
 * @param header 字体头部
 * @return 成功返回loca块长度，失败返回-1
 */
static int32_t load_loca(lv_fs_file_t *fp, lv_font_on_demand_t *ctx,
                         uint32_t loca_start, font_header_on_demand_t *header)
{
    lv_fs_res_t res;
    int32_t loca_length = read_label(fp, loca_start, "loca");
    if(loca_length < 0) {
        FOD_LOG("[FOD] loca label not found\n");
        return -1;
    }

    uint32_t loca_count;
    uint32_t br;
    res = lv_fs_read(fp, &loca_count, sizeof(uint32_t), &br);
    if(res != LV_FS_RES_OK || br != sizeof(uint32_t)) {
        FOD_LOG("[FOD] read loca count failed\n");
        return -1;
    }

    FOD_LOG("[FOD] loca count: %u\n", loca_count);

    // 分配loca表（+1是为了方便计算最后一个glyph的大小）
    ctx->loca_table = (uint32_t *)lv_mem_alloc(sizeof(uint32_t) * (loca_count + 1));
    if(!ctx->loca_table) {
        FOD_LOG("[FOD] alloc loca_table failed\n");
        return -1;
    }
    ctx->loca_count = loca_count;

    // 根据index_to_loc_format读取loca表
    if(header->index_to_loc_format == 0) {
        // uint16格式
        for(uint32_t i = 0; i < loca_count; i++) {
            uint16_t offset;
            res = lv_fs_read(fp, &offset, sizeof(uint16_t), &br);
            if(res != LV_FS_RES_OK || br != sizeof(uint16_t)) {
                lv_mem_free(ctx->loca_table);
                ctx->loca_table = NULL;
                return -1;
            }
            ctx->loca_table[i] = offset;
        }
        // 设置最后一项
        ctx->loca_table[loca_count] = loca_length;
    } else if(header->index_to_loc_format == 1) {
        // uint32格式
        res = lv_fs_read(fp, ctx->loca_table, loca_count * sizeof(uint32_t), &br);
        if(res != LV_FS_RES_OK || br != loca_count * sizeof(uint32_t)) {
            lv_mem_free(ctx->loca_table);
            ctx->loca_table = NULL;
            return -1;
        }
        // 设置最后一项
        ctx->loca_table[loca_count] = loca_length;
    } else {
        FOD_LOG("[FOD] unknown index_to_loc_format: %d\n", header->index_to_loc_format);
        lv_mem_free(ctx->loca_table);
        ctx->loca_table = NULL;
        return -1;
    }

    FOD_LOG("[FOD] loca loaded, size = %u glyphs\n", loca_count);

    return loca_length;
}

/**
 * @brief 在cmap表中查找unicode对应的glyph_id
 *
 * @param ctx 字体上下文
 * @param unicode_letter unicode字符
 * @return glyph_id，失败返回0xFFFF
 */
static uint32_t find_glyph_id(lv_font_on_demand_t *ctx, uint32_t unicode_letter)
{
    for(uint32_t i = 0; i < ctx->cmap_num; i++) {
        cmap_entry_on_demand_t *cmap = &ctx->cmaps[i];

        // 新增：跳过无效格式的cmap条目（format_type = 0xFF 或 range_length = 0）
        if(cmap->format_type == 0xFF || cmap->range_length == 0) {
            continue;
        }

        if(unicode_letter >= cmap->range_start &&
           unicode_letter < cmap->range_start + cmap->range_length) {

            uint32_t idx = unicode_letter - cmap->range_start;

            switch(cmap->format_type) {
                case 0: // FORMAT0_FULL
                    return cmap->glyph_id_start + cmap->glyph_id_ofs_list[idx];
                case 1: // FORMAT0_TINY
                    return cmap->glyph_id_start + idx;
                case 2: // SPARSE_FULL
                    // 需要在unicode_list中查找
                    for(uint16_t j = 0; j < cmap->data_entries_count; j++) {
                        if(cmap->unicode_list[j] == unicode_letter) {
                            return cmap->glyph_id_start + cmap->glyph_id_ofs_list[j];
                        }
                    }
                    break;
                case 3: // SPARSE_TINY
                    for(uint16_t j = 0; j < cmap->data_entries_count; j++) {
                        if(cmap->unicode_list[j] == unicode_letter) {
                            return cmap->glyph_id_start + j;
                        }
                    }
                    break;
            }
            break;
        }
    }
    return 0xFFFF; // 未找到
}

// 统计信息（用于调试）
static uint32_t g_cache_hits = 0;
static uint32_t g_cache_misses = 0;

/**********************
 *   FONT CALLBACKS
 **********************/

/**
 * @brief 按需获取字形描述符
 *
 * 每次LVGL需要渲染字符时调用此函数
 * 从Flash中读取字形描述符信息
 */
static bool font_on_demand_get_glyph_dsc(const lv_font_t *font,
                                         lv_font_glyph_dsc_t *dsc_out,
                                         uint32_t unicode_letter,
                                         uint32_t unicode_letter_next)
{
    lv_font_on_demand_t *ctx = (lv_font_on_demand_t *)font->dsc;

    // 查找glyph_id
    uint32_t glyph_id = find_glyph_id(ctx, unicode_letter);
    if(glyph_id == 0xFFFF || glyph_id >= ctx->loca_count) {
        return false;
    }

    // 获取glyf块内的偏移
    uint32_t offset = ctx->loca_table[glyph_id];
    uint32_t next_offset = ctx->loca_table[glyph_id + 1];

    if(offset == next_offset) {
        // 空字形（没有位图数据）
        dsc_out->adv_w = 0;
        dsc_out->box_w = 0;
        dsc_out->box_h = 0;
        dsc_out->ofs_x = 0;
        dsc_out->ofs_y = 0;
        dsc_out->bpp = ctx->header.bits_per_pixel;
        return true;
    }

    // 从Flash读取glyph描述符
    lv_fs_res_t res;
    res = lv_fs_seek(&ctx->file, ctx->glyf_offset + offset, LV_FS_SEEK_SET);
    if(res != LV_FS_RES_OK) {
        FOD_LOG("[FOD] seek to glyf offset %u failed\n", offset);
        return false;
    }

    bit_iterator_t bit_it = init_bit_iterator(&ctx->file);

    // 读取advance_width
    if(ctx->header.advance_width_bits == 0) {
        dsc_out->adv_w = ctx->header.default_advance_width;
    } else {
        dsc_out->adv_w = read_bits(&bit_it, ctx->header.advance_width_bits, &res);
        if(res != LV_FS_RES_OK) {
            return false;
        }
    }

    if(ctx->header.advance_width_format == 0) {
        dsc_out->adv_w *= 16;
    }

    // 读取ofs_x
    dsc_out->ofs_x = read_bits_signed(&bit_it, ctx->header.xy_bits, &res);
    if(res != LV_FS_RES_OK) {
        return false;
    }

    // 读取ofs_y
    dsc_out->ofs_y = read_bits_signed(&bit_it, ctx->header.xy_bits, &res);
    if(res != LV_FS_RES_OK) {
        return false;
    }

    // 读取box_w
    dsc_out->box_w = read_bits(&bit_it, ctx->header.wh_bits, &res);
    if(res != LV_FS_RES_OK) {
        return false;
    }

    // 读取box_h
    dsc_out->box_h = read_bits(&bit_it, ctx->header.wh_bits, &res);
    if(res != LV_FS_RES_OK) {
        return false;
    }

    dsc_out->bpp = ctx->header.bits_per_pixel;

    return true;
}

/**
 * @brief 按需获取字形位图数据
 *
 * 每次LVGL需要渲染字符时调用此函数
 * 从Flash中读取位图数据，并使用LRU缓存
 */
static const uint8_t *font_on_demand_get_bitmap(const lv_font_t *font, uint32_t unicode_letter)
{
    lv_font_on_demand_t *ctx = (lv_font_on_demand_t *)font->dsc;

    // 查找glyph_id
    uint32_t glyph_id = find_glyph_id(ctx, unicode_letter);
    if(glyph_id == 0xFFFF || glyph_id >= ctx->loca_count) {
        return NULL;
    }

    // 检查缓存
#if FONT_ON_DEMAND_CACHE_SIZE > 0
    for(uint8_t i = 0; i < FONT_ON_DEMAND_CACHE_SIZE; i++) {
        if(ctx->cache[i].glyph_id == glyph_id) {
            g_cache_hits++;
            return ctx->cache[i].bitmap;
        }
    }
    g_cache_misses++;
#endif

    // 获取glyf块内的偏移
    uint32_t offset = ctx->loca_table[glyph_id];
    uint32_t next_offset = ctx->loca_table[glyph_id + 1];

    if(offset == next_offset) {
        return NULL; // 空字形
    }

    // 从Flash读取位图数据
    lv_fs_res_t res;
    res = lv_fs_seek(&ctx->file, ctx->glyf_offset + offset, LV_FS_SEEK_SET);
    if(res != LV_FS_RES_OK) {
        FOD_LOG("[FOD] seek to glyf offset %u failed\n", offset);
        return NULL;
    }

    bit_iterator_t bit_it = init_bit_iterator(&ctx->file);

    // 跳过描述符部分
    int nbits = ctx->header.advance_width_bits +
                2 * ctx->header.xy_bits +
                2 * ctx->header.wh_bits;
    read_bits(&bit_it, nbits, &res);
    if(res != LV_FS_RES_OK) {
        return NULL;
    }

    // 计算位图大小
    int desc_bytes = (nbits + 7) / 8;
    uint32_t bmp_size = next_offset - offset - desc_bytes;

    if(bmp_size > FONT_ON_DEMAND_MAX_BITMAP_SIZE) {
        FOD_LOG("[FOD] bitmap too large: %u bytes\n", bmp_size);
        bmp_size = FONT_ON_DEMAND_MAX_BITMAP_SIZE;
    }

    // 读取位图数据
    uint8_t *bitmap = NULL;
#if FONT_ON_DEMAND_CACHE_SIZE > 0
    // 使用缓存
    uint8_t cache_idx = ctx->cache_next;
    bitmap = ctx->cache[cache_idx].bitmap;
    ctx->cache[cache_idx].glyph_id = glyph_id;
    ctx->cache[cache_idx].bitmap_size = bmp_size;
    ctx->cache_next = (cache_idx + 1) % FONT_ON_DEMAND_CACHE_SIZE;
#else
    // 临时缓冲区（需要调用者尽快使用）
    static uint8_t temp_bitmap[FONT_ON_DEMAND_MAX_BITMAP_SIZE];
    bitmap = temp_bitmap;
#endif

    if(nbits % 8 == 0) {
        // 快速路径：字节对齐
        uint32_t br;
        res = lv_fs_read(&ctx->file, bitmap, bmp_size, &br);
        if(res != LV_FS_RES_OK || br != bmp_size) {
            FOD_LOG("[FOD] read bitmap failed\n");
            return NULL;
        }
    } else {
        // 慢速路径：需要位对齐
        for(uint32_t i = 0; i < bmp_size - 1; i++) {
            bitmap[i] = read_bits(&bit_it, 8, &res);
            if(res != LV_FS_RES_OK) {
                return NULL;
            }
        }
        // 最后一个字节
        bitmap[bmp_size - 1] = read_bits(&bit_it, 8 - nbits % 8, &res);
        if(res != LV_FS_RES_OK) {
            return NULL;
        }
        // 左移对齐
        bitmap[bmp_size - 1] = bitmap[bmp_size - 1] << (nbits % 8);
    }

    return bitmap;
}

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/**
 * @brief 加载fnt字体文件（按需加载模式）
 */
bool lv_font_load_on_demand(const char *font_name, lv_font_t *font_out)
{
    if(!font_name || !font_out) {
        FOD_LOG("[FOD] invalid parameters\n");
        return false;
    }

    // 分配字体上下文
    lv_font_on_demand_t *ctx = (lv_font_on_demand_t *)lv_mem_alloc(sizeof(lv_font_on_demand_t));
    if(!ctx) {
        FOD_LOG("[FOD] alloc context failed\n");
        return false;
    }
    memset(ctx, 0, sizeof(lv_font_on_demand_t));

    // 打开文件（保持打开状态）
    char full_path[LV_FS_MAX_PATH_LENGTH];
    snprintf(full_path, sizeof(full_path), "P:%s", font_name);
    lv_fs_res_t res = lv_fs_open(&ctx->file, full_path, LV_FS_MODE_RD);
    if(res != LV_FS_RES_OK) {
        FOD_LOG("[FOD] open file failed: %s\n", full_path);
        lv_mem_free(ctx);
        return false;
    }
    ctx->file_opened = true;

    // 读取头部
    int32_t header_length = read_label(&ctx->file, 0, "head");
    if(header_length < 0) {
        FOD_LOG("[FOD] head label not found\n");
        goto error;
    }

    uint32_t br;
    res = lv_fs_read(&ctx->file, &ctx->header, sizeof(font_header_on_demand_t), &br);
    if(res != LV_FS_RES_OK || br != sizeof(font_header_on_demand_t)) {
        FOD_LOG("[FOD] read header failed\n");
        goto error;
    }

    FOD_LOG("[FOD] font loaded: size=%d, ascent=%d, descent=%d, bpp=%d\n",
        ctx->header.font_size, ctx->header.ascent, ctx->header.descent,
        ctx->header.bits_per_pixel);

    // 加载cmap
    uint32_t cmaps_start = header_length;
    int32_t cmaps_length = load_cmaps(&ctx->file, ctx, cmaps_start);
    if(cmaps_length < 0) {
        goto error;
    }

    // 加载loca
    uint32_t loca_start = cmaps_start + cmaps_length;
    int32_t loca_length = load_loca(&ctx->file, ctx, loca_start, &ctx->header);
    if(loca_length < 0) {
        goto error;
    }

    // 记录glyf块位置
    ctx->glyf_offset = loca_start + loca_length;
    ctx->glyf_length = read_label(&ctx->file, ctx->glyf_offset, "glyf");
    if(ctx->glyf_length < 0) {
        FOD_LOG("[FOD] glyf label not found\n");
        goto error;
    }

    FOD_LOG("[FOD] glyf offset=%u, length=%u\n", ctx->glyf_offset, ctx->glyf_length);

    // 初始化统计
    g_cache_hits = 0;
    g_cache_misses = 0;

    // 填充lv_font_t结构
    font_out->dsc = ctx;
    font_out->get_glyph_dsc = font_on_demand_get_glyph_dsc;
    font_out->get_glyph_bitmap = font_on_demand_get_bitmap;
    font_out->line_height = ctx->header.ascent - ctx->header.descent;
    font_out->base_line = -ctx->header.descent;
    font_out->subpx = ctx->header.subpixels_mode;
    font_out->underline_position = ctx->header.underline_position;
    font_out->underline_thickness = ctx->header.underline_thickness;

    FOD_LOG("[FOD] font loaded successfully!\n");
    return true;

error:
    lv_font_free_on_demand(font_out);
    return false;
}

/**
 * @brief 释放按需加载字体资源
 */
void lv_font_free_on_demand(lv_font_t *font)
{
    if(!font || !font->dsc) {
        return;
    }

    lv_font_on_demand_t *ctx = (lv_font_on_demand_t *)font->dsc;

    // 关闭文件
    if(ctx->file_opened) {
        lv_fs_close(&ctx->file);
    }

    // 释放cmap数据
    if(ctx->cmaps) {
        for(uint32_t i = 0; i < ctx->cmap_num; i++) {
            if(ctx->cmaps[i].glyph_id_ofs_list) {
                lv_mem_free(ctx->cmaps[i].glyph_id_ofs_list);
            }
            if(ctx->cmaps[i].unicode_list) {
                lv_mem_free(ctx->cmaps[i].unicode_list);
            }
        }
        lv_mem_free(ctx->cmaps);
    }

    // 释放loca表
    if(ctx->loca_table) {
        lv_mem_free(ctx->loca_table);
    }

    // 释放上下文
    lv_mem_free(ctx);
    font->dsc = NULL;
}

/**
 * @brief 预加载常用字符到缓存（可选优化）
 */
void lv_font_preload_glyphs(lv_font_t *font, const uint32_t *unicode_list, uint32_t count)
{
    if(!font || !unicode_list || count == 0) {
        return;
    }

    // 通过调用get_bitmap来预热缓存
    for(uint32_t i = 0; i < count; i++) {
        font->get_glyph_bitmap(font, unicode_list[i]);
    }
}

/**
 * @brief 获取字体统计信息（调试用）
 */
void lv_font_get_stats(lv_font_t *font, uint32_t *ram_usage_kb, uint32_t *cache_hit_rate)
{
    if(!font || !font->dsc) {
        if(ram_usage_kb) *ram_usage_kb = 0;
        if(cache_hit_rate) *cache_hit_rate = 0;
        return;
    }

    lv_font_on_demand_t *ctx = (lv_font_on_demand_t *)font->dsc;

    // 计算RAM占用
    uint32_t ram_usage = sizeof(lv_font_on_demand_t);

    if(ctx->cmaps) {
        ram_usage += ctx->cmap_num * sizeof(cmap_entry_on_demand_t);
        for(uint32_t i = 0; i < ctx->cmap_num; i++) {
            if(ctx->cmaps[i].glyph_id_ofs_list) {
                ram_usage += ctx->cmaps[i].data_entries_count; // uint8
            }
            if(ctx->cmaps[i].unicode_list) {
                ram_usage += ctx->cmaps[i].data_entries_count * sizeof(uint16_t);
            }
        }
    }

    if(ctx->loca_table) {
        ram_usage += (ctx->loca_count + 1) * sizeof(uint32_t);
    }

    if(ram_usage_kb) {
        *ram_usage_kb = (ram_usage + 1023) / 1024;
    }

    // 计算缓存命中率
    if(cache_hit_rate) {
        uint32_t total = g_cache_hits + g_cache_misses;
        if(total > 0) {
            *cache_hit_rate = (g_cache_hits * 100) / total;
        } else {
            *cache_hit_rate = 0;
        }
    }
}
#endif