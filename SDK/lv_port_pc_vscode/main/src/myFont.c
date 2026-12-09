#include "../../lvgl/lvgl.h"
#include "res/resfile.h"

// 【金山文档 | WPS云文档】 更新字库步骤
// https://www.kdocs.cn/l/ckqU56AWc49k

#if 1 //直接寻址
static uint8_t *__user_font_getdata(int offset, int size){
    //如字模保存在SPI FLASH, SPIFLASH_Read(__g_font_buf,offset,size);
    //如字模已加载到SDRAM,直接返回偏移地址即可如:return (uint8_t*)(sdram_fontddr+offset);
    static uint32_t  file_addr=0;
    if(!file_addr){
// 方法1
#if 0 // 自定义FLASH地址分区，0x1234为FLASH物理地址，文件传输更新需要自己手动处理
        file_addr = sdfile_flash_addr2cpu_addr(0x1234);
// 方法2
#else // 文件系统取基地址，注意myFont.bin不支持文件传输更新，只能用默认烧录的文件，否则会乱，
//因为直接寻方法找要保证数据连续性
        char * path = "storage/virfat_flash/C/myFont.bin";
        struct flash_file_info ui_resfile_info;
        int ret = ui_res_flash_info_get(&ui_resfile_info, path, "res", 1);
        if(!ret){
            file_addr = ui_resfile_info.tab[0] + ui_resfile_info.offset;//计算文件的物理地址
            ui_res_flash_info_free(&ui_resfile_info, "res");    
            printf("111打开外部字库 %s 成功 %x", path, file_addr);   
            put_buf(file_addr, 64);     
        } else {
            printf("打开外部字库 %s 失败", path);   
            file_addr = 0;
            return 0;

       }
#endif
    }
    if(offset<0)offset=0;
    int addr = file_addr + offset;
    return addr;//__g_font_buf;
}


#else //文件流形式，支持替换bin更新

// 全局缓冲区，用于存储从文件中读取的字模数据
static uint8_t __g_font_buf[216];

// 文件路径，假设字模数据存储在 font.bin 文件中
static const char *FONT_FILE_PATH = "storage/virfat_flash/C/myFont.bin";

// 全局文件句柄，初始化为 NULL
static FILE *__g_font_file = NULL;

/**
 * @brief 初始化文件句柄
 * @return 成功返回 0，失败返回 -1
 */
static int __user_font_init() {
    if (__g_font_file != NULL) {
        return 0; // 已经初始化
    }

    __g_font_file = fopen(FONT_FILE_PATH, "rb");
    if (!__g_font_file) {
        perror("Failed to open font file");
        return -1;
    }
    return 0;
}

/**
 * @brief 关闭文件句柄
 */
static void __user_font_deinit() {
    if (__g_font_file != NULL) {
        fclose(__g_font_file);
        __g_font_file = NULL;
    }
}

/**
 * @brief 从文件中读取字模数据
 * @param offset 数据偏移量
 * @param size 需要读取的数据大小
 * @return 返回数据缓冲区的指针，如果读取失败则返回 NULL
 */
static uint8_t *__user_font_getdata(int offset, int size) {
    if (__g_font_file == NULL) {
        if (__user_font_init() != 0) {
            return NULL;
        }
    }

    // 定位到指定偏移量
    if (fseek(__g_font_file, offset, SEEK_SET) != 0) {
        perror("Failed to seek font file");
        return NULL;
    }

    // 读取数据到缓冲区
    size_t bytes_read = fread(__g_font_buf, 1, size, __g_font_file);
    if (bytes_read != size) {
        perror("Failed to read font data");
        return NULL;
    }

    return __g_font_buf;
}


#endif






















/*
*---------------------------------------------------------------
*                        Lvgl Font Tool                         
*                                                               
* 注:使用unicode编码                                              
* 注:本字体文件由Lvgl Font Tool V0.4 生成                          
* 作者:阿里(qq:617622104)                                         
*---------------------------------------------------------------
*/


#include "lvgl.h"


typedef struct{
    uint16_t min;
    uint16_t max;
    uint8_t  bpp;
    uint8_t  reserved[3];
}x_header_t;
typedef struct{
    uint32_t pos;
}x_table_t;
typedef struct{
    uint8_t adv_w;
    uint8_t box_w;
    uint8_t box_h;
    int8_t  ofs_x;
    int8_t  ofs_y;
    uint8_t r;
}glyph_dsc_t;


static x_header_t __g_xbf_hd = {
    .min = 0x0009,
    .max = 0xffe5,
    .bpp = 2,
};


//static uint8_t __g_font_buf[600];//如bin文件存在SPI FLASH可使用此buff


// static uint8_t *__user_font_getdata(int offset, int size){
//     //如字模保存在SPI FLASH, SPIFLASH_Read(__g_font_buf,offset,size);
//     //如字模已加载到SDRAM,直接返回偏移地址即可如:return (uint8_t*)(sdram_fontddr+offset);
//     return __g_font_buf;
// }


static const uint8_t * __user_font_get_bitmap(const lv_font_t * font, uint32_t unicode_letter) {
    if( unicode_letter>__g_xbf_hd.max || unicode_letter<__g_xbf_hd.min ) {
        return NULL;
    }
    uint32_t unicode_offset = sizeof(x_header_t)+(unicode_letter-__g_xbf_hd.min)*4;
    uint32_t *p_pos = (uint32_t *)__user_font_getdata(unicode_offset, 4);
    if( p_pos[0] != 0 ) {
        uint32_t pos = p_pos[0];
        glyph_dsc_t * gdsc = (glyph_dsc_t*)__user_font_getdata(pos, sizeof(glyph_dsc_t));
        return __user_font_getdata(pos+sizeof(glyph_dsc_t), gdsc->box_w*gdsc->box_h*__g_xbf_hd.bpp/8);
    }
    return NULL;
}


static bool __user_font_get_glyph_dsc(const lv_font_t * font, lv_font_glyph_dsc_t * dsc_out, uint32_t unicode_letter, uint32_t unicode_letter_next) {
    if( unicode_letter>__g_xbf_hd.max || unicode_letter<__g_xbf_hd.min ) {
        return NULL;
    }
    uint32_t unicode_offset = sizeof(x_header_t)+(unicode_letter-__g_xbf_hd.min)*4;
    uint32_t *p_pos = (uint32_t *)__user_font_getdata(unicode_offset, 4);
    if( p_pos[0] != 0 ) {
        glyph_dsc_t * gdsc = (glyph_dsc_t*)__user_font_getdata(p_pos[0], sizeof(glyph_dsc_t));
        dsc_out->adv_w = gdsc->adv_w;
        dsc_out->box_h = gdsc->box_h;
        dsc_out->box_w = gdsc->box_w;
        dsc_out->ofs_x = gdsc->ofs_x;
        dsc_out->ofs_y = gdsc->ofs_y;
        dsc_out->bpp   = __g_xbf_hd.bpp;
        return true;
    }
    return false;
}


//华文细黑,Regular,20
//字模高度：30
//XBF字体,外部bin文件
const lv_font_t myFont = {
    .get_glyph_bitmap = __user_font_get_bitmap,
    .get_glyph_dsc = __user_font_get_glyph_dsc,
    .line_height = 30,
    .base_line = 0,
};

