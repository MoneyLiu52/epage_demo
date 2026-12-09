
#define __SPI_LCD_DRIVER_H
/*
** 包含board的头文件，确定baord里面开关的屏驱宏
*/
#include "app_config.h"
#include "ui/lcd/lcd_drive.h"
#include "ui/lcd/lcd_conf.h"


/*
** 驱动代码的宏开关
*/
//<<<[4-fire屏 240x240]>>>//
#if (TCFG_SPI_LCD_ENABLE && TCFG_LCD_GC9307_240x296)
#define LCD_DRIVE_CONFIG				SPI_4WIRE_RGB565_1T8B//SPI_4WIRE_RGB565_1T8B//QSPI_RGB565_SUBMODE0_1T8B//QSPI_RGB565_SUBMODE1_1T2B//SPI_4WIRE_RGB565_1T8B


/*
** 包含imd头文件，屏驱相关的变量和结构体都定义在imd.h
*/
#include "includes.h"
#include "ui/ui_api.h"

//  GRAM区是240（宽）*320（高）
//  相对位置：
// RAM-X1 --- LCD-X1 ------ LCD-X2 ----- RAM-X2
// (0,0) -34- (34,0) -172- (206,0) -34- (240,0)
//
//  LCD的范围:
// (34,0)   (206,0)
// (34,320) (206,320)


#if DRAW_X_DIV_EN && DRAW_BUF_ROTATE
#define SCR_X       34
#define SCR_Y       0
#else
#define SCR_X       0  
#define SCR_Y       0
#endif

//  UI刷新区

#define SCR_W       LCD_WIDTH
#define SCR_H       LCD_HEIGHT
//  屏区
#define LCD_W       SCR_W
#define LCD_H       SCR_H
#define LCD_BLOCK_W SCR_W
#define LCD_BLOCK_H 20
#define BUF_NUM     2

#define LCD_FORMAT OUTPUT_FORMAT_RGB565


struct dbi_param lcd_spi_gc9307_param;

#define MY 0     //Y反向（画面）

#if DRAW_X_DIV_EN && DRAW_BUF_ROTATE
#define MV 0    //
#define MX 1     //
#else
#define MV 1     //90旋转（画面）
#define MX 0     //X反向（画面）
#endif

#define ML 0
#define BGR 1       //大小端颜色
#define MH 0

