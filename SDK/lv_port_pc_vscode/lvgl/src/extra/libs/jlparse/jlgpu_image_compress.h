#ifndef __JLGPU_IMAGE_COMPRESS_H__
#define __JLGPU_IMAGE_COMPRESS_H__

#include "generic/typedef.h"


enum JLGPU_COMPRESS_FORMAT {
    JLGPU_COMPRESS_FORMAT_A8,       //A8
    JLGPU_COMPRESS_FORMAT_ARGB8565, //G3B5 R5G3 A8
    JLGPU_COMPRESS_FORMAT_ARGB8888, //B8 G8 R8 A8
};

struct compress_info {
    u8 *compress_buf;   // buffer地址
    u32 compress_size;  // buffer大小
    u8 compress_mode;   // 压缩方式
};

/* ------------------------------------------------------------------------------------*/
/**
 * @brief 行数据进入回调
 *
 * @param width         图像宽度
 * @param bpp           像素位深
 * @param h             图像分块起始行序号，从0开始
 * @param height        图像分块高度
 * @param line_buf      行buffer指针
 * @param line_buf_size 行buffer大小
 * @note
 */
/* ------------------------------------------------------------------------------------*/
typedef int (*LineInCallback)(int width, int bpp, int h, int height, u8 **line_buf, int *line_buf_size);
/* ------------------------------------------------------------------------------------*/
/**
 * @brief 行数据退出回调，表示输入数据已处理完，与进入回调对应，主要是用于释放资源等操作
 *
 * @param width         图像宽度
 * @param bpp           像素位深
 * @param h             图像分块起始行序号，从0开始
 * @param height        图像分块高度
 * @param line_buf      行buffer指针
 * @param line_buf_size 行buffer大小
 * @note
 */
/* ------------------------------------------------------------------------------------*/
typedef int (*LineOutCallback)(int width, int bpp, int h, int height, u8 **line_buf, int *line_buf_size);

/* ------------------------------------------------------------------------------------*/
/**
 * @brief 图像压缩
 *
 * @param width         图像宽度
 * @param height        图像高度
 * @param format        压缩格式
 * @param perf_opt      性能优化
 * @param inBuf         行buffer指针
 * @param inSize        行buffer大小
 * @param in_callback   分块buffer进入回调
 * @param out_callback  分块buffer退出回调
 * @param initial_size  输出buffer初始大小
 * @param increase_size 输出buffer增长步进(buffer不足会自动增长)
 * @param compress_info 压缩信息
 * @note
 */
/* ------------------------------------------------------------------------------------*/
int jlgpu_image_compress(int width, int height, enum JLGPU_COMPRESS_FORMAT format, int perf_opt, u8 *inBuf, int inSize, LineInCallback in_callback, LineOutCallback out_callback, int initial_size, int increase_size, struct compress_info *compress_info);

#endif
