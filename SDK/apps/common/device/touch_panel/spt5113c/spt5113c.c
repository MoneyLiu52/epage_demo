#include "app_config.h"
#include "system/includes.h"
#include "gpio.h"
#include "ui/ui_api.h"
#include "clock_manager/clock_manager.h"
#include "perf_counter/perf_counter.h"
// #include "xjy_watch_config.h"

#if TCFG_TOUCH_PANEL_ENABLE
#if TCFG_TP_SPT5113C_ENABLE

#define _IIC_USE_HW
#include "iic_api.h"

typedef struct {
    uint8_t init;
    hw_iic_dev iic_hdl;
} ft_param;

static ft_param module_param = { 0 };
#define __this   (&module_param)

typedef uint8_t         UINT8;
typedef int8_t          SINT8;
typedef uint16_t        UINT16;
typedef int16_t         SINT16;
typedef uint32_t        UINT32;
typedef int32_t         SINT32;
typedef bool            BOOL;

#include "spt5113c.h"
#include "spt5113c_firmware.h"

#define DRV_VERSION             "v0.2"

#define I2C_TP_ID               (__this->iic_hdl)

#define SPT5113C_RESET_H()      gpio_set_mode(IO_PORT_SPILT(TCFG_TP_RESET_IO), PORT_OUTPUT_HIGH)
#define SPT5113C_RESET_L()      gpio_set_mode(IO_PORT_SPILT(TCFG_TP_RESET_IO), PORT_OUTPUT_LOW)

#define ASU_DEV_ADDR	        0x60
#define APP_DEV_ADDR	        0x13
#define CHIP_CODE               0x53

#define UPDATE_INFO_EN          1

#if 0//TCFG_DEBUG_UART_ENABLE
#define LOG_TAG "[SPT5113]"

#define log_info(format, ...)       b_printf(LOG_TAG "info[<%s>-line%d]:"  format, __func__, __LINE__, ## __VA_ARGS__)
#define log_debug(format, ...)      y_printf(LOG_TAG "debug[<%s>-line%d]:" format, __func__, __LINE__, ## __VA_ARGS__)
#define log_error(format, ...)      r_printf(LOG_TAG "error[<%s>-line%d]:" format, __func__, __LINE__, ## __VA_ARGS__)

#if UPDATE_INFO_EN
#define update_info(fmt,...)        printf(LOG_TAG fmt, ##__VA_ARGS__) 
#else
#define update_info(fmt,...)
#endif
#else
#define LOG_TAG "[SPT5113]"
#define PRINTF(format, ...)             printf(format, ## __VA_ARGS__)
#define log_info(format, ...)           //PRINTF(LOG_TAG "info:" format, ## __VA_ARGS__)
#define log_debug(format, ...)          //PRINTF(LOG_TAG "debug:" format, ## __VA_ARGS__)
#define log_error(format, ...)          //PRINTF(LOG_TAG "error:" format, ## __VA_ARGS__)
#define update_info(format,...)         //printf(format, ## __VA_ARGS__)
#endif

#define LV_INDEV_STATE_PR       0
#define LV_INDEV_STATE_REL      1

// #define Y_MIRROR                0
// #define X_MIRROR                0
// #define VK_X                    296
// #define VK_Y                    240
// #define TP_FPS                  60
// #define VK_MIN                  (VK_X < VK_Y ? VK_X : VK_Y)
// #define VK_MAX                  (VK_X > VK_Y ? VK_X : VK_Y)

// #define VK_X_MOVE               (VK_MIN/5)
// #define VK_Y_MOVE               (VK_MIN/5)
// #define VK_X_Y_DIFF             (VK_MIN/10)

#define ENERGY_XDISTANCE        30//(VK_MIN/30)
#define ENERGY_YDISTANCE        4//(VK_MIN/30)

#define ENERGY_NUM              10
#define ENERGY_T_MS             (1000000/TP_FPS/1000)


#if (defined TCFG_LCD_NB3030_172X320 && TCFG_LCD_NB3030_172X320)
#define X_MIRROR  		1
#define Y_MIRROR  		0
#define VK_X      		320
#define VK_Y            172
#define TP_FPS			60
#elif (defined TCFG_LCD_GC9307_172X320 && TCFG_LCD_GC9307_172X320)
#define X_MIRROR  		1
#define Y_MIRROR  		0
#define VK_X      		320
#define VK_Y            172
#define TP_FPS			60
#elif (defined TCFG_LCD_SPI_SH8501A_ENABLE && TCFG_LCD_SPI_SH8501A_ENABLE)
#define X_MIRROR  		0
#define Y_MIRROR  		0
#define VK_X      		240
#define VK_Y            296
#define TP_FPS			60
#elif (defined TCFG_LCD_SPI_GC9B71_ENABLE && TCFG_LCD_SPI_GC9B71_ENABLE)
#define X_MIRROR  		0
#define Y_MIRROR  		0
#define VK_X      		320
#define VK_Y            386
#define TP_FPS			60
#elif (defined TCFG_LCD_SPI_ST77916_ENABLE && TCFG_LCD_SPI_ST77916_ENABLE)
#define X_MIRROR  		0
#define Y_MIRROR  		0
#define VK_X      		320
#define VK_Y            386
#define TP_FPS			60
#elif (defined TCFG_LCD_QSPI_ST77903_V2_ENABLE && TCFG_LCD_QSPI_ST77903_V2_ENABLE)
#define X_MIRROR  		0
#define Y_MIRROR  		0
#define VK_X      		400
#define VK_Y            400
#define TP_FPS			60
#elif (defined TCFG_LCD_QSPI_jd9161c_ENABLE && TCFG_LCD_QSPI_jd9161c_ENABLE)
#define X_MIRROR  		0
#define Y_MIRROR  		0
#define VK_X      		480
#define VK_Y            480
#define TP_FPS			60
#elif (defined TCFG_LCD_GC9307_172X320 && TCFG_LCD_GC9307_172X320)
#define X_MIRROR  		1
#define Y_MIRROR  		0
#define VK_X      		320
#define VK_Y            172
#define TP_FPS			60
#else
#define Y_MIRROR  		1
#define X_MIRROR  		1
#define VK_X      		360
#define VK_Y            360
#define TP_FPS			60
#endif
#define VK_MIN			(VK_X < VK_Y ? VK_X : VK_Y)
#define VK_MAX			(VK_X > VK_Y ? VK_X : VK_Y)

// 婵犲﹥鍨甸惈鍡涙⒓閸績鍋撻敓锟�
#define VK_X_MOVE      	(VK_MIN/5)
#define VK_Y_MOVE   	(VK_MIN/5)
#define VK_X_Y_DIFF    	(VK_MIN/10)
// #if defined TCFG_COLOR_SCREEN_CHARGING_CASE_ENABLE
// #define SINGLE_SLIDING  (10)            //濞ｅ洦绻嗛惁澶愬矗椤忓懏绠掑☉鎾亾濞戞搩浜濋弻鐔煎触閹寸偟鎷ㄩ柛鏂诲姂濡插洭宕愰敓锟�
// #endif