// Frame Rate = 47.62KHz/(136*(RTN1+4)+RTN2)）
#define DINV  0x0//0-15
#define RTN1  0x1//0-15
#define RTN2   0x72 //0-255
/*
** 初始化代码
*/
static const u8 lcd_cmd_t_nv9309[] ALIGNED(4) = {
    //华显微9309
    _BEGIN_, 0xfe, _END_,
    _BEGIN_, 0xef, _END_,
    _BEGIN_, 0x80, 0xC0, _END_,
    _BEGIN_, 0x81, 0x01, _END_,
    _BEGIN_, 0x82, 0x07, _END_,
    _BEGIN_, 0x83, 0x38, _END_,
    _BEGIN_, 0x88, 0x64, _END_,
    _BEGIN_, 0x89, 0x86, _END_,
    _BEGIN_, 0x8B, 0x3C, _END_,
    _BEGIN_, 0x8D, 0x51, _END_,
    _BEGIN_, 0x8E, 0x70, _END_,
    _BEGIN_, 0x36, 0x48, _END_,
    _BEGIN_, 0x3a, 0x05, _END_,
    _BEGIN_, 0XBF, 0X1F, _END_,
    _BEGIN_, 0x7d, 0x45, 0x06, _END_,
    _BEGIN_, 0xEE, 0x00, 0x06, _END_,
    _BEGIN_, 0XF4, 0x53, _END_,
    _BEGIN_, 0xF6, 0x17, 0x08, _END_,
    _BEGIN_, 0x70, 0x4F, 0x4F, _END_,
    _BEGIN_, 0x71, 0x12, 0x20, _END_,
    _BEGIN_, 0x72, 0x12, 0x20, _END_,
    _BEGIN_, 0xB5, 0x50, _END_,
    _BEGIN_, 0xBA, 0x00, _END_,
    _BEGIN_, 0xEC, 0x71, _END_,
    _BEGIN_, 0x7b, 0x00, 0x0d, _END_,
    _BEGIN_, 0x7c, 0x0d, 0x03, _END_,
    _BEGIN_, 0XF5, 0x02, 0x10, 0x12, _END_,
    _BEGIN_, 0xF0, 0x0C, 0x11, 0x0b, 0x0a, 0x05, 0x32, 0x44, 0x8e, 0x9A, 0x29, 0x2E, 0x5f, _END_,
    _BEGIN_, 0xF1, 0x0B, 0x11, 0x0b, 0x07, 0x07, 0x32, 0x45, 0xBd, 0x8D, 0x21, 0x28, 0xAf, _END_,
    _BEGIN_, 0x2a, 0x00, 0x00, 0x00, 0xef, _END_,
    _BEGIN_, 0x2b, 0x00, 0x00, 0x01, 0x27, _END_,
    _BEGIN_, 0x66, 0x2C, _END_,
    _BEGIN_, 0x67, 0x18, _END_,
    _BEGIN_, 0x68, 0x3E, _END_,
    _BEGIN_, 0xCA, 0x0E, _END_,
    _BEGIN_, 0xe8, 0xf0, _END_,
    _BEGIN_, 0xCB, 0x06, _END_,
    _BEGIN_, 0xB6, 0x5C, 0x40, 0x40, _END_,
    _BEGIN_, 0xCC, 0x33, _END_,
    _BEGIN_, 0xCD, 0x33, _END_,
    _BEGIN_, 0x35, 0x00, _END_,
    _BEGIN_, 0x44, 0x00, 0x0A, _END_,
    _BEGIN_, 0x11, _END_,
    _BEGIN_, REGFLAG_DELAY, 80, _END_,
    _BEGIN_, 0xe8, 0xA0, _END_,
    _BEGIN_, 0xe8, 0xf0, _END_,
    _BEGIN_, 0xfe, _END_,
    _BEGIN_, 0xee, _END_,
    _BEGIN_, 0x29, _END_,
    _BEGIN_, 0x2c, _END_,
    _BEGIN_, REGFLAG_DELAY, 10, _END_,


};
static const u8 lcd_cmd_t_nv9307[] ALIGNED(4) = {
#if 0
_BEGIN_, 0xF0, 0x28, _END_,
_BEGIN_, 0xF2, 0x28, _END_,
_BEGIN_, 0x73, 0xF0, _END_,
_BEGIN_, 0x7C, 0xD1, _END_,
_BEGIN_, 0x83, 0xE0, _END_,
_BEGIN_, 0x84, 0x61, _END_,
_BEGIN_, 0xF2, 0x82, _END_,
_BEGIN_, 0xF0, 0x00, _END_,
_BEGIN_, 0xF0, 0x01, _END_,
_BEGIN_, 0xF1, 0x01, _END_,
_BEGIN_, 0xB0, 0x56, _END_,
_BEGIN_, 0xB1, 0x4D, _END_,
_BEGIN_, 0xB2, 0x24, _END_,
_BEGIN_, 0xB4, 0x87, _END_,
_BEGIN_, 0xB5, 0x44, _END_,
_BEGIN_, 0xB6, 0x8B, _END_,
_BEGIN_, 0xB7, 0x40, _END_,
_BEGIN_, 0xB8, 0x86, _END_,
_BEGIN_, 0xBA, 0x00, _END_,
_BEGIN_, 0xBB, 0x08, _END_,
_BEGIN_, 0xBC, 0x08, _END_,
_BEGIN_, 0xBD, 0x00, _END_,
_BEGIN_, 0xC0, 0x80, _END_,
_BEGIN_, 0xC1, 0x10, _END_,
_BEGIN_, 0xC2, 0x42, _END_,// _BEGIN_, 0xC2, 0x37, _END_,
_BEGIN_, 0xC3, 0x80, _END_,
_BEGIN_, 0xC4, 0x10, _END_,
_BEGIN_, 0xC5, 0x42, _END_,//_BEGIN_, 0xC5, 0x37, _END_,
_BEGIN_, 0xC6, 0xA9, _END_,
_BEGIN_, 0xC7, 0x41, _END_,
_BEGIN_, 0xC8, 0x01, _END_,
_BEGIN_, 0xC9, 0xA9, _END_,
_BEGIN_, 0xCA, 0x41, _END_,
_BEGIN_, 0xCB, 0x01, _END_,
_BEGIN_, 0xD0, 0x91, _END_,
_BEGIN_, 0xD1, 0x68, _END_,
_BEGIN_, 0xD2, 0x68, _END_,
_BEGIN_, 0xF5, 0x00, 0xA5, _END_,
_BEGIN_, 0xDD, 0x4F, _END_,
_BEGIN_, 0xDE, 0x4F, _END_,
_BEGIN_, 0xF1, 0x10, _END_,
_BEGIN_, 0xF0, 0x00, _END_,
_BEGIN_, 0xF0, 0x02, _END_,
_BEGIN_, 0xE0, 0xF0, 0x0A, 0x10, 0x09, 0x09, 0x36, 0x35, 0x33, 0x4A, 0x29, 0x15, 0x15, 0x2E, 0x34, _END_,
_BEGIN_, 0xE1, 0xF0, 0x0A, 0x0F, 0x08, 0x08, 0x05, 0x34, 0x33, 0x4A, 0x39, 0x15, 0x15, 0x2D, 0x33, _END_,
_BEGIN_, 0xF0, 0x10, _END_,
_BEGIN_, 0xF3, 0x10, _END_,
_BEGIN_, 0xE0, 0x07, _END_,
_BEGIN_, 0xE1, 0x00, _END_,
_BEGIN_, 0xE2, 0x00, _END_,
_BEGIN_, 0xE3, 0x00, _END_,
_BEGIN_, 0xE4, 0xE0, _END_,
_BEGIN_, 0xE5, 0x06, _END_,
_BEGIN_, 0xE6, 0x21, _END_,
_BEGIN_, 0xE7, 0x01, _END_,
_BEGIN_, 0xE8, 0x05, _END_,
_BEGIN_, 0xE9, 0x02, _END_,
_BEGIN_, 0xEA, 0xDA, _END_,
_BEGIN_, 0xEB, 0x00, _END_,
_BEGIN_, 0xEC, 0x00, _END_,
_BEGIN_, 0xED, 0x0F, _END_,
_BEGIN_, 0xEE, 0x00, _END_,
_BEGIN_, 0xEF, 0x00, _END_,
_BEGIN_, 0xF8, 0x00, _END_,
_BEGIN_, 0xF9, 0x00, _END_,
_BEGIN_, 0xFA, 0x00, _END_,
_BEGIN_, 0xFB, 0x00, _END_,
_BEGIN_, 0xFC, 0x00, _END_,
_BEGIN_, 0xFD, 0x00, _END_,
_BEGIN_, 0xFE, 0x00, _END_,
_BEGIN_, 0xFF, 0x00, _END_,
_BEGIN_, 0x60, 0x40, _END_,
_BEGIN_, 0x61, 0x04, _END_,
_BEGIN_, 0x62, 0x00, _END_,
_BEGIN_, 0x63, 0x42, _END_,
_BEGIN_, 0x64, 0xD9, _END_,
_BEGIN_, 0x65, 0x00, _END_,
_BEGIN_, 0x66, 0x00, _END_,
_BEGIN_, 0x67, 0x00, _END_,
_BEGIN_, 0x68, 0x00, _END_,
_BEGIN_, 0x69, 0x00, _END_,
_BEGIN_, 0x6A, 0x00, _END_,
_BEGIN_, 0x6B, 0x00, _END_,
_BEGIN_, 0x70, 0x40, _END_,
_BEGIN_, 0x71, 0x03, _END_,
_BEGIN_, 0x72, 0x00, _END_,
_BEGIN_, 0x73, 0x42, _END_,
_BEGIN_, 0x74, 0xD8, _END_,
_BEGIN_, 0x75, 0x00, _END_,
_BEGIN_, 0x76, 0x00, _END_,
_BEGIN_, 0x77, 0x00, _END_,
_BEGIN_, 0x78, 0x00, _END_,
_BEGIN_, 0x79, 0x00, _END_,
_BEGIN_, 0x7A, 0x00, _END_,
_BEGIN_, 0x7B, 0x00, _END_,
_BEGIN_, 0x80, 0x48, _END_,
_BEGIN_, 0x81, 0x00, _END_,
_BEGIN_, 0x82, 0x06, _END_,
_BEGIN_, 0x83, 0x02, _END_,
_BEGIN_, 0x84, 0xD6, _END_,
_BEGIN_, 0x85, 0x04, _END_,
_BEGIN_, 0x86, 0x00, _END_,
_BEGIN_, 0x87, 0x00, _END_,
_BEGIN_, 0x88, 0x48, _END_,
_BEGIN_, 0x89, 0x00, _END_,
_BEGIN_, 0x8A, 0x08, _END_,
_BEGIN_, 0x8B, 0x02, _END_,
_BEGIN_, 0x8C, 0xD8, _END_,
_BEGIN_, 0x8D, 0x04, _END_,
_BEGIN_, 0x8E, 0x00, _END_,
_BEGIN_, 0x8F, 0x00, _END_,
_BEGIN_, 0x90, 0x48, _END_,
_BEGIN_, 0x91, 0x00, _END_,
_BEGIN_, 0x92, 0x0A, _END_,
_BEGIN_, 0x93, 0x02, _END_,
_BEGIN_, 0x94, 0xDA, _END_,
_BEGIN_, 0x95, 0x04, _END_,
_BEGIN_, 0x96, 0x00, _END_,
_BEGIN_, 0x97, 0x00, _END_,
_BEGIN_, 0x98, 0x48, _END_,
_BEGIN_, 0x99, 0x00, _END_,
_BEGIN_, 0x9A, 0x0C, _END_,
_BEGIN_, 0x9B, 0x02, _END_,
_BEGIN_, 0x9C, 0xDC, _END_,
_BEGIN_, 0x9D, 0x04, _END_,
_BEGIN_, 0x9E, 0x00, _END_,
_BEGIN_, 0x9F, 0x00, _END_,
_BEGIN_, 0xA0, 0x48, _END_,
_BEGIN_, 0xA1, 0x00, _END_,
_BEGIN_, 0xA2, 0x05, _END_,
_BEGIN_, 0xA3, 0x02, _END_,
_BEGIN_, 0xA4, 0xD5, _END_,
_BEGIN_, 0xA5, 0x04, _END_,
_BEGIN_, 0xA6, 0x00, _END_,
_BEGIN_, 0xA7, 0x00, _END_,
_BEGIN_, 0xA8, 0x48, _END_,
_BEGIN_, 0xA9, 0x00, _END_,
_BEGIN_, 0xAA, 0x07, _END_,
_BEGIN_, 0xAB, 0x02, _END_,
_BEGIN_, 0xAC, 0xD7, _END_,
_BEGIN_, 0xAD, 0x04, _END_,
_BEGIN_, 0xAE, 0x00, _END_,
_BEGIN_, 0xAF, 0x00, _END_,
_BEGIN_, 0xB0, 0x48, _END_,
_BEGIN_, 0xB1, 0x00, _END_,
_BEGIN_, 0xB2, 0x09, _END_,
_BEGIN_, 0xB3, 0x02, _END_,
_BEGIN_, 0xB4, 0xD9, _END_,
_BEGIN_, 0xB5, 0x04, _END_,
_BEGIN_, 0xB6, 0x00, _END_,
_BEGIN_, 0xB7, 0x00, _END_,
_BEGIN_, 0xB8, 0x48, _END_,
_BEGIN_, 0xB9, 0x00, _END_,
_BEGIN_, 0xBA, 0x0B, _END_,
_BEGIN_, 0xBB, 0x02, _END_,
_BEGIN_, 0xBC, 0xDB, _END_,
_BEGIN_, 0xBD, 0x04, _END_,
_BEGIN_, 0xBE, 0x00, _END_,
_BEGIN_, 0xBF, 0x00, _END_,
_BEGIN_, 0xC0, 0x10, _END_,
_BEGIN_, 0xC1, 0x47, _END_,
_BEGIN_, 0xC2, 0x56, _END_,
_BEGIN_, 0xC3, 0x65, _END_,
_BEGIN_, 0xC4, 0x74, _END_,
_BEGIN_, 0xC5, 0x88, _END_,
_BEGIN_, 0xC6, 0x99, _END_,
_BEGIN_, 0xC7, 0x01, _END_,
_BEGIN_, 0xC8, 0xBB, _END_,
_BEGIN_, 0xC9, 0xAA, _END_,
_BEGIN_, 0xD0, 0x10, _END_,
_BEGIN_, 0xD1, 0x47, _END_,
_BEGIN_, 0xD2, 0x56, _END_,
_BEGIN_, 0xD3, 0x65, _END_,
_BEGIN_, 0xD4, 0x74, _END_,
_BEGIN_, 0xD5, 0x88, _END_,
_BEGIN_, 0xD6, 0x99, _END_,
_BEGIN_, 0xD7, 0x01, _END_,
_BEGIN_, 0xD8, 0xBB, _END_,
_BEGIN_, 0xD9, 0xAA, _END_,
_BEGIN_, 0xF3, 0x01, _END_,
_BEGIN_, 0xF0, 0x00, _END_,
_BEGIN_, 0x3A, 0x05, _END_,
_BEGIN_, 0x36, 0x00, _END_,
_BEGIN_, 0x35, 0x00, _END_,
_BEGIN_, 0x44, 0x00, 0x20, _END_,
_BEGIN_, 0x21, _END_,
_BEGIN_, 0x11, _END_,
_BEGIN_, REGFLAG_DELAY, 120, _END_,
_BEGIN_, 0x29, _END_, 

    // bist mode
    // _BEGIN_, 0xFF, 0x20, 0x10, 0x42, _END_,
    // _BEGIN_, 0x06, 0x10, _END_,
    // _BEGIN_, 0xFF, 0x20, 0x10, 0x1A, _END_,
    // _BEGIN_, 0x00, 0x01, _END_,
    // _BEGIN_, 0x01, 0xAF, _END_,

#else  //华显微
_BEGIN_, 0xDF, 0x98, 0x53, _END_,
_BEGIN_, 0xDE, 0x00, _END_,
_BEGIN_, 0xB2, 0x25, _END_,
_BEGIN_, 0xB7, 0x00, 0x29, 0x00, 0x51, _END_,
_BEGIN_, 0xBB, 0x4F, 0x1A, 0x55, 0x73, 0x63, 0xF0, _END_,
_BEGIN_, 0xC0, 0x44, 0xA4, _END_,
_BEGIN_, 0xC1, 0x12, _END_,
_BEGIN_, 0xC3, 0x7D, 0x07, 0x14, 0x06, 0xC8, 0x71, 0x6C, 0x77, _END_,
_BEGIN_, 0xC4, 0x00, 0x00, 0x94, 0x79, 0x25, 0x0A, 0x16, 0x79, 0x25, 0x0A, 0x16, 0x82, _END_,
_BEGIN_, 0xC8, 0x3F, 0x34, 0x2D, 0x26, 0x2B, 0x2B, 0x25, 0x24, 0x23, 0x22, 0x20, 0x17, 0x14, 0x0E, 0x06, 0x00, 0x3F, 0x34, 0x2D, 0x26, 0x2B, 0x2B, 0x25, 0x24, 0x23, 0x22, 0x20, 0x17, 0x14, 0x0E, 0x06, 0x00, _END_,
_BEGIN_, 0xD0, 0x04, 0x06, 0x6B, 0x0F, 0x00, _END_,
_BEGIN_, 0xD7, 0x00, 0x30, _END_,
_BEGIN_, 0xE6, 0x10, _END_,
_BEGIN_, 0xDE, 0x01, _END_,
_BEGIN_, 0xB7, 0x03, 0x13, 0xEF, 0x35, 0x35, _END_,
_BEGIN_, 0xC1, 0x14, 0x15, 0xC0, _END_,
_BEGIN_, 0xC2, 0x06, 0x3A, _END_,
_BEGIN_, 0xC4, 0x72, 0x12, _END_,
_BEGIN_, 0xBE, 0x00, _END_,
_BEGIN_, 0xDE, 0x00, _END_,
_BEGIN_, 0x35, 0x00, _END_,
_BEGIN_, 0x44, 0x00, 0x0A, _END_,
_BEGIN_, 0x36, 0x00, _END_,
_BEGIN_, 0x3A, 0x05, _END_,
_BEGIN_, 0x2A, 0x00, 0x00, 0x00, 0xEF, _END_,
_BEGIN_, 0x2B, 0x00, 0x00, 0x01, 0x27, _END_,

// _BEGIN_, 0x35, 0x00, _END_,


_BEGIN_, 0x11, _END_,
_BEGIN_, REGFLAG_DELAY, 120, _END_,
_BEGIN_, 0x29, _END_,
_BEGIN_, REGFLAG_DELAY, 1, _END_,


#endif
};


