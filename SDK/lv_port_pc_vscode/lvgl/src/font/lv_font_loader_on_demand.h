/**
 * @file lv_font_loader_on_demand.h
 * @brief FNT字体按需加载器 - 低RAM占用版本
 *
 * 核心设计思路：
 * 1. 只加载cmap和loca索引表到RAM（约50-100KB）
 * 2. glyf位图数据保留在Flash，按需读取
 * 3. 使用位迭代器处理fnt格式的位级压缩
 *
 * 相比原生lv_font_load的优势：
 * - RAM占用从~800KB降低到~100KB
 * - 支持大字体文件
 *
 * @author 拉普兰德
 * @date 2026-03-12
 */
#if 0
#ifndef LV_FONT_LOADER_ON_DEMAND_H
#define LV_FONT_LOADER_ON_DEMAND_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stdbool.h>
#include "lv_font.h"
#include "../misc/lv_fs.h"
/*********************
 *      DEFINES
 *********************/
// LRU缓存大小（可配置，0表示禁用缓存）
#ifndef FONT_ON_DEMAND_CACHE_SIZE
#define FONT_ON_DEMAND_CACHE_SIZE 16
#endif

// 单个字形位图最大缓存大小（字节）
#ifndef FONT_ON_DEMAND_MAX_BITMAP_SIZE
#define FONT_ON_DEMAND_MAX_BITMAP_SIZE 512
#endif

/**********************
 *      TYPEDEFS
 **********************/

/**
 * @brief 位迭代器 - 用于处理glyf块中的位级压缩数据
 *
 * fnt格式的glyf块使用变长位编码，需要按位读取：
 * - advance_width_bits: 0~12位
 * - xy_bits: 0~8位
 * - wh_bits: 0~8位
 */
typedef struct {
    lv_fs_file_t *fp;       /**< 文件句柄 */
    int8_t         bit_pos; /**< 当前位位置 (7~0, -1表示需要读取新字节) */
    uint8_t        byte_value; /**< 当前字节值 */
} bit_iterator_t;

/**
 * @brief 字体头部信息（从fnt文件的head块读取）
 *
 * 对应fnt格式中的font_header_bin_t结构
 */
typedef struct {
    uint32_t version;            /**< 版本号 */
    uint16_t tables_count;       /**< 表数量 */
    uint16_t font_size;          /**< 字体大小 */
    uint16_t ascent;             /**< 上升高度 */
    int16_t  descent;            /**< 下降高度 */
    uint16_t typo_ascent;        /**< 排版上升 */
    int16_t  typo_descent;       /**< 排版下降 */
    uint16_t typo_line_gap;      /**< 排版行间距 */
    int16_t  min_y;              /**< 最小Y */
    int16_t  max_y;              /**< 最大Y */
    uint16_t default_advance_width; /**< 默认步进宽度 */
    uint16_t kerning_scale;      /**< 字距缩放 */
    uint8_t  index_to_loc_format;/**< 索引格式 (0=uint16, 1=uint32) */
    uint8_t  glyph_id_format;    /**< 字形ID格式 */
    uint8_t  advance_width_format;/**< 步进宽度格式 */
    uint8_t  bits_per_pixel;     /**< 每像素位数 */
    uint8_t  xy_bits;             /**< XY坐标位数 */
    uint8_t  wh_bits;             /**< 宽高位数 */
    uint8_t  advance_width_bits;  /**< 步进宽度位数 */
    uint8_t  compression_id;      /**< 压缩ID */
    uint8_t  subpixels_mode;      /**< 子像素模式 */
    uint8_t  padding;             /**< 填充 */
    int16_t  underline_position;  /**< 下划线位置 */
    uint16_t underline_thickness; /**< 下划线粗细 */
} font_header_on_demand_t;

/**
 * @brief 字符映射表条目（从fnt文件的cmap块读取）
 */
typedef struct {
    uint32_t data_offset;       /**< 数据偏移 */
    uint32_t range_start;       /**< 范围起始 */
    uint16_t range_length;      /**< 范围长度 */
    uint16_t glyph_id_start;    /**< 字形ID起始 */
    uint16_t data_entries_count; /**< 数据条目数 */
    uint8_t  format_type;       /**< 格式类型 */
    uint8_t  padding;           /**< 填充 */

    // 运行时数据（加载到RAM）
    uint8_t *glyph_id_ofs_list; /**< 字形ID偏移列表 */
    uint16_t *unicode_list;     /**< Unicode列表 */
} cmap_entry_on_demand_t;

/**
 * @brief LRU缓存条目
 */
typedef struct {
    uint32_t glyph_id;          /**< 字形ID */
    uint16_t bitmap_size;       /**< 位图大小 */
    uint8_t  bitmap[FONT_ON_DEMAND_MAX_BITMAP_SIZE]; /**< 位图数据 */
} glyph_cache_entry_t;

/**
 * @brief 按需加载字体上下文
 *
 * 每个字体实例对应一个上下文，包含：
 * 1. 索引数据（加载到RAM）
 * 2. 文件访问信息
 * 3. LRU缓存（可选）
 */
typedef struct {
    // ========== 固定加载到RAM的数据 ==========
    font_header_on_demand_t header;     /**< 字体头部 */
    cmap_entry_on_demand_t    *cmaps;   /**< 字符映射表数组 */
    uint32_t                  cmap_num; /**< cmap条目数量 */
    uint32_t                  *loca_table; /**< 位置索引表 */
    uint32_t                  loca_count; /**< 字形数量 */

    // ========== Flash访问信息 ==========
    uint32_t                  glyf_offset; /**< glyf块在文件中的偏移 */
    uint32_t                  glyf_length; /**< glyf块长度 */
    uint32_t                  file_size;   /**< 文件总大小 */

    // ========== 文件系统访问 ==========
    lv_fs_file_t              file;        /**< 文件句柄（保持打开状态） */
    bool                      file_opened; /**< 文件是否已打开 */

    // ========== LRU缓存 ==========
    glyph_cache_entry_t       cache[FONT_ON_DEMAND_CACHE_SIZE]; /**< 缓存数组 */
    uint8_t                   cache_next;   /**< 下一个缓存位置（循环替换） */

} lv_font_on_demand_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * @brief 加载fnt字体文件（按需加载模式）
 *
 * 只加载索引表到RAM，位图数据按需从Flash读取
 *
 * @param font_name 字体文件路径（如"storage/virfat_flash/C/36000009.fnt"）
 * @param font_out 输出的lv_font_t结构
 * @return 成功返回true，失败返回false
 */
bool lv_font_load_on_demand(const char *font_name, lv_font_t *font_out);

/**
 * @brief 释放按需加载字体资源
 *
 * @param font 字体结构
 */
void lv_font_free_on_demand(lv_font_t *font);

/**
 * @brief 预加载常用字符到缓存（可选优化）
 *
 * @param font 字体结构
 * @param unicode_list Unicode字符列表
 * @param count 字符数量
 */
void lv_font_preload_glyphs(lv_font_t *font, const uint32_t *unicode_list, uint32_t count);

/**
 * @brief 获取字体统计信息（调试用）
 *
 * @param font 字体结构
 * @param ram_usage_kb 输出RAM占用（KB）
 * @param cache_hit_rate 输出缓存命中率（百分比）
 */
void lv_font_get_stats(lv_font_t *font, uint32_t *ram_usage_kb, uint32_t *cache_hit_rate);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_FONT_LOADER_ON_DEMAND_H*/
#endif