typedef enum {
    TP_RUN_STEP_STOP = 0,
    TP_RUN_STEP_INIT,
    TP_RUN_STEP_RUN_IDLE,
    TP_RUN_STEP_RUN,
} TP_RUN_STEP_E;

struct point
{
    int x;
    int y;
};
// 闁诡垼鍨遍埀顒婃嫹
struct touch_kinetic_energy {
    u16 x;
    u16 y;
};
typedef enum
{
    EXEC_OK = 0,
    CHIP_CODE_ERR,
    UPGRADE_HOLD_ERR,
    WRITE_CODE_ERR,
    CRC_CHECK_ERR,
}FIRMWARE_UPDATE_STATUS;

typedef enum
{
    RUN_STATE_POWER_ON = 0,
    RUN_STATE_HOOPING,
    RUN_STATE_PRE,
    RUN_STATE_WORKING,
} run_state_enum;

typedef struct
{
    struct point point;
    int state;
} lv_indev_data_t;
#if NEW_LVGL_V8_DEMO
#define TP_TASK_NAME                 "touch_task" ///< 鐟欙附鎳滈棃銏℃緲娴犺濮熼崥锟�

// struct point {
//     int x;
//     int y;
// };
typedef struct {
    struct point point;
    int state;
} lv_touch_data_t;
static lv_touch_data_t g_touch_data;

// #define LV_INDEV_STATE_PR  0
// #define LV_INDEV_STATE_REL 1
// static int vk_state = LV_INDEV_STATE_REL;

#endif /* #if NEW_LVGL_V8_DEMO */
static int vk_state = LV_INDEV_STATE_REL;
static lv_indev_data_t PositonData = { 0 };
static struct touch_kinetic_energy tke[ENERGY_NUM];

static volatile TP_RUN_STEP_E tp_step = TP_RUN_STEP_STOP;
static uint8_t tp_last_staus = ELM_EVENT_TOUCH_UP;
static int tp_down_cnt = 0;
static bool touch_flag = 0;
static OS_SEM touch_sem;


//閺夆晜鍔橀、鎴炴交閸モ斁鏌ら柣妯垮煐閳ь剨鎷�
static run_state_enum run_state = 0;
static uint16_t hooping_freq_set = 0;
static uint16_t usr_timer_id = 0;

static void ctp_delay_ms(unsigned short time)
{
    if (time > 10) {
        os_time_dly(time / 10 + 1);
    }
    else {
        mdelay(time);
    }
}

int8_t i2c_read_8bit_regs(uint8_t dev_addr, uint8_t reg_addr, uint8_t* reg_data, uint16_t data_len)
{
    int ret = system_iic_read_nbytes(I2C_TP_ID, dev_addr, &reg_addr, 1, reg_data, data_len);
    // 婵烇綀顕ф慨鐐烘儗椤撶喐鐣€点倛鍩栧鍌滄兜椤旇崵绠絀2C闂侇偅鐭穱濠勭矙閸愯尙鏆伴柨娑樼灱婢规帡宕氶锝喰﹂柛娆忔湰鐢挾鐥幐骞犱胶绱掗敓锟�
#if TCFG_SPT5113_FIX_ENABLE
    udelay(1);
#endif
    return ret;
}

int8_t i2c_write_8bit_regs(uint8_t dev_addr, uint8_t reg_addr, uint8_t* reg_data, uint16_t data_len)
{
    int ret = system_iic_write_nbytes(I2C_TP_ID, dev_addr, &reg_addr, 1, reg_data, data_len);
    // 婵烇綀顕ф慨鐐烘儗椤撶喐鐣€点倛鍩栧鍌滄兜椤旇崵绠絀2C闂侇偅鐭穱濠勭矙閸愯尙鏆�
#if TCFG_SPT5113_FIX_ENABLE
    udelay(1);
#endif
    return ret;
}

int8_t i2c_read_16bit_regs(uint8_t dev_addr, uint16_t reg_addr, uint8_t* reg_data, uint16_t data_len)
{
    uint8_t reg_addr_buf[2] = { reg_addr & 0xFF, (reg_addr >> 8) & 0xFF };

    return system_iic_read_nbytes(I2C_TP_ID, dev_addr, reg_addr_buf, 2, reg_data, data_len);
}

int8_t i2c_write_16bit_regs(uint8_t dev_addr, uint16_t reg_addr, uint8_t* reg_data, uint16_t data_len)
{
    uint8_t reg_addr_buf[2] = { reg_addr & 0xFF, (reg_addr >> 8) & 0xFF };

    return system_iic_write_nbytes(I2C_TP_ID, dev_addr, reg_addr_buf, 2, reg_data, data_len);
}

/********************************** SPT5113C DRIVER START ***************************************/


void spt5113c_reset(void)
{
    SPT5113C_RESET_H();
    ctp_delay_ms(10);
    SPT5113C_RESET_L();
    ctp_delay_ms(12);
    SPT5113C_RESET_H();
    ctp_delay_ms(12);
}

static FIRMWARE_UPDATE_STATUS spt5113c_asu_connect(void)
{
    uint8_t reg_temp;
    //CHIP CODE verify
    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC000, &reg_temp, 1);
    if (reg_temp != CHIP_CODE)
    {
        return CHIP_CODE_ERR;
    }
    //Enter upgrade
    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);
    reg_temp &= 0xf0;// low 4 bits clear hold upgrade
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);//re-write
    return EXEC_OK;
}

static void spt5113c_write_code_length(void)
{
    uint8_t length_lo = (FIRMWARE_SIZE - 1) & 0xFF;
    uint8_t length_hi = ((FIRMWARE_SIZE - 1) >> 8) & 0xFF;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC130, &length_hi, 1);
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC131, &length_lo, 1);
    return;
}

static void spt5113c_write_code_crc(void)
{
    uint8_t crc_lo = CRC16_CHECK_CODE & 0xFF;
    uint8_t crc_hi = (CRC16_CHECK_CODE >> 8) & 0xFF;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC132, &crc_hi, 1);
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC133, &crc_lo, 1);
    return;
}

static FIRMWARE_UPDATE_STATUS spt5113c_write_code(uint16_t write_addr, uint8_t* write_buffer, uint16_t write_length)
{
    if ((write_buffer == 0) || (write_length == 0) || ((write_addr + write_length) > 0x2800))
    {
        return WRITE_CODE_ERR;
    }

    i2c_write_16bit_regs(ASU_DEV_ADDR, write_addr, write_buffer, write_length);

    return EXEC_OK;
}

static FIRMWARE_UPDATE_STATUS spt5113c_crc_check(void)
{
    uint8_t inc, byte_lo, byte_hi;
    uint16_t crc_code;
    spt5113c_write_code_length();
    spt5113c_write_code_crc();
    inc = 0x01; //soft start crc check 
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC136, &inc, 1); //send inc
    ctp_delay_ms(10); //wait for check complete
    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC134, &byte_hi, 1); //read crc hi byte
    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC135, &byte_lo, 1); //read crc lo byte
    crc_code = ((uint16_t)byte_hi << 8) + byte_lo;
    if (crc_code == CRC16_CHECK_CODE)
    {
        return EXEC_OK;
    }
    else
    {
        return CRC_CHECK_ERR;
    }
}