// extern struct lcd_spi_platform_data *lcd_get_platform_data();

static void delay_2ms(int cnt)
{
    if (cnt * 2 > 10) {
        os_time_dly(cnt * 2 / 10 + 1);
    } else {
        mdelay(2 * cnt);
    }
}



/*
** lcd电源控制
*/
static int lcd_spi_gc9307_power_ctrl(u8 onoff)
{
    lcd_en_ctrl(onoff);
    return 0;
}

/*
** lcd背光控制
** 考虑到手表应用lcd背光控制需要更灵活自由，可能需要pwm调光，随时亮灭等
** 因此内部不操作lcd背光，全部由外部自行控制
*/
static int lcd_backlight_ctrl(u8 onoff)
{
    lcd_bl_ctrl(onoff);
    return 0;
}


/*
** 设置lcd进入睡眠
*/
static void lcd_entersleep(void)
{
    r_printf("LCD进入睡眠..................");



    lcd_write_cmd(0x28, NULL, 0);
    delay_2ms(120 / 2);	// delay 120ms
    lcd_write_cmd(0x10, NULL, 0);
    delay_2ms(50 / 2);	// delay 120ms

    extern struct lcd_platform_data *lcd_get_platform_data();
    struct lcd_platform_data *lcd_dat = lcd_get_platform_data();

    gpio_set_mode(IO_PORT_SPILT(lcd_dat->pin_te), PORT_HIGHZ);
#if 0

    // 把TE设置成高阻态，降低功耗
    extern struct lcd_platform_data *lcd_get_platform_data();
    struct lcd_platform_data *lcd_dat = lcd_get_platform_data();
    if (lcd_dat->pin_te != NO_CONFIG_PORT) {
       gpio_set_pull_up(lcd_dat->pin_te, 0);
       gpio_set_pull_down(lcd_dat->pin_te, 0);
       gpio_direction_input(lcd_dat->pin_te);
       gpio_set_die(lcd_dat->pin_te, 0);
    }
#endif
}

