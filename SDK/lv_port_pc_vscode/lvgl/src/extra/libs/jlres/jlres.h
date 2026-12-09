/**
 * @file lv_jlres.h
 *
 */

#ifndef LV_jlres_H
#define LV_jlres_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../../lvgl.h"
#if LV_USE_jlres

// #include "gifdec.h"
#include "jljpeg_decode.h"
#include "gpu_port.h"	
#include "ui_resource.h"
/*********************
 *      DEFINES
 *********************/

// jpg切图用avi


// jpg按照普通文件解析
// png切图用带ID的res文件，仅加载区间图的数据

/**********************
 *      TYPEDEFS
 **********************/


#define JLGPU_JPG          LV_IMG_CF_RESERVED_18  // 单JPG文件_jl_jpg_t
#define JLGPU_RU           LV_IMG_CF_RESERVED_17  // _jl_ru_t

#define JLGPU_JLBUILDER    LV_IMG_CF_RESERVED_16
#define JLGPU_PNG           LV_IMG_CF_RESERVED_16

enum {
    COMPRESS_TYPE_BIN = 1,
    COMPRESS_TYPE_ZIP,
    COMPRESS_TYPE_RLE,
    COMPRESS_TYPE_ETC2,
    COMPRESS_TYPE_LZ4,
    COMPRESS_TYPE_FNT,
    COMPRESS_TYPE_JPEG,
};

typedef struct {
    // === IHDR块前导（非IHDR内容，但解析时需先读）===
    uint32_t chunk_length;  // IHDR块数据长度（固定为13，4字节大端）
    uint8_t chunk_type[4];  // IHDR块类型（固定为0x49,0x48,0x44,0x52，即"IHDR"）
    
    // === IHDR块核心数据（共13字节）===
    uint32_t width;         // 图片宽度（4字节大端）
    uint32_t height;        // 图片高度（4字节大端）
    uint8_t bit_depth;      // 位深度（1字节）：1/2/4/8/16（对应L8的8）
    uint8_t color_type;     // 颜色类型（1字节）：0=灰度(L)、2=RGB、3=索引、4=灰度+Alpha(L+A)、6=RGBA
    uint8_t compression;    // 压缩方法（1字节，固定为0）
    uint8_t filter;         // 过滤方法（1字节，固定为0）
    uint8_t interlace;      // 隔行扫描（1字节）：0=无隔行，1=Adam7隔行
    
    // === IHDR块校验（可选，解析时建议验证）===
    uint32_t crc;           // IHDR块CRC校验值（4字节大端）
} PNG_IHDR_Header;

enum {
    rle_info_ARGB8888 = 0,
    rle_info_ARGB8565,
    rle_info_ARGB1555,
    rle_info_ARGB4444,
    rle_info_RGB888,
    rle_info_RGB565,
    rle_info_AL88,
    rle_info_AL44,
    rle_info_L8,
    rle_info_A8,
};

typedef struct rle_info {
    uint32_t width;
    uint32_t height;
    uint16_t format;    //可配置项
    // 0 : ARGB8888,
    // 1 : ARGB8565
    // 2 : ARGB1555
    // 3 : ARGB4444
    // 4 : RGB888
    // 5 : RGB565
#if 0 //移植自internal 45f7cba0: 原注释编号与实际打包工具输出不一致,保留备查
    // 8 : AL88
    // 9 : AL44
    // 10 : L8
    // 11 : A8
#endif
    //移植自internal 45f7cba0: 注意：打包工具对AL88/AL44/L8/A8等格式的编号存在多种版本(顺序编号6/7/8/9、
    //注释编号8/9/10/11、GPU编号0x08/0x10~0x19)，解析时用rle_format_to_gpu()换算

    uint16_t block;  //可配置项
    // 0 : block_64x1
    // 1 : block_8x8
    // 2 : block_256x1
    // 3 : block_16x16

    uint16_t lut_format; //可配置项
    // 0 : ARGB8888
    // 1 : ARGB8565
    // 2 : RGB888
    // 3 : RGB565
    uint16_t nop; //可配置项

    uint32_t stride;		//图像每行像素字节
    uint32_t lut_addr;		//颜色表地址
    uint32_t lut_len;		//颜色表大小
    uint32_t addr;			//压缩数据地址
    uint32_t len;			//压缩数据长度
} rle_info_t;

typedef struct etc_info {
    uint32_t width;
    uint32_t height;
    uint16_t format;
// 0 : ARGB8888, 图像格式
// 1 : ARGB8565
// 2 : ARGB1555
// 3 : ARGB4444
// 4 : RGB888
// 5 : RGB565
// 6 : BT601
// 7 : BT709
// 8 : AL88
// 16 : AL44
// 17 : AL22
// 18 : L8
// 19 : L4
// 20 : L2
// 21 : L1
// 22 : A8
// 23 : A4
// 24 : A2
// 25 : A1
    uint32_t img_width;
    uint32_t img_height;
} etc_info_t;

typedef union
{
  struct
  {
    uint32_t block : 2;     // 块大小 0:BLOCK_64x1 1:BLOCK_8x8 2:BLOCK_256x1 3:BLOCK_16x16
    uint32_t has_table : 1; // 是否使用颜色表 JPEG
    uint32_t reserved : 29; // 预留
  } image;
  uint32_t reserved32;
} JLBinResourceHeaderNop;

typedef struct {
    uint8_t res_type;
    uint8_t res_compress;
    uint16_t res_crc;
    uint32_t res_size;
    JLBinResourceHeaderNop nop; // 预留字段
} JLBinResourceHeader;

typedef struct {
    char JL[2];
    uint16_t version;
    JLBinResourceHeader jl_header;
    void *resource;
} JLBinResource;

typedef struct {
    JLBinResource jl_bin_header;
    lv_img_dsc_t lv_dsc;
} jieli_builder_head_t;

typedef struct {
    struct flash_file_info info;
    struct image_file image;
} jl_head_img_data_t;


typedef struct {
    struct flash_file_info ff;
    jdec_opj * opj;
} _jl_jpg_t;

typedef struct {
    struct flash_file_info ff;
    struct image_file image;   // 切图通过其他途径改这个就好了，不用通过cache，len包含当前帧
} _jl_ru_t;

typedef struct {
    lv_img_t img;
    lv_img_dsc_t imgdsc;   
} lv_jlres_t;

extern const lv_obj_class_t lv_jlres_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * lv_jlres_create(lv_obj_t * parent);
void lv_jlres_set_src(lv_obj_t * obj, const void * src);
void lv_jlres_restart(lv_obj_t * gif);
void free_res_dsc(lv_img_dsc_t* dsc);
lv_img_dsc_t *alloc_res_dsc(char * path);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_jlres*/

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /*LV_jlres_H*/