//闁告凹鍨版慨鈺呭触鎼淬垹顥囧Λ鐗堝灱閻戯附锛愰敓锟�
void spt5113c_start_work_with_scan(void)
{
    uint8_t reg_temp;
    uint8_t hopping_ctrl[3] = { 0x01, 0x00, 0x00 };

    reg_temp = (APP_DEV_ADDR & 0x7F) << 1;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10E, &reg_temp, 1);

    reg_temp = 0x2F;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10F, &reg_temp, 1);

    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC10D, &reg_temp, 1);
    reg_temp |= 0x01;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10D, &reg_temp, 1);

    i2c_write_16bit_regs(ASU_DEV_ADDR, 0x2FB0, hopping_ctrl, 3);

    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);
    reg_temp &= 0xDF;
    reg_temp |= 0x03;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);
}

//闁告凹鍨版慨鈺呭触鎼淬垹鐦诲☉鎾剁帛鐢墎绱掑▎鎴炵暠濡増鍨瑰鍏兼交閹邦垼鏀�
void spt5113c_start_work_with_freqset(uint16_t freqset)
{
    uint8_t reg_temp;

    reg_temp = (APP_DEV_ADDR & 0x7F) << 1;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10E, &reg_temp, 1);

    reg_temp = 0x2F;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10F, &reg_temp, 1);

    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC10D, &reg_temp, 1);
    reg_temp |= 0x01;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10D, &reg_temp, 1);

    reg_temp = 0;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0x2FB0, &reg_temp, 1);
    reg_temp = (uint8_t)(freqset & 0xff);
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0x2FB1, &reg_temp, 1);
    reg_temp = (uint8_t)((freqset >> 8) & 0xff);
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0x2FB2, &reg_temp, 1);

    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);
    reg_temp &= 0xDF;
    reg_temp |= 0x03;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);
}

//闁告凹鍨版慨鈺呭箥椤愶富鏆ラ柛姘捣婵悂骞€娴ｅ湱鍙€閻犲浄鎷�
bool spt5113c_frequency_check_cmd_finish_get(void)
{
    uint8_t check_cmd_finish = 0x01;

    i2c_read_16bit_regs(ASU_DEV_ADDR, 0x2FB0, &check_cmd_finish, 1);

    return (check_cmd_finish == 0x00 ? true : false);
}

//闁规鍋婇。鍫曞触鎼搭煈鏆ラ柣鎰攰楠炲繘宕ｉ敓锟�
uint16_t spt5113c_frequency_get(void)
{
    uint16_t tp_freq = 0;

    i2c_read_16bit_regs(ASU_DEV_ADDR, 0x2FB1, &tp_freq, 2);

    return tp_freq;
}

static void spt5113c_check_work_status_callback(void* priv)
{
    static int timeout_cnt = 0;

    update_info("spt5113c_check_work_status_callback\r\n");

    if (run_state == RUN_STATE_HOOPING)
    {
        if (spt5113c_frequency_check_cmd_finish_get() == true)
        {
            uint16_t freq_get = spt5113c_frequency_get();

            update_info("### spt5113c hooping freq get: %d\r\n", hooping_freq_set);
            if (freq_get == 0x5500)
            {
                hooping_freq_set = 0;
            }
            else
            {
                hooping_freq_set = freq_get;
            }

            run_state = RUN_STATE_WORKING;
        }

        timeout_cnt++;
        if (timeout_cnt >= 10)
        {
            timeout_cnt = 0;
            run_state = RUN_STATE_WORKING;
        }
    }
    else
    {
        usr_timer_del(usr_timer_id);
    }
}

//闁告凹鍨版慨鈺呭触鎼存繄鐟濋柟娈垮亰椤ｅ爼鏁嶇仦鎯х樆闁搞儴妗ㄥ▎銏☆渶濡鍚囧Λ鐗堝灩瀹稿吋娼婚幇顖ｆ斀
void spt5113c_start_work(void)
{
    uint8_t reg_temp;
    uint8_t hopping_ctrl[3] = { 0 };

    reg_temp = (APP_DEV_ADDR & 0x7F) << 1;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10E, &reg_temp, 1);

    reg_temp = 0x2F;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10F, &reg_temp, 1);

    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC10D, &reg_temp, 1);
    reg_temp |= 0x01;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC10D, &reg_temp, 1);

    i2c_write_16bit_regs(ASU_DEV_ADDR, 0x2FB0, hopping_ctrl, 3);
    i2c_read_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);
    reg_temp &= 0xDF;
    reg_temp |= 0x03;
    i2c_write_16bit_regs(ASU_DEV_ADDR, 0xC103, &reg_temp, 1);
}

// void spt5113c_start_work(void)
// {
//     if(run_state == RUN_STATE_POWER_ON)
//     {
//         run_state = RUN_STATE_HOOPING;

//         spt5113c_start_work_with_scan();
//         update_info("### spt5113c start work with scan...\r\n");

//         usr_timer_id = usr_timer_add(NULL, spt5113c_check_work_status_callback, 100, 0);
//     }
//     else if(run_state == RUN_STATE_PRE)
//     {
//         run_state = RUN_STATE_WORKING;

//         spt5113c_start_work_with_freqset(hooping_freq_set);
//         update_info("### spt5113c start work with freqset: %d\r\n", hooping_freq_set);
//     }
// }
u8 spt5113c_online = 0;
//SPT5113C閻熸瑱闄勯幊娣欳闁搞儴妗ㄥ▎銏ゅ础閸モ晠鐛�
static bool spt5113c_firmware_update(void)
{
    FIRMWARE_UPDATE_STATUS status = EXEC_OK;
    update_info("\r\n#######################plxc spt5113c firmware update %s#######################\r\n", DRV_VERSION);

    //reset
    spt5113c_reset();

    //connect
    status = spt5113c_asu_connect();
    if (status == EXEC_OK)
    {
        update_info("# spt5113c connect success! \r\n");
    }
    else
    {
        spt5113c_online = 0xff;
        update_info("# spt5113c connect fail. fail code:%d \r\n", status);
        goto exit;
    }

    //check crc code to determine updating
    status = spt5113c_crc_check();
    if (status == EXEC_OK)
    {
        update_info("## spt5113c firmware is already latest!\r\n## firmware CRC code: 0x%04X\r\n", CRC16_CHECK_CODE);
        // update_info("### spt5113c pre start work.\r\n");
        // run_state = RUN_STATE_POWER_ON;
        spt5113c_start_work();
        return true;
    }
    else
    {
        update_info("## spt5113c firmware version verify different, updating\r\n");
        update_info("## firmware size: %d, CRC code: 0x%04X\r\n", FIRMWARE_SIZE, CRC16_CHECK_CODE);
    }
    //write code to rom
    status = spt5113c_write_code(0, (uint8_t*)spt5113c_firmware, FIRMWARE_SIZE);

    //check code
    status = spt5113c_crc_check();
    if (status == EXEC_OK)
    {
        update_info("### spt5113c update success!\r\n");
    }
    else
    {
        update_info("### spt5113c update fail!\r\n");
        goto exit;
    }

    // run_state = RUN_STATE_POWER_ON;
    // update_info("### spt5113c pre start work.\r\n");
    spt5113c_start_work();
    update_info("### spt5113c start work.\r\n");
    return true;

exit:
    // run_state = RUN_STATE_POWER_ON;
    // update_info("### spt5113c pre start work.\r\n");
    spt5113c_start_work();
    update_info("### spt5113c start work.\r\n");
    return false;
}