/*
** 设置lcd退出睡眠
*/
static u32 lcd_spi_gc9307_read_id();
static void lcd_exitsleep(void)
{
    r_printf("LCD进入工作..................");
    if(lcd_spi_gc9307_read_id() == 0x9309)
    {
        lcd_write_cmd(0xfe, NULL, 0);
        lcd_write_cmd(0xef, NULL, 0);
        lcd_write_cmd(0x11, NULL, 0);
        delay_2ms(80 / 2);	// delay 120ms
        u8 dstb = 0xa0;
        lcd_write_cmd(0xe8, &dstb, sizeof(dstb));
        u8 dstb1 = 0xf0;
        lcd_write_cmd(0xe8, &dstb1, sizeof(dstb1));
        // lcd_write_cmd(0xe8, 0xa0, 1);
        // lcd_write_cmd(0xe8, 0xf0, 1);
        lcd_write_cmd(0xfe, NULL, 0);
        lcd_write_cmd(0xee, NULL, 0);
        lcd_write_cmd(0x29, NULL, 0);
        delay_2ms(10 / 2);	// delay 10ms
    }

    else
    {
        lcd_write_cmd(0x11, NULL, 0);
        delay_2ms(120 / 2);	// delay 120ms
        lcd_write_cmd(0x29, NULL, 0);
        delay_2ms(120 / 2);	// delay 120ms
    }
}


