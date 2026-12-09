
#define __SPI_LCD_DRIVER_H
/*
** 包含board的头文件，确定board里面开关的屏驱宏
*/
#include "app_config.h"
#include "ui/lcd/lcd_drive.h"
#include "ui/lcd/lcd_conf.h"


/*
** 驱动代码的宏开关
*/
//<<<[ST7775S 176x220]>>>//
#if (TCFG_SPI_LCD_ENABLE && TCFG_LCD_SPI_ST7775S_ENABLE)
#define LCD_DRIVE_CONFIG				SPI_4WIRE_RGB565_1T8B


/*
** 包含imd头文件，屏驱相关的变量和结构体都定义在imd.h
*/
#include "includes.h"
#include "ui/ui_api.h"

//新增：ST7775S 176x220 SPI LCD驱动

#define SCR_X       0
#define SCR_Y       0
#define SCR_W       LCD_WIDTH
#define SCR_H       LCD_HEIGHT
#define LCD_W       SCR_W
#define LCD_H       SCR_H
#define LCD_BLOCK_W SCR_W
#define LCD_BLOCK_H 20
#define BUF_NUM     2

#define LCD_FORMAT OUTPUT_FORMAT_RGB565


struct dbi_param lcd_spi_st7775s_param;

/*
** ST7775S 初始化代码
** 原始格式: TFT_Write_Cmd16 / TFT_Write_Data16 (8bit命令 + 大端16bit数据)
*/
static const u8 lcd_cmd_t_st7775s[] ALIGNED(4) = {
    // Driver Output Control
    _BEGIN_, 0x01, 0x01, 0x1C, _END_,
    // LCD Driving Control
    _BEGIN_, 0x02, 0x01, 0x00, _END_,
    // Entry Mode: BGR, I/D=11, AM=0
    _BEGIN_, 0x03, 0x10, 0x30, _END_,
    // Back Porch
    _BEGIN_, 0x08, 0x0E, 0x0E, _END_,
    // External Display Interface
    _BEGIN_, 0x0C, 0x00, 0x00, _END_,
    // Frame Marker Position
    _BEGIN_, 0x0F, 0x00, 0x01, _END_,

    // GRAM Address Set
    _BEGIN_, 0x20, 0x00, 0x00, _END_,
    _BEGIN_, 0x21, 0x00, 0x00, _END_,

    _BEGIN_, REGFLAG_DELAY, 10, _END_,

    // Power Control 1
    _BEGIN_, 0x10, 0x00, 0x00, _END_,
    // Power Control 2: SAP=1
    _BEGIN_, 0x11, 0x10, 0x00, _END_,

    _BEGIN_, REGFLAG_DELAY, 100, _END_,

    // Gamma Settings
    _BEGIN_, 0x30, 0x00, 0x00, _END_,
    _BEGIN_, 0x31, 0x00, 0xDB, _END_,
    _BEGIN_, 0x32, 0x00, 0x00, _END_,
    _BEGIN_, 0x33, 0x00, 0x00, _END_,
    _BEGIN_, 0x34, 0x00, 0xDB, _END_,
    _BEGIN_, 0x35, 0x00, 0x00, _END_,
    _BEGIN_, 0x36, 0x00, 0xAF, _END_,
    _BEGIN_, 0x37, 0x00, 0x00, _END_,
    _BEGIN_, 0x38, 0x00, 0xDB, _END_,
    _BEGIN_, 0x39, 0x00, 0x00, _END_,

    _BEGIN_, REGFLAG_DELAY, 10, _END_,

    // Page Select 3
    _BEGIN_, 0xFF, 0x00, 0x03, _END_,
    // Gamma Adjustment
    _BEGIN_, 0x50, 0x02, 0x07, _END_,
    _BEGIN_, 0x51, 0x04, 0x06, _END_,
    _BEGIN_, 0x52, 0x01, 0x04, _END_,
    _BEGIN_, 0x53, 0x22, 0x22, _END_,
    _BEGIN_, 0x54, 0x0A, 0x04, _END_,
    _BEGIN_, 0x55, 0x03, 0x06, _END_,
    _BEGIN_, 0x56, 0x04, 0x04, _END_,
    _BEGIN_, 0x57, 0x01, 0x05, _END_,
    _BEGIN_, 0x58, 0x21, 0x22, _END_,
    _BEGIN_, 0x59, 0x07, 0x04, _END_,

    // Display Driving Setting
    _BEGIN_, 0xB0, 0x1D, 0x11, _END_,
    _BEGIN_, 0xB1, 0x0A, 0x0A, _END_,

    // Page Select 0
    _BEGIN_, 0xFF, 0x00, 0x00, _END_,

    // Display ON
    _BEGIN_, 0x07, 0x10, 0x17, _END_,

    // Write Data to GRAM
    _BEGIN_, 0x22, _END_,

    _BEGIN_, REGFLAG_DELAY, 200, _END_,
};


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
static int lcd_spi_st7775s_power_ctrl(u8 onoff)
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

    // Display OFF
    u8 disp_off[2] = {0x00, 0x00};
    lcd_write_cmd(0x07, disp_off, 2);
    delay_2ms(50 / 2);

    // Sleep In (STB=1)
    u8 sleep_in[2] = {0x00, 0x01};
    lcd_write_cmd(0x10, sleep_in, 2);
    delay_2ms(100 / 2);
}