/********************************** SPT5113C DRIVER END ***************************************/

static void tke_start(int x, int y)
{
    memcpy(&tke[0], &tke[1], sizeof(struct touch_kinetic_energy) * (ENERGY_NUM - 1));

    tke[ENERGY_NUM - 1].x = x;
    tke[ENERGY_NUM - 1].y = y;
    log_info("tke start %d, %d\n", x, y);
}

#if TCFG_SPT5113_FIX_ENABLE
// 閻庤鐭粻鐔煎箮閺嵮冃楅梻鍐ㄧ墕閳ь剛銆嬬槐浼存儗椤撶喐顦ч梻鍌涙綑閸炲瓨鎷呭鍥嗏晝鎼鹃崨鎵畺婵縿鍊曢埀顒冨椤绋夐悜妯侯潔闁告棑鎷�
#define JITTER_THRESHOLD 15  // 闁告瑯鍨遍悧鎾箲椤旇偐鏉介梻鍕噺閸庡繘宕樻担鍐闁轰浇鎻槐锟�10-20濞戞柨顑夊Λ锟�
static void tke_stop(int x, int y, struct touch_event* up_t)
{
    struct touch_event t = { 0 };
    int tke_x = 0;
    int tke_y = 0;
    uint8_t xdir, ydir;

    // ============================================================
    // 闁哄倽顫夐、宥夋晬濮橆厼顫嶉柛鏂诲妿閸嬶絾娼婚崶銊﹀Б - 濞寸姴瀛╅悧鏉戔攦閹邦垍鎺楀礃閾忣偅绶遍柟闈涱儐濡炲倿鎯冮崟顐ｇ稄闁哄秴娲╅悜锕傚矗濮椻偓濡埖锛愰敓锟�
    // ============================================================
    // 闁哄秶枪缁洪箖骞€濠靛﹦鐔呴柨娑虫嫹
    // 1. 婵☆偀鍋撴繛鏉戭儐濞撳爼宕ラ敓锟�1-2濞戞搩浜為崑锝夊及椤栨碍鍎婇柡鍫濐槸缁辨挾鏁宀€鍎查柛娆愶公缁辨瑧鎼鹃崨鎵畺婵繐绲介悥鍓佺矓鐠囨彃袟闁肩厧鍟ú鍧楁晬閿燂拷
    // 2. 濠碘€冲€归悘澶娢涢埀顒€霉鐎ｎ亜鐓傞柟鑸电墪婵晠鏁嶇仦鍏间涪鐎殿喖鍟崇换鏍ㄧ濞戞纾介悽顖氭憸閸嬶綁鏁嶅畝鈧弫銈嗙▕鐎ｎ亜顤呯紒瀣暱閻ｉ箖鎯冮崟顓炰化閻犱緤绱曢悾濠氬箚椤栨稈鍋撻敓锟�
    // 3. 閻庝絻顫夐婊呮暜閸濄儲鐣遍柣鎰缁辨繃绌卞┑鍥х槷闁告鍠愬﹢渚€鎯冮崟顒佷粯濠㈠爢鍥ｅ亾閻斿嘲顔婇柟顖ｅ灡閳ь儸鍡╁悁缂佺姵顨婇埀顒佹缁讹拷
    // ============================================================

    // 婵縿鍎甸锟�1闁挎稒纰嶆竟姗€宕欓悜妯荤畳闁轰礁鐗忓▓鎴犳導瀹勯偊娼楅柣鎰贡閸屻劌顕ｉ弴顏嗙閻犲搫鐤囩换鍐礆濠靛棭娼楅柛鏍ㄧ墱濞堬拷0xffff闁哄秴娲╅鍥晬閿燂拷
    int start_idx = 0;
    while (start_idx < ENERGY_NUM && (tke[start_idx].x == 0xffff || tke[start_idx].y == 0xffff)) {
        start_idx++;
    }

    if (start_idx >= ENERGY_NUM) {
        // 婵炲备鍓濆﹢渚€寮垫径瀣珡闁绘劗娅㈢槐婵嬫儎鐎涙ê澶嶉柛娆愬灴閳ь兛绠扨濞存粌顑勫▎锟�
        ui_touch_msg_post(up_t);
        memset(&tke, 0xff, sizeof(tke));
        return;
    }

    // 婵縿鍎甸锟�2闁挎稒纰嶉ˉ鍛圭€ｎ偅笑闁告熬闄勫﹢渚€骞庨弽褍袟闁绘劗娅㈢槐娆愮鎼粹剝鍊甸柛姘灥婢х姴螞閳ь剙霉鐎ｅ墎绀�

    int jitter_detected = 0;
    int jitter_start_idx = ENERGY_NUM - 1;  // 闁硅埖鐗曟慨鈺侇嚕閳ь剚鎱ㄧ€ｎ剚鐣辩紒渚垮灩缁憋拷

    // 婵☆偀鍋撴繛鏉戭儐濞撳爼宕ユ惔婵娾拡濞戞搩浜為崑锝夊及椤栨碍鍎婇柡鍫濐槸缁辨挾鏁宀€鍎查柛娆欐嫹
    for (int check_idx = ENERGY_NUM - 2; check_idx >= start_idx; check_idx--) {
        if (tke[check_idx].x == 0xffff || tke[check_idx].y == 0xffff) {
            continue;
        }

        int dx = (int)tke[check_idx + 1].x - (int)tke[check_idx].x;
        int dy = (int)tke[check_idx + 1].y - (int)tke[check_idx].y;

        // 婵☆偀鍋撴繛鏉戭儏閸╁苯顕ｉ崒姘卞煑閻犲搫鍟胯ぐ锟�
        if (abs(dx) > JITTER_THRESHOLD || abs(dy) > JITTER_THRESHOLD) {
            jitter_detected = 1;
            jitter_start_idx = check_idx;
            log_info("[JITTER] Detected at idx %d: dx=%d, dy=%d (threshold=%d)\n",
                     check_idx, dx, dy, JITTER_THRESHOLD);
            break;
        }
    }

    // 婵縿鍎甸锟�3闁挎稒姘ㄩ垾妯尖偓瑙勬皑閺併倖绂嶆惔銈庡悁缂佺姵顨嗛崕濠氬箑瑜忓▓鎴﹀嫉婢跺娅忛柣鎰攰鐎垫牠宕堕敓锟�
    int calc_start = start_idx;
    int calc_end = ENERGY_NUM - 1;

    if (jitter_detected) {
        // 濠碘€冲€归悘澶娢涢埀顒€霉鐎ｎ亜鐓傞柟鑸电墪婵晠鏁嶇仦鍏间涪鐎殿喖鍟慨鍫ュ礉閵娧冧化闁告瑥锕ら崣楣冨触鎼达絾鐣遍柣鎰舵嫹
        // 濞ｅ洦绻勯弳鈧柟鑸电墪婵晠鎮欓柅娑氼吅闁告挸绉跺▓鎴犵矙閸愯尙鏆伴柣鎰贡閺併倖绂嶆惔銈庡悁缂佺姵顨嗛崕濠氬箑閿燂拷
        calc_end = jitter_start_idx;

        // 缁绢収鍠曠换姘舵嚊閸愯尙姣岄柡鍫嫹2濞戞搩浜為崑锝夊矗椤栨瑤绨伴悹渚婄磿閻ｏ拷
        if (calc_end - calc_start < 1) {
            log_info("[JITTER] Not enough stable points, use UP only\n");
            ui_touch_msg_post(up_t);
            memset(&tke, 0xff, sizeof(tke));
            return;
        }

        log_info("[JITTER] Filtered: using points [%d-%d], ignored [%d-%d]\n",
                 calc_start, calc_end, calc_end + 1, ENERGY_NUM - 1);
    }

    // 婵縿鍎甸锟�4闁挎稒姘ㄩ弫銈嗘交閸ャ劍濮㈤柛姘捣濞堟垹绮欓崘鑼毎闁绘劗顢婇鍝ョ不濡や礁鍔甸柟顑秶绀勫ǎ鍥ㄧ箖鐎垫棃宕㈤悢鍛婄畳闁汇劌瀚〒鑸靛緞瑜旈埀顒傚枎鐎规娊鏌呴弰蹇曞竼闁挎冻鎷�
    for (int i = calc_start; i < calc_end; i++)
    {
        if ((tke[i].x == 0xffff) || (tke[i].y == 0xffff))
        {
            continue;
        }

        int tmp_x = (int)tke[i + 1].x - (int)tke[i].x;
        int tmp_y = (int)tke[i + 1].y - (int)tke[i].y;

        // 濞ｅ洦绻冪€垫棃宕㈤悢鍛婄畳闂侇偅妲掔欢顐︽晬濮樻剚鍞剁憸鐗堟礃濞撹埖寰勮閳ь剛鍠庣€硅櫕鎷呭⿰鈧拹鐔煎箚椤栨稈鍋撻敓锟�
        if (abs(tke_x) < abs(tmp_x))
        {
            tke_x = tmp_x;
        }
        if (abs(tke_y) < abs(tmp_y))
        {
            tke_y = tmp_y;
        }

        log_info("[%d], tke[i]x:0x%x, tke[i]y:0x%x", i, tke[i].x, tke[i].y);
        log_info("stke %d, %d\n", tke_x, tke_y);
    }

    log_info("stke END %d, %d (jitter=%d, range=%d-%d)\n",
             tke_x, tke_y, jitter_detected, calc_start, calc_end);

    // 婵縿鍎甸锟�5闁挎稒纰嶉崕濠氬箑瑜岀花銊︾鐠轰警妲遍柣鐐叉４缁辨瑦绌卞┑鍥х槷闁告鍠愬﹢渚€鏌呴弰蹇曞竼闁挎冻鎷�
    if (((abs(tke_x) >= ENERGY_XDISTANCE) || abs(tke_y) >= ENERGY_YDISTANCE))
    {
        up_t->has_energy = 1;
        ui_touch_msg_post(up_t);

        if (abs(tke_x) < ENERGY_XDISTANCE)
        {
            tke_x = 0;
        }
        if (abs(tke_y) < ENERGY_YDISTANCE)
        {
            tke_y = 0;
        }
        xdir = (tke_x < 0) ? 1 : 2;
        ydir = (tke_y < 0) ? 1 : 2;
        t.event = ELM_EVENT_TOUCH_ENERGY;
        t.x = (tke_x << 16) | (ENERGY_T_MS & 0xffff);
        t.y = (tke_y << 16) | (ydir << 8) | (xdir & 0xff);
        ui_touch_msg_post(&t);

    }
    else {
        ui_touch_msg_post(up_t);
    }

    memset(&tke, 0xff, sizeof(tke));
}
#else
static void tke_stop(int x, int y, struct touch_event* up_t)
{
    struct touch_event t = { 0 };
    int tke_x = 0;
    int tke_y = 0;
    uint8_t xdir, ydir;

    for (int i = 0; i < (ENERGY_NUM - 1); i++)
    {
        if ((tke[i].x == 0xffff) || (tke[i].y == 0xffff))
        {
            continue;
        }
        int tmp_x = (int)tke[i + 1].x - (int)tke[i].x;
        int tmp_y = (int)tke[i + 1].y - (int)tke[i].y;
        if (abs(tke_x) < abs(tmp_x))
        {
            tke_x = tmp_x;
        }
        if (abs(tke_y) < abs(tmp_y))
        {
            tke_y = tmp_y;
        }
        log_info("[%d], tke[i]x:0x%x, tke[i]y:0x%x", i, tke[i].x, tke[i].y);
        log_info("stke %d, %d\n", tke_x, tke_y);
    }
    log_info("stke END %d, %d\n", tke_x, tke_y);

    if (((abs(tke_x) >= ENERGY_XDISTANCE) || abs(tke_y) >= ENERGY_YDISTANCE))
    {
        up_t->has_energy = 1;
        ui_touch_msg_post(up_t);

        if (abs(tke_x) < ENERGY_XDISTANCE)
        {
            tke_x = 0;
        }
        if (abs(tke_y) < ENERGY_YDISTANCE)
        {
            tke_y = 0;
        }
        xdir = (tke_x < 0) ? 1 : 2;
        ydir = (tke_y < 0) ? 1 : 2;
        t.event = ELM_EVENT_TOUCH_ENERGY;
        t.x = (tke_x << 16) | (ENERGY_T_MS & 0xffff);
        t.y = (tke_y << 16) | (ydir << 8) | (xdir & 0xff);
        ui_touch_msg_post(&t);

    }
    else {
        ui_touch_msg_post(up_t);
    }

    memset(&tke, 0xff, sizeof(tke));

}
#endif
static void tpd_down(int raw_x, int raw_y, int x, int y, int p)
{
    struct touch_event t;
    static int first_x = 0;
    static int first_y = 0;
    static uint8_t move_flag = 0;

    if (x < 0)
    {
        x = 0;
    }
    if (x > (VK_X - 1))
    {
        x = VK_X - 1;
    }
    if (y < 0)
    {
        y = 0;
    }
    if (y > (VK_Y - 1))
    {
        y = VK_Y - 1;
    }
#if Y_MIRROR
    x = VK_X - x - 1;
#endif

#if X_MIRROR
    y = VK_Y - y - 1;
#endif

    if ((tp_last_staus == ELM_EVENT_TOUCH_DOWN) && (x == first_x) && (y == first_y))
    {
        tp_down_cnt++;
        if (tp_down_cnt < 30)
        {
            return;
        }
        tp_last_staus = ELM_EVENT_TOUCH_HOLD;
        tp_down_cnt = 0;

        t.event = tp_last_staus;
        t.x = x;
        t.y = y;
        ui_touch_msg_post(&t);
        return;
    }

    log_info("D[%4d %4d %4d]\n", x, y, p);
    if (tp_last_staus != ELM_EVENT_TOUCH_UP)
    {
        int x_move = abs(x - first_x);
        int y_move = abs(y - first_y);

        if (!move_flag && (x_move >= VK_X_MOVE || y_move >= VK_Y_MOVE) && (abs(x_move - y_move) >= VK_X_Y_DIFF))
        {
            if (x_move > y_move)
            {
                if (x > first_x)
                {
                    tp_last_staus = ELM_EVENT_TOUCH_R_MOVE;
                }
                else {
                    tp_last_staus = ELM_EVENT_TOUCH_L_MOVE;
                }

            }
            else {
                if (y > first_y)
                {
                    tp_last_staus = ELM_EVENT_TOUCH_D_MOVE;
                }
                else {
                    tp_last_staus = ELM_EVENT_TOUCH_U_MOVE;
                }
            }
            move_flag = 1;
        }
        else {
            if ((x == first_x) && (y == first_y))
            {
                return;
            }
            tp_last_staus = ELM_EVENT_TOUCH_MOVE;
            /* return; */
        }
        /* tp_last_staus = ELM_EVENT_TOUCH_HOLD; */
        tke_start(x, y);
    }
    else
    {
        tp_last_staus = ELM_EVENT_TOUCH_DOWN;
        first_x = x;
        first_y = y;
        move_flag = 0;
        tke_start(x, y);
    }

    t.event = tp_last_staus;
    t.x = x;
    t.y = y;

    ui_touch_msg_post(&t);
}
static volatile u8 g_is_tp_int_active = 0; 