static u32 lcd_spi_gc9307_read_id()
{
    // u8 buf = 0x00;
    // lcd_write_cmd(0xDE, &buf, 1);

    // u8 para[2];
    // para[0] = 0x98;
    // para[1] = 0x55;
    // lcd_write_cmd(0xDF, para, 2);

    // // u8 para[2];
    // para[0] = 0x0D;
    // para[1] = 0x40;
    // lcd_write_cmd(0xCE, para, 2);
    // printf("##########################################################%s, %d\n", __FUNCTION__, __LINE__);
    u8 id1 = 0, id2 = 0, id3=0;
    lcd_read_cmd(0xda, &id1, 1);	// Read ID1
    lcd_read_cmd(0xdb, &id2, 1);	// Read ID2
    lcd_read_cmd(0xdc, &id3, 1);	// Read ID3
    printf("id1 id2 id3 id = %d %d %d %0x\n", id1, id2, id3, ((id1 << 16) | (id2 << 8) | id3));
    return ((id1 << 16) | (id2 << 8) | id3);
}
extern struct lcd_drive;
void lcd_init_command_sel(struct lcd_drive *__lcd) {

    printf("%s, %d  __lcd->read_id() = %0x\n", __FUNCTION__, __LINE__,__lcd->read_id());
    if(__lcd->read_id() == 0x9309){
        printf("%s, %d\n", __FUNCTION__, __LINE__);
        __lcd->lcd_cmd = (void *) &lcd_cmd_t_nv9309;
        __lcd->cmd_cnt = sizeof(lcd_cmd_t_nv9309) / sizeof(lcd_cmd_t_nv9309[0]);
    }
}