/*
** 设置lcd退出睡眠
*/
static void lcd_exitsleep(void)
{
    r_printf("LCD进入工作..................");

    // Sleep Out (STB=0)
    u8 sleep_out[2] = {0x00, 0x00};
    lcd_write_cmd(0x10, sleep_out, 2);
    delay_2ms(50 / 2);

    // Power Control 2: SAP=1
    u8 pwr2[2] = {0x10, 0x00};
    lcd_write_cmd(0x11, pwr2, 2);
    delay_2ms(100 / 2);

    // Display ON
    u8 disp_on[2] = {0x10, 0x17};
    lcd_write_cmd(0x07, disp_on, 2);
    delay_2ms(50 / 2);
}


struct dbi_param lcd_spi_st7775s_param = {
    .scr_x    = SCR_X,
    .scr_y    = SCR_Y,
    .scr_w    = SCR_W,
    .scr_h    = SCR_H,

    .in_width  = SCR_W,
    .in_height = SCR_H,
    .in_format = LCD_FORMAT,

    .lcd_width  = LCD_W,
    .lcd_height = LCD_H,

    .lcd_type = LCD_TYPE_SPI,

    .buffer_num = BUF_NUM,
    .buffer_size = LCD_BLOCK_W * LCD_BLOCK_H * 2,

    .fps = 50,

    .spi = {
        .spi_mode = SPI_IF_MODE(LCD_DRIVE_CONFIG),
        .pixel_type = PIXEL_TYPE(LCD_DRIVE_CONFIG),
        .out_format = OUT_FORMAT(LCD_DRIVE_CONFIG),
        .spi_dat_mode = SPI_MODE_UNIDIR,
    },

    .debug_mode_en = false,
    .debug_mode_color = 0xff0000,
};

REGISTER_LCD_DEVICE(st7775s) = {
    .logo = "st7775s",
    .row_addr_align    = 2,
    .column_addr_align = 2,

    .radius     = SCR_W / 2,
    .fill_argb  = 0xffffffff,

    .lcd_cmd = (void *) &lcd_cmd_t_st7775s,
    .cmd_cnt = sizeof(lcd_cmd_t_st7775s) / sizeof(lcd_cmd_t_st7775s[0]),
    .param   = (void *) &lcd_spi_st7775s_param,

    .reset = NULL,
    .backlight_ctrl = NULL,
    .power_ctrl = lcd_spi_st7775s_power_ctrl,
    .entersleep = lcd_entersleep,
    .exitsleep = lcd_exitsleep,
    .read_id = NULL,
    .lcd_id = 0x000000,
};


#endif