static u8 tp_key_idle_query(void)
{
    return !g_is_tp_int_active;
}
REGISTER_LP_TARGET(tp_key_driver_target) = {
    .name = "tp_int",
    .is_idle = tp_key_idle_query,
};

void tp_int_active_cnt_deal(void)
{
    if(g_is_tp_int_active)
    {
        g_is_tp_int_active--;
    }
}
// u8 touch_count = 0;
// static int touch_down_timer = 0;
// static void touch_down_timer_cb(void * p)
// {
//     touch_count = 0;
//     printf("touch_count:%d\n", touch_count);
//     if (touch_down_timer) {
//         sys_timeout_del(touch_down_timer);
//         touch_down_timer = 0;
//     }

// }
#if NEW_LVGL_V8_DEMO
void my_spt5113_lvgl_read(int *x,int *y,int *press)
{
    uint8_t buf[7];
    i2c_read_8bit_regs(APP_DEV_ADDR, 0x00, buf, 7);
    *x = buf[4] | ((buf[3] & 0xF) << 8);
    *y = buf[6] | ((buf[5] & 0xF) << 8);

    // *press = (buf[2] != 0) ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
    *press = (buf[2] != 0) ? LV_INDEV_STATE_REL : LV_INDEV_STATE_PR;

    log_info("x:%d y:%d state:%d\n", *x, *y, *press);
    return; /* no more data to read */

}
#endif