int lcd_get_scanline()
{
    u8 scanline[2] = {0};
    lcd_read_cmd(0x45, scanline, 2);	// Read ID1

    return (scanline[1] | (((u16)(scanline[0] & 1) << 8)));
}

struct dbi_param lcd_spi_gc9307_param = {


#if DRAW_X_DIV_EN && DRAW_BUF_ROTATE
    .scr_x    = 34,//SCR_X,
    .scr_y	  = 0,//SCR_Y,
    .scr_w	  = 320,//172,//320,// SCR_W,
    .scr_h	  = 172,//320,//172,//SCR_H,

    .in_width  = 320,//SCR_W,
    .in_height = 172,//SCR_H,
    .in_format = LCD_FORMAT,


    .lcd_width  = 172,//LCD_W,
    .lcd_height = 320,//LCD_H,
#else
    .scr_x    = SCR_X,
    .scr_y	  = SCR_Y,
    .scr_w	  = SCR_W,//172,//320,// SCR_W,
    .scr_h	  = SCR_H,//320,//172,//SCR_H,

    .in_width  = SCR_W,//SCR_W,
    .in_height = SCR_H,//SCR_H,
    .in_format = LCD_FORMAT,


    .lcd_width  = SCR_W,//LCD_W,
    .lcd_height = SCR_H,//LCD_H,

#endif