static void tpd_up(int raw_x, int raw_y, int x, int y, int p)
{
    // printf("-------------------------tpd_up\n");
    // extern u8 poweroff_flag;
    // if(poweroff_flag == 1)//濞戞挸绉撮幖閿嬫償閺冨泦鏇㈠箺闂€鎰殤濞寸姾娉涢閬嶆嚊缂堢姴鐦ㄩ悘鐑囨嫹
    // {
    //     return;
    // }
    struct touch_event t = { 0 };
    // if(touch_down_timer == 0)
    // {
	//     touch_down_timer = sys_timeout_add(NULL, touch_down_timer_cb, 500);
    // }
    // //if(touch_count == 0)
    // // { 
    //     touch_count++; 
    // }
    // printf("touch_count:%d\n", touch_count);

    if (tp_last_staus == ELM_EVENT_TOUCH_UP)
    {
        return; // 闂傚倸鍊搁崐宄懊归崶褉鏋栭柡鍥ュ灩缁愭鏌熼悧鍫熺凡闁哄嫨鍎甸弻娑樷槈濡吋鎲煎銈冨劚閻楁捇寮诲澶婁紶闁告洦鍋€閸嬫捇骞栨笟鍥ㄦ櫆闂佽法鍣﹂幏锟�
    }

    if (x < 0)
    {
        x = 0;
    }
    if (x > (VK_X - 1))
    {
        x = VK_X - 1;
    }
    if (y < 0)
    {
        y = 0;
    }
    if (y > (VK_Y - 1))
    {
        y = VK_Y - 1;
    }

#if Y_MIRROR
    x = VK_X - x - 1;
#endif

#if X_MIRROR
    y = VK_Y - y - 1;
#endif

    log_info("U[%4d %4d %4d]\n", x, y, 0);

    tp_last_staus = ELM_EVENT_TOUCH_UP;
    tp_down_cnt = 0;
    t.event = tp_last_staus;
    t.x = x;
    t.y = y;

    //闂傚倸鍊搁崐宄懊归崶褉鏋栭柡鍥ュ灩缁愭鏌熼悧鍫熺凡闁告垹濮撮埞鎴︽偐鐎圭姴顥濈紓浣哄閸ㄥ爼寮婚敐澶婄闁挎繂鎲涢幘缁樼厸闁告侗鍠楅崐鎰版煛瀹€瀣瘈鐎规洘甯掕灒閻炴稈鈧厖澹曢梺鍝勭▉閸嬧偓闁稿鎸搁～婵嬵敆閸屾簽銊╂⒑閸濆嫯顫﹂柛鏃€鍨块獮鍐閵堝懎绐涙繝鐢靛Т鐎氼亞妲愰弴銏♀拻濞达絽鎽滅粔鐑樸亜閵夛附宕岀€规洘顨呴～婊堝焵椤掆偓椤曪綁顢曢敃鈧粻濠氭偣閸パ冪骇妞ゃ儲绻堝娲濞戞艾顣洪梺鐟板暱濞村嘲顕ユ繝鍋椽顢旈崨顏呭闂佽崵濮垫禍浠嬪礉瀹€鍕嚑闁硅揪闄勯悡娑㈡倵閿濆簼鎲鹃柣鎾冲悑椤ㄣ儵鎮欓懠顒傤唺缂備緡鍠楀畝鎼佸箖閻愬搫顫呴柕鍫濇閹锋椽鏌ｉ悩鍏呰埅闁告柨鐭傚鎼佸箣閿旂晫鍘搁柣搴秵娴滃爼鎮￠崗纰辨闁绘劘灏欑粻濠氭煛鐏炶濡块柍褜鍓ㄧ徊娲疾濠靛牏鐭嗛柍褜鍓熷濠氬磼濞嗘劗銈板┑鐐差槹濞茬喎鐣锋导鏉戠疀闁哄鐏濋崵鎴炵節閻㈤潧校闁肩懓澧界划濠氼敍閻愬鍘介梺纭呮彧缁插€燁暱闂備礁鎼幊蹇涘箖閸岀偛钃熼柨鐔哄Т绾惧吋淇婇婵勨偓鈧柛瀣崌瀵粙顢曢悢铚傚濠殿喗枪娴滎剟寮虫俊鍗恄stop闂傚倸鍊搁崐宄懊归崶褉鏋栭柡鍥ュ灩缁愭鏌熼悧鍫熺凡闁告垹濮撮埞鎴︽偐鐎圭姴顥濈紓浣哄閸ㄥ爼寮婚敐澶婄闁挎繂鎲涢幘缁樼厸闁告侗鍠楅崐鎰版煛瀹€瀣瘈鐎规洘甯掕灒閻炴稈鈧厖澹曢梺鍝勭▉閸嬧偓闁稿鎸搁～婵嬫倷椤掆偓椤忥拷!!!
    /* ui_touch_msg_post(&t); */

    tke_stop(x, y, &t);

}
//SPT5113C閻熸瑱闄勯幊娣欳閺夆晜绋戦崣鍡涙儓閿涘嫭鑰挎俊顖椻偓宕囩
void ctp_enter_sleep(void)
{
    uint8_t data;

    update_info("# spt5113c enter sleep.\r\n");

    data = 0xFF;
    i2c_write_8bit_regs(APP_DEV_ADDR, 0xFF, &data, 1);

    data = 0x03;
    i2c_write_8bit_regs(APP_DEV_ADDR, 0xE5, &data, 1);
}
void ctp_cst816d_enter_sleep_command(){
    ctp_enter_sleep();
}