    .lcd_type = LCD_TYPE_SPI,

    .buffer_num = BUF_NUM,
    .buffer_size = LCD_BLOCK_W * LCD_BLOCK_H * 2,

    .fps = 50,

    /* .fps = 40, */

    .spi = {
        .spi_mode = SPI_IF_MODE(LCD_DRIVE_CONFIG),
        .pixel_type = PIXEL_TYPE(LCD_DRIVE_CONFIG),
        .out_format = OUT_FORMAT(LCD_DRIVE_CONFIG),
        .spi_dat_mode = SPI_MODE_UNIDIR,
    },

    .debug_mode_en = false,
    .debug_mode_color = 0xff0000,
};

REGISTER_LCD_DEVICE(gc9307) = {
    .logo = "gc9307",
    .row_addr_align    = 2,
    .column_addr_align = 2,

    .radius		= SCR_W / 2,
    .fill_argb	= 0xffffffff,

    .lcd_cmd = (void *) &lcd_cmd_t_nv9307,
    .cmd_cnt = sizeof(lcd_cmd_t_nv9307) / sizeof(lcd_cmd_t_nv9307[0]),
    .param   = (void *) &lcd_spi_gc9307_param,

    .reset = NULL,	// 没有特殊的复位操作，用内部普通复位函数即可
    .backlight_ctrl = NULL,// 这款是LCD屏幕，需设置TCFG_BACKLIGHT_PWM_MODE=2调整背光
    .power_ctrl = lcd_spi_gc9307_power_ctrl,
    .entersleep = lcd_entersleep,
    .exitsleep = lcd_exitsleep,
    .read_id = lcd_spi_gc9307_read_id,
    .lcd_id = 0x000000,
};


#endif