//SPT5113C閻熸瑱闄勯幊娣欳闁哥偑鍊濋崯锟�
void ctp_exit_sleep(void)
{
    update_info("# spt5113c wake up firmware check.\r\n");

    spt5113c_firmware_update();
    tpd_up(0, 0, 0, 0, 0);
    
    run_state = RUN_STATE_PRE;
}

int  xjy_tp_update_ok = 0;
extern int xjy_tp_poweron_status;
#if TCFG_PAY_ALIOS_ENABLE		
extern char alipay_flag;
void xjy_poweroff_alipay(void* priv)
{
    if (!alipay_flag)
    {
        HS_IIC_Init();
        alipay_power_off();
    }
    alipay_flag = 0;
}
#endif

static void spt5113c_hw_init(void)
{
    uint8_t buf[6];
    uint8_t reg_addr[1];
    int i;
    int ret;

    memset(&tke, 0xff, sizeof(tke));
    ctp_delay_ms(20); 
    ret = system_iic_init(I2C_TP_ID, get_iic_config(I2C_TP_ID));
    spt5113c_firmware_update();

//     if (xjy_tp_poweron_status != 1)
//     {
//         ctp_enter_sleep();
// #if TCFG_PAY_ALIOS_ENABLE
//         os_time_dly(50);
//         HS_IIC_Init();
//         alipay_power_off();
// #endif		

//     }
//     else
//     {
// #if TCFG_PAY_ALIOS_ENABLE
//         sys_timeout_add(NULL, xjy_poweroff_alipay, 1000);
// #endif
//     }
}

#if NEW_LVGL_V8_DEMO
static bool spt5113c_lvgl_read(lv_touch_data_t* data)
{
    unsigned irq_state;
    unsigned char buf[7];
    static int x_last, y_last;

    i2c_read_8bit_regs(APP_DEV_ADDR, 0x00, buf, 7);
    data->point.x = buf[4] | ((buf[3] & 0xF) << 8);
    data->point.y = buf[6] | ((buf[5] & 0xF) << 8);
    x_last = data->point.x;
    y_last = data->point.y;
    data->state = (buf[2] != 0) ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
    // data->state = (buf[2] != 0) ? LV_INDEV_STATE_REL : LV_INDEV_STATE_PR;
    //y_printf("finger:%d, (%d, %d), %s\n", buf[0], data->point.x, data->point.y, (data->state == LV_INDEV_STATE_PR) ? "pressed" : "released");

    if ((data->point.x == VK_X) && (data->point.y == VK_Y))
    {
        vk_state = data->state;
    }

    return false; /* no more data to read */
}
void get_touch_x_y_status(uint16_t *x, uint16_t *y, uint8_t *status)
{
    *x = g_touch_data.point.x;
    *y = g_touch_data.point.y;
    *status = g_touch_data.state;
}
static void spt5113c_get_touch_xy(void)
{
    // if (!touch_flag)
    // {
    //     return;
    // }

    // touch_flag = 0;
    lv_touch_data_t touch_data;
    spt5113c_lvgl_read(&touch_data);
    g_touch_data.point.x = touch_data.point.x;
    g_touch_data.point.y = touch_data.point.y;
    g_touch_data.state = (touch_data.state == LV_INDEV_STATE_PR) ? 1 : 0;

    //y_printf("g_touch_data: (%d, %d), %s\n", g_touch_data.point.x, g_touch_data.point.y, (g_touch_data.state == LV_INDEV_STATE_PR) ? "released" : "pressed");
}

__attribute__((weak)) int lcd_touch_interrupt_event(const char *tp_task_name, u16 x, u16 y, u8 status)
{
    return 0;
}
#endif /* #if NEW_LVGL_V8_DEMO */

static void tp_port_wakeup_callback(P33_IO_WKUP_EDGE edge)
{
    //g_is_tp_int_active = 100;
}
static const struct _p33_io_wakeup_config tp_port = {
    .edge               = BOTH_EDGE,        //闁哥偑鍊濋崯瀣棘閻熸壆纭€闂侇偄顦扮€氾拷,闁告瑯鍨堕埀顒€顧€缁辩増绋夋繝鍌氱３婵炲瞼绗氬☉鎾愁儔濡惧嘲鈻界缓妤呭矗瀹€鍐彾婵炲矉鎷�
    // .filter      		= PORT_FLT_4ms,
    .gpio               = TCFG_TP_INT_IO,     //闁哥偑鍊濋崯瀣矗閿濆鍋撴径瀣仴
    .callback			= tp_port_wakeup_callback,
};
/*------------------
 * tp濞戞搩鍘介弻鍥煀瀹ュ洨鏋�
 * -----------------*/
static void tp_irq_callback(enum gpio_port port, u32 pin, enum gpio_irq_edge edge)
{
    //log_debug("port%d.%d:%d-cb1\n", port, pin, edge);
    touch_flag = 1;
    os_sem_post(&touch_sem);
}

struct gpio_irq_config_st tp_int_irq_config = {
    .pin = TCFG_TP_INT_IO,
    .irq_edge = PORT_IRQ_EDGE_FALL,
    .callback = tp_irq_callback,
    .irq_priority = 3,
};
void tp_irq_init(void)
{
    uint8_t port_x = TCFG_TP_INT_IO / IO_GROUP_NUM;
    uint16_t port_pin_x = BIT(TCFG_TP_INT_IO % IO_GROUP_NUM);
    tp_int_irq_config.pin = port_pin_x;
    #if (!TP_POWER_DOWN_EN)
    p33_io_wakeup_port_init(&tp_port);
    p33_io_wakeup_enable(TCFG_TP_INT_IO, 1);
    #endif
    log_debug("[%s] port_x:%x, port_pin_x:%x line = %d", __func__, port_x, port_pin_x, __LINE__);
    gpio_set_mode(IO_PORT_SPILT(TCFG_TP_INT_IO), PORT_INPUT_PULLUP_10K);
    log_debug("[%s] port_x:%x, port_pin_x:%x line = %d", __func__, port_x, port_pin_x, __LINE__);
    gpio_irq_config(port_x, &tp_int_irq_config);
    log_debug("[%s] port_x:%x, port_pin_x:%x line = %d", __func__, port_x, port_pin_x, __LINE__);
}

void tp_irq_deinit(void)
{
    gpio_irq_disable(IO_PORT_SPILT(TCFG_TP_INT_IO));
    gpio_set_mode(IO_PORT_SPILT(TCFG_TP_INT_IO), PORT_HIGHZ);
}

bool touch_read_pos(lv_indev_data_t* pData)
{
    uint8_t buf[7];
    static int x_last, y_last;

    // log_debug("[%s]  :%d ", __func__, __LINE__);

    i2c_read_8bit_regs(APP_DEV_ADDR, 0x00, buf, 7);
    pData->point.x = buf[4] | ((buf[3] & 0xF) << 8);
    pData->point.y = buf[6] | ((buf[5] & 0xF) << 8);
    uint16_t axis_tmp;
    axis_tmp = pData->point.x;
    // pData->point.x = 240 - pData->point.y;
    // pData->point.y = axis_tmp;

    // pData->point.x = pData->point.y;
    // pData->point.y = 240 - axis_tmp;

    x_last = pData->point.x;
    y_last = pData->point.y;
    // printf("x:%d y:%d\n", pData->point.x, pData->point.y);
    pData->state = (buf[2] != 0) ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
    if ((pData->point.x == VK_X) && (pData->point.y == VK_Y))
    {
        vk_state = pData->state;
    }
    // printf("buf[2]:%d buf[3]:%d" , buf[2], buf[3]);
    if (buf[2] != 0 || buf[3] & 0x80)
        {
            tpd_down(pData->point.x, pData->point.y, pData->point.x, pData->point.y, 0);
        //printf("tpd_tpd_down\n");
        }
    else if (buf[3] & 0x40)
        {
            tpd_up(pData->point.x, pData->point.y, pData->point.x, pData->point.y, 0);
        //printf("tpd_tpd_up\n");
    }
    // else{
    //     tpd_up(pData->point.x, pData->point.y, pData->point.x, pData->point.y, 0);
    // }

    return false; /* no more data to read */
}
u8 touch_count = 0;
static int touch_down_timer = 0;
static void touch_down_timer_cb(void * p)
{
    touch_count = 0;
    //printf("touch_count:%d\n", touch_count);
    if (touch_down_timer) {
        sys_timeout_del(touch_down_timer);
        touch_down_timer = 0;
    }

}
int tp_screen_on_timeout = 0;
static void tp_screen_on_timeout_cb()
{
    //ui_screen_recover(1);
    extern void tp_double_clic_recover();
    tp_double_clic_recover();
    touch_count = 0;
    if(tp_screen_on_timeout)
    {
        sys_timeout_del(tp_screen_on_timeout);
        tp_screen_on_timeout = 0;
    }
}
static void touch_interupt_task(void* p)
{
    int sem_timeout = 0;

    spt5113c_hw_init();
    ctp_delay_ms(2);
    os_sem_create(&touch_sem, 0);
    tp_irq_init();
    g_printf("[%s]  :%d ", __func__, __LINE__);

    while (1)
    {
        tp_step = TP_RUN_STEP_RUN_IDLE;
        // g_printf("[%s]  :%d ", __func__, __LINE__);
        os_sem_pend(&touch_sem, sem_timeout);
        tp_step = TP_RUN_STEP_RUN;
        // g_printf("[%s]  :%d ", __func__, __LINE__);
// #if NEW_LVGL_V8_DEMO
//         continue;
#if NEW_LVGL_V8_DEMO
        if(touch_flag){
            touch_flag = 0;
            spt5113c_get_touch_xy();
#if TP_DOUBLE_CLICK_WAKEUP
            touch_count = 1;
            extern uint8_t lv_get_screen_saver_status(void);
            if (lv_get_screen_saver_status() && touch_count == 1 && lcd_sleep_status()) {
            // if (get_screen_saver_status() && touch_count == 1) {
                if(!tp_screen_on_timeout)
                {
                    tp_screen_on_timeout = sys_timeout_add(NULL, tp_screen_on_timeout_cb, 80);
                }
                continue;
            }
#endif            
            if (lcd_touch_interrupt_event(TP_TASK_NAME, g_touch_data.point.x, g_touch_data.point.y, g_touch_data.state))
            {
                sem_timeout = 2;
                continue;
            }
            sem_timeout = 0;
        }
#else /* #if NEW_LVGL_V8_DEMO */
        memset(&PositonData, 0, sizeof(lv_indev_data_t));
        // log_debug("[%s]  :%d touch_flag:%d", __func__, __LINE__,touch_flag);
        if (touch_flag)
        {
            touch_count = 1;
            //printf("touch_count1: %d, lcd_sleep_status(): %d get_screen_saver_status() %d \n", touch_count, lcd_sleep_status(), get_screen_saver_status()); 
            touch_flag = 0;
            touch_read_pos(&PositonData);
            if (get_screen_saver_status() && touch_count == 1 && lcd_sleep_status()) {
            // if (get_screen_saver_status() && touch_count == 1) {
                if(!tp_screen_on_timeout)
                {
                    tp_screen_on_timeout = sys_timeout_add(NULL, tp_screen_on_timeout_cb, 80);
                }
            }
        }
#endif /* #if NEW_LVGL_V8_DEMO */
    }
}

void spt5113c_init(void)
{
    tp_step = TP_RUN_STEP_INIT;
    g_printf("[%s]  :%d ", __func__, __LINE__);
    task_create(touch_interupt_task, NULL, "touch_task");
}

void spt5113c_deinit(void)
{
    while (tp_step == TP_RUN_STEP_INIT)
    {
        os_time_dly(1);
    }

    tp_irq_deinit();
    while (tp_step == TP_RUN_STEP_RUN)
    {
        os_time_dly(1);
    }
    int ret = task_kill("touch_task");
    ASSERT(!ret);
    os_sem_del(&touch_sem, OS_DEL_ALWAYS);
    system_iic_deinit(__this->iic_hdl);

    gpio_set_mode(IO_PORT_SPILT(TCFG_TP_RESET_IO), PORT_HIGHZ);
    tp_step = TP_RUN_STEP_STOP;
}

static u8 tp_idle_query(void)
{
    return !tp_step;
}

// REGISTER_LP_TARGET(tp_lp_target) = {
//     .name = "tp_spt",
//     .is_idle = tp_idle_query,
// };

#endif
#endif