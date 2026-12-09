/**
 * @file main.c
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date release_20250731_202146
 *
 * @copyright Copyright (c) 2025
 *
 */

#include "../../lv_conf.h"
/*********************
 *      INCLUDES
 *********************/
#define _DEFAULT_SOURCE /* needed for usleep() */
#ifdef WIN32
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include "lv_drv_conf.h"
#endif

#include "../../lvgl/lvgl.h"
#include "../../lvgl/examples/lv_examples.h"
#include "../../lvgl/demos/lv_demos.h"
#include "../../lvgl/src/extra/libs/jlparse/lv_jlparse.h"
#include "../../lvgl/src/extra/libs/jlparse/lv_jlparse.h"
#include "../../lvgl/src/extra/libs/jlres/jlres.h"
#include "../../lvgl/src/misc/lv_lru.h"
#include "../../../lv_port_pc_vscode/ui/ui_get_res.h"
#include "cube.h"
#include "ui/lcd/lcd_drive.h"
#include "../../lvgl/demos/generated/gui_guider.h"
#include "ui_key_remap.h"
#include "key_driver.h"
#include "../../lvgl/examples/porting/lv_port_indev.h"
#if !WIN32

#define BOOL_DEFINE_CONFLICT
#include "asm/wdt.h"
#include "os/os_api.h"
#endif
#include "../../ui/ui.h"
#include "../../lvgl/lv_ui.h"
#include "../../lvgl/src/misc/lv_timer.h"
#include "ui_perf_trace.h" //移植自internal 9a25f333: 触摸/UI链路性能打点(定位卡顿用)
/*********************
 *      DEFINES
 *********************/

static void hal_deinit(void);

/*********************
 *  global variables
 *********************/
lv_ui guider_ui;

/**********************
 *  STATIC VARIABLES
 **********************/
#ifdef WIN32
static pthread_t thr_tick;    /* thread */
static bool end_tick = false; /* flag to terminate thread */
#endif

/**********************/ /**
                          *移植自demo_lcd_lvgl_api.c - 低功耗状态管理结构
                          *用于管理息屏、自动熄屏定时器等低功耗相关状态
                          *********************/
#define LVGL_TASK_NAME "ui"
void msleep(unsigned int ms);

// 移植自demo_lvgl_main.c - LVGL任务相关状态变量
static char lvgl_suspend_flag = 0; // LVGL挂起标志: 0-正常运行, 1-已挂起
static bool module_group_in_deal = false;
static bool module_msg_in_deal = false;
volatile static char lvgl_timerout_msg_remain_flag = 2;
static char lvgl_touch_msg_remain_cnt;
static char lvgl_key_msg_remain_cnt;
static char lvgl_touch_timer_status; // 0:轮询定时器关闭  1:轮询定时器打开
static int lvgl_touch_timeout_id;
static u16 lvgl_timeout_id = 0;

// 按键处理相关静态变量(移植自demo_lvgl_main.c)
static struct key_event s_drop_key;        // 按键延迟重试缓存
static struct key_event s_last_key;        // 上一次按键状态
static u16 lvgl_drop_key_hande_timeout_id; // 按键重试超时ID

/* 移植自internal 9a25f333: ui_perf_trace 打点设施全局量(声明见 apps/common/include/ui_perf_trace.h) */
#if UI_PERF_TRACE_ON
int ui_perf_trace_en = 1;                  // 总开关,调试器置0可静默边沿打点
unsigned int ui_perf_th_handler_ms = 15;   // lv_timer_handler 单次耗时告警阈值
unsigned int ui_perf_th_flush_ms = 10;     // GPU反压/DBI/TE/渲染 等待告警阈值
unsigned int ui_perf_th_loop_ms = 50;      // ui任务主循环单圈间隔告警阈值
volatile uint32_t ui_perf_t_irq = 0;       // T0: TP中断进入时刻(ISR内写入)
volatile uint32_t ui_perf_t_wake = 0;      // T1: touch_task信号量唤醒时刻
volatile uint32_t ui_perf_t_i2c = 0;       // T2: I2C读点完成时刻
volatile uint32_t ui_perf_t_post = 0;      // T3: post UI_MSG_TOUCH 时刻
volatile uint32_t ui_perf_t_key_raw = 0;   // K0_RAW: 扫描首次见到新键值(消抖前)
volatile uint32_t ui_perf_t_key_down = 0;  // K0_D: 按下消抖完成
volatile uint32_t ui_perf_t_key_up = 0;    // K0_U: 抬起消抖完成
volatile uint32_t ui_perf_t_key_nokey = 0; // K0_N: NO_KEY(双击判定窗口结束)
volatile uint32_t ui_perf_t_key_post = 0;  // K2: UI_MSG_KEY投递到ui任务成功
#endif
//新增：定义电源/主页按键值，用于单击亮灭屏、双击切页等特殊处理
#define KEY_POWER_HOME  KEY_AD_NUM0
enum
{
    UI_MSG_TOUCH = 1,
    UI_MSG_ENCODER,
    UI_MSG_KEY,
    UI_MSG_TIMER_TIMEOUT,
    UI_MSG_MODULE_CHANGE,
    UI_MSG_MODULE_CHANGE_REFRESH_NOW,
    UI_MSG_SUSPEND,
    UI_MSG_RESUME,
    UI_MSG_RPC_FUNC,
    //新增：霍尔开关亮灭屏消息类型
    UI_MSG_HALL_SCREEN_SAVER,     //霍尔开关-进入屏保/息屏
    UI_MSG_HALL_SCREEN_RECOVER,   //霍尔开关-退出屏保/亮屏
    //新增：触摸双击唤醒
    UI_MSG_TP_DOUBLE_CLICK_RECOVER,
};
enum LVGL_Q_USER_TYPE {
    LVGL_Q_USER_TYPE_TOUCH = 0x10000,//从这个立即数开始是为了删消息池使用,不可更改
    LVGL_Q_USER_TYPE_KEY = 0x20000,
};
// 移植自demo_lvgl_main.c - 触摸事件结构体
struct touch_event
{
    u16 x;
    u16 y;
    u8 status;
};

typedef struct
{
    u8 init : 1;                 // 初始化标志
    u8 lcd_bl_idle_flag : 1;     // 背光空闲标志(用于低功耗判断)
    u8 lcd_need_keep_open : 1;   // 需要保持屏幕开启标志(某些场景禁止息屏)
    u8 open_flag : 1;            // 屏幕开启标志
    u16 ui_auto_shut_down_timer; // 自动熄屏定时器ID
    u16 shut_down_time;          // 熄屏时间(秒)
} lv_server_env_t;

// 屏保状态标志(1-处于屏保/息屏状态, 0-正常工作状态)
static u8 screen_saver_status = 0;

// 低功耗环境变量实例
static lv_server_env_t __ui_display = {0};
#define __this (&__ui_display)

/*============================================================================*/
/*移植自demo_lcd_lvgl_api.c - 低功耗相关函数声明                              */
/*============================================================================*/
// 系统接口声明(需要根据实际SDK实现补充)
extern int lcd_sleep_ctrl(u8 enter);                                          // LCD睡眠控制(OK)
extern int lcd_sleep_status(void);                                            // 获取LCD睡眠状态(OK)
extern void lcd_bl_open(void);                                                // 开启LCD背光(OK?)
extern void lcd_wait_busy(void);                                              // 等待LCD操作完成(OK)
extern void lcd_clear(u32 color, int xstart, int xend, int ystart, int yend); // 清屏(OK)
extern void ble_client_module_enable(u8 en);
//extern void lvgl_ui_key_set_send_event_cb(int (*cb)(struct key_event *key));
// 低功耗管理函数声明
static void lv_screen_saver(void *p);       // 进入屏保(息屏)
static int lv_screen_recover(void);         // 退出屏保(亮屏)
static void lv_lcd_sleep_in(void);          // LCD进入睡眠
static void lv_lcd_sleep_out(void);         // LCD退出睡眠
static void lv_auto_shut_down_enable(void); // 开启自动熄屏定时器
static u8 lv_auto_shut_down_disable(void);  // 关闭自动熄屏定时器
void lv_screen_manage_init(void);           // 初始化息屏管理
uint8_t lv_get_screen_saver_status(void);   // 获取屏保状态
void lv_set_screen_saver_status(u8 status); // 设置屏保状态
void lv_ui_auto_shut_down_re_run(void);     // 重置自动熄屏定时器
int ui_disp_line_buf_uninit();
int ui_gpu_buf_release();
void gpu_free_all_tasks();
static int lvgl_ui_relate_init();
static int lvgl_ui_relate_uninit();

// 移植自demo_lvgl_main.c - LVGL任务挂起/恢复接口
void lvgl_ui_task_suspend_resume(uint8_t state); // LVGL任务挂起/恢复
u8 lvgl_ui_is_suspended(void);                   // 获取LVGL挂起状态

// 移植自demo_lvgl_main.c - 事件处理辅助函数
void lv_set_touch_timer_status(u8 status);                // 设置触摸轮询定时器状态
static void lvgl_key_drop_key_handle_timeout_cb(void *p); // 按键重试超时回调
static void lvgl_timer_event_timeout(void *p);            // LVGL定时器超时回调
static void lv_set_timer_read_touch_mode(u16 x, u16 y, u8 status);
/*============================================================================*/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

int lvgl_main(int argc, char **argv);

#ifdef WIN32
int main(int argc, char **argv)
{
    // printf("%s %d",__func__,__LINE__);
    return lvgl_main(argc, argv);
}
#endif

/*============================================================================*/
/*移植自demo_lcd_lvgl_api.c - 低功耗相关函数实现                              */
/*============================================================================*/

/**
 * @brief 背光空闲状态查询(用于低功耗判断)
 * @return 1-空闲(可关闭), 0-忙碌(需保持)
 * @note 移植自demo_lcd_lvgl_api.c，可注册为低功耗目标
 */
static u8 lv_lcd_bl_idle_query(void)
{
    return __this->lcd_bl_idle_flag;
}

// 低功耗目标注册(需要系统支持REGISTER_LP_TARGET宏)
REGISTER_LP_TARGET(lv_lcd_backlight_lp_target) = {
    .name = "lv_lcd_backlight",
    .is_idle = lv_lcd_bl_idle_query,
};
/**
 * @brief 获取屏保状态
 * @return 1-处于屏保/息屏状态, 0-正常工作状态
 */
uint8_t lv_get_screen_saver_status(void)
{
    return screen_saver_status;
}

/**
 * @brief 设置屏保状态
 * @param status 1-设置进入屏保, 0-退出屏保
 */
void lv_set_screen_saver_status(u8 status)
{
    screen_saver_status = status;
}

/**
 * @brief 重置自动熄屏定时器(有触摸/按键操作时调用,延长熄屏时间)
 * @note 移植自demo_lcd_lvgl_api.c，用于用户交互时重置熄屏倒计时
 */
void lv_ui_auto_shut_down_re_run(void)
{
#if TCFG_UI_SHUT_DOWN_TIME // 需要宏定义开启自动熄屏功能
    if (__this->ui_auto_shut_down_timer)
    {
        // 系统定时器重置接口(需要根据实际SDK实现)
        sys_timer_re_run(__this->ui_auto_shut_down_timer);
    }
#endif
}

/**
 * @brief 开启自动熄屏定时器
 * @note 移植自demo_lcd_lvgl_api.c，在用户无操作超时后自动进入息屏
 */
static void lv_auto_shut_down_enable(void)
{
    u32 rets;
    __asm__ volatile("%0 = rets":"=r"(rets));
#if TCFG_UI_SHUT_DOWN_TIME
    if (!__ui_display.init) {
        return;
    }
    // if (bt_get_call_status() != BT_CALL_HANGUP) {
    //     LV_LOG_INFO("%s call_status:%d", __func__, bt_get_call_status());
    //     return;
    // }
    if (__this->lcd_need_keep_open) {
        LV_LOG_INFO("need keep open");
        return;
    }
    if (__this->ui_auto_shut_down_timer == 0) {
        if (__ui_display.shut_down_time == 0) {
            __ui_display.shut_down_time = 10;
        }
        if (__ui_display.shut_down_time > 20) {
            /* __ui_display.shut_down_time = 20; */
        }
        LV_LOG_INFO("[%s]time:%d rets:0x%x\n", __func__, __ui_display.shut_down_time, rets);
        __this->ui_auto_shut_down_timer = sys_timeout_add(NULL, lv_screen_saver, __ui_display.shut_down_time * 1000 * 2);
    }
#endif
}

/**
 * @brief 关闭自动熄屏定时器
 * @return true-定时器已关闭, false-定时器未开启
 * @note 移植自demo_lcd_lvgl_api.c
 */
static u8 lv_auto_shut_down_disable(void)
{
#if TCFG_UI_SHUT_DOWN_TIME
    if (__this->ui_auto_shut_down_timer)
    {
        sys_timeout_del(__this->ui_auto_shut_down_timer);
        __this->ui_auto_shut_down_timer = 0;
        return true;
    }
    return false;
#endif
    return false;
}

/**
 * @brief LCD进入睡眠(低功耗模式)
 * @note 移植自demo_lcd_lvgl_api.c，关闭LCD显示和相关硬件
 *
 * 修复说明：
 * 1. 增加入口日志，方便追踪调用时机
 * 2. 确保在LVGL挂起后才调用此函数
 * 3. 按正确的顺序关闭硬件
 */
static void lv_lcd_sleep_in(void)
{
    y_printf("[707lvgl] lv_lcd_sleep_in called, init=%d, sleep_status=%d\n",
             __ui_display.init, lcd_sleep_status());

    if (!__ui_display.init)
    {
        y_printf("[707lvgl] lv_lcd_sleep_in: not initialized, return\n");
        return;
    }
    __this->open_flag = 0;

    if (!lcd_sleep_status())
    {
        y_printf("[707lvgl] lv_lcd_sleep_in: entering lowpower mode!\n");

        // 1. 关闭BLE模块(如果有)
        // ble_client_module_enable(0);
        // 息屏前切到锁屏壁纸，顺便释放卡片占用的资源
        // gui_scr_t *lockpage = ui_get_scr(custom_gui_fonts.hGUI_SCREEN_LOCKEDPAGE);
        // ui_load_scr_anim(&guider_ui, lockpage,LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);

        // 2. 清屏避免残影
        y_printf("[707lvgl] lv_lcd_sleep_in: clearing screen...\n");
        lcd_clear(0, 0, lcd_get_screen_width() - 1, 0, lcd_get_screen_height() - 1);

        // 3. 进入低功耗(需要SDK提供接口)
        y_printf("[707lvgl] lv_lcd_sleep_in: calling lcd_sleep_ctrl(true)...\n");
        lcd_sleep_ctrl(true);
        lcd_wait_busy();

        // 4. 释放显示缓冲区和GPU资源(如果有)
        y_printf("[707lvgl] lv_lcd_sleep_in: releasing resources...\n");
        lvgl_ui_relate_uninit();

        __this->lcd_bl_idle_flag = 1;
        lv_set_screen_saver_status(1); // 设置进入屏保状态

        y_printf("[707lvgl] lv_lcd_sleep_in: lowpower mode entered!\n");
    }
    else
    {
        y_printf("[707lvgl] lv_lcd_sleep_in: already in sleep mode\n");
    }
}

/**
 * @brief LCD退出睡眠(恢复正常显示)
 * @note 移植自demo_lcd_lvgl_api.c
 */
static void lv_lcd_sleep_out(void)
{
    if (!__ui_display.init)
    {
        return;
    }

    if (__this->open_flag)
    {
        return; // 已经开启,直接返回
    }

    if (lv_get_screen_saver_status())
    {
        y_printf("[707lvgl]lv_lcd_sleep_out,exit lowpower mode!\n");
        // ble_client_module_enable(1);
        __this->open_flag = 1;
        lv_auto_shut_down_enable(); // 重新开启自动熄屏定时器
        lcd_sleep_ctrl(false);      // 退出低功耗
        lcd_wait_busy();            // 等待LCD就绪
    }
}

/**
 * @brief 进入屏保(息屏低功耗)
 * @param p 未使用参数,兼容定时器回调函数格式
 * @note 移植自demo_lcd_lvgl_api.c，流程：关闭定时器→挂起LVGL→LCD睡眠
 *
 * 修复说明：
 * 1. 定时器回调只发送消息，不直接执行低功耗操作
 * 2. 由主循环统一处理低功耗状态转换，避免竞争条件
 * 3. 增加调试打印，方便追踪执行流程
 */
static void lv_screen_saver(void *p)
{
    // 增加调试打印，确认定时器被触发
    y_printf("[707lvgl] lv_screen_saver triggered, lcd_sleep_status=%d\n", lcd_sleep_status());
    if (!lcd_sleep_status())
    {
        y_printf("[707lvgl] Set suspend flag directly\n");
        //关闭自动息屏定时器
        lv_auto_shut_down_disable();
        //lvgl挂起
        lvgl_ui_task_suspend_resume(0);
        lv_lcd_sleep_in();
    }
}
// 用于霍尔开关 关盖息屏
// 修改说明：改为通过post消息方式，避免在中断/定时器回调中直接调用低功耗接口触发断言
void hall_screen_saver()
{
    int err;
    int msg[2];

    // 如果已经是屏保状态，直接返回
    if (lv_get_screen_saver_status()) {
        return;
    }

    // 消息结构：msg[0] = 消息类型, msg[1] = 保留参数
    msg[0] = UI_MSG_HALL_SCREEN_SAVER;
    msg[1] = 0;

    // 向LVGL任务发送消息，让屏保逻辑在LVGL任务上下文中执行
    err = os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg), msg);
    if (err) {
        r_printf("[707lvgl] hall_screen_saver post msg failed: %d\n", err);
    } else {
        y_printf("[707lvgl] hall_screen_saver post msg success\n");
    }
}
/**
 * @brief 退出屏保(亮屏恢复)
 * @return 0-成功退出, 1-未处于屏保状态
 * @note 移植自demo_lcd_lvgl_api.c，流程：LCD唤醒→开背光→全屏刷新
 */
static int lv_screen_recover(void)
{
    if (lv_get_screen_saver_status())
    {
        // 1.LCD退出低功耗
        lv_lcd_sleep_out();
        __this->lcd_bl_idle_flag = 0;

        // 2.等待LCD就绪(如果有电源重新初始化需求)
#if LCD_POWER_DOWN_EN
        lcd_reinit_wait_finish();
#endif
        // 3.开启屏幕背光
        lcd_bl_open();

        // 4.清除屏保状态
        lv_set_screen_saver_status(0);

        // 5.LVGL全屏刷新(使用LVGL内部接口使整个屏幕无效化触发重绘)
        lv_area_t area_p;
        area_p.x1 = 0;
        area_p.y1 = 0;
        area_p.x2 = lcd_get_screen_width();
        area_p.y2 = lcd_get_screen_height();
        _lv_inv_area(NULL, &area_p);

        return 0;
    }
    return 1;
}
// 用于触摸双击亮屏
// 修改说明：改为通过post消息方式，避免在中断/定时器回调中直接调用低功耗接口触发断言
void tp_double_clic_recover()
{
#if TP_DOUBLE_CLICK_WAKEUP
    int err;
    int msg[2];

    // 如果不是屏保状态，直接返回
    if (!lv_get_screen_saver_status()) {
        return;
    }

    // 消息结构：msg[0] = 消息类型, msg[1] = 保留参数
    msg[0] = UI_MSG_TP_DOUBLE_CLICK_RECOVER;
    msg[1] = 0;

    // 向LVGL任务发送消息，让亮屏逻辑在LVGL任务上下文中执行
    err = os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg), msg);
    if (err) {
        r_printf("[707lvgl] hall_screen_recover post msg failed: %d\n", err);
    } else {
        y_printf("[707lvgl] hall_screen_recover post msg success\n");
    }
#endif
}
// 用于霍尔开关 开盖亮屏
// 修改说明：改为通过post消息方式，避免在中断/定时器回调中直接调用低功耗接口触发断言
void hall_screen_recover()
{
    int err;
    int msg[2];

    // 如果不是屏保状态，直接返回
    if (!lv_get_screen_saver_status()) {
        return;
    }

    // 消息结构：msg[0] = 消息类型, msg[1] = 保留参数
    msg[0] = UI_MSG_HALL_SCREEN_RECOVER;
    msg[1] = 0;

    // 向LVGL任务发送消息，让亮屏逻辑在LVGL任务上下文中执行
    err = os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg), msg);
    if (err) {
        r_printf("[707lvgl] hall_screen_recover post msg failed: %d\n", err);
    } else {
        y_printf("[707lvgl] hall_screen_recover post msg success\n");
    }
}
/**
 * @brief 初始化息屏管理
 * @note 移植自demo_lcd_lvgl_api.c，在lvgl_main初始化时调用
 */
void lv_screen_manage_init(void)
{
    __this->init = 1;
    // 添加自动熄屏定时器
    lv_auto_shut_down_enable();
}

/**
 * @brief 获取LVGL挂起状态
 * @return 1-已挂起, 0-正常运行
 * @note 移植自demo_lvgl_main.c
 */
u8 lvgl_ui_is_suspended(void)
{
    return lvgl_suspend_flag;
}

/**
 * @brief LVGL任务挂起/恢复控制接口
 * @param state 1-恢复(RESUME), 0-挂起(SUSPEND)
 * @note 移植自demo_lvgl_main.c，用于外部模块控制LVGL运行状态
 *       完整实现需要配合消息机制和信号量同步
 */
void lvgl_ui_task_suspend_resume(uint8_t state)
{
    // 完整实现需要以下内容：
    // 1.定义UI_MSG_SUSPEND、UI_MSG_RESUME消息类型
    // 2.使用os_taskq_post_type发送挂起/恢复消息到LVGL任务
    // 3.在LVGL主循环中处理这些消息
    // 4.使用信号量同步等待挂起/恢复完成
    //
    OS_SEM sem_wait;
    int err;
    int msg[2];
    u8 is_need_wait = 1;
    msg[0] = state ? UI_MSG_RESUME : UI_MSG_SUSPEND;
    msg[1] = (int)&sem_wait;

    if (!strcmp(os_current_task(), LVGL_TASK_NAME))
    {
        // 当前如果不在lvgl线程则需要等待
        is_need_wait = 0;
        msg[1] = 0;
    }

    os_sem_create(&sem_wait, 0);
    err = os_taskq_post_type(LVGL_TASK_NAME, Q_MSG, ARRAY_SIZE(msg), msg);
    if (err)
    {
        printf("lvgl_ui_start_stop post err=%d\n", err);
    }
    else
    {
        if (is_need_wait)
        {
            err = os_sem_pend(&sem_wait, 300);
            ASSERT(err != OS_TIMEOUT, "%s %s no response\n", __FUNCTION__, state ? "RESUME" : "SUSPEND");
        }
    }
    os_sem_del(&sem_wait, OS_DEL_ALWAYS);
}

static int lvgl_ui_relate_init()
{
    return 0;
}

static int lvgl_ui_relate_uninit()
{
    g_printf("--707LVGL ui relate uninit.--\n");
    gpu_free_all_tasks();
    ui_disp_line_buf_uninit();
    ui_gpu_buf_release();
    return 0;
}

/**
 * @brief 设置触摸轮询定时器状态
 * @param status 0-关闭, 1-打开
 * @note 移植自demo_lvgl_main.c
 */
void lv_set_touch_timer_status(u8 status)
{
    lvgl_touch_timer_status = status;
}
void lv_port_get_touch_x_y_status(struct touch_event *e, u16 *x, u16 *y, u8 *status)
{
    *x = e->x;
    *y = e->y;
    *status = e->status;
}
static void lv_set_timer_read_touch_mode(u16 x, u16 y, u8 status)
{
    struct touch_event event;
    event.x = x;
    event.y = y;
    event.status = status;
    g_printf("<%s>[%d]tp_event.x=%d,tp_event.y=%d,tp_event.status=%d\n",__func__,__LINE__,event.x,event.y,event.status);
    lv_indev_timer_read_touch(&event);
    lv_indev_set_touch_timer_en(1);
}

int lcd_touch_interrupt_event(const char *tp_task_name, u16 x, u16 y, u8 status)
{
    int err;
    //g_printf("<%s>[%d]tp.x=%d,tp.y=%d,tp.status=%d\n",__func__,__LINE__,x,y,status);
    if (lvgl_suspend_flag) {
        g_printf("<%s>[%d]tp.x=%d,tp.y=%d,tp.status=%d\n",__func__,__LINE__,x,y,status);
        return 0;
    }
    //g_printf("<%s>[%d]tp.x=%d,tp.y=%d,tp.status=%d\n",__func__,__LINE__,x,y,status);
    lv_ui_auto_shut_down_re_run();

    if (status) {
        //g_printf("<%s>[%d]tp.x=%d,tp.y=%d,tp.status=%d\n",__func__,__LINE__,x,y,status);
        //检测到触摸,创建定时器启用轮询
        if (!lvgl_touch_timer_status) {//这个标志是用来防止多次发消息
            int msg[4];
            msg[0] = UI_MSG_TOUCH;
            msg[1] = (int)x;
            msg[2] = (int)y;
            msg[3] = (int)status;
            g_printf("<%s>[%d]tp.x=%d,tp.y=%d,tp.status=%d\n",__func__,__LINE__,x,y,status);
            err = os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg), msg);
            if (err) {
                printf("lvgl touch msg drop2 err = %d\n", err);
                return err;
            }
            lvgl_touch_timer_status = 1;
        }

        return 0;
    }

    return 0;

}
/**
 * @brief LVGL定时器超时回调
 * @param p 未使用参数
 * @note 移植自demo_lvgl_main.c，当LVGL有定时器需要处理时触发
 *       此函数会向LVGL任务发送UI_MSG_TIMER_TIMEOUT消息
 */
static void lvgl_timer_event_timeout(void *p)
{
    int err;
    int msg[2];
    msg[0] = UI_MSG_TIMER_TIMEOUT;
    lvgl_timeout_id = 0;
    err = task_queue_post_event(LVGL_TASK_NAME, msg, ARRAY_SIZE(msg));
    if (err)
    {
        printf("lvgl_timer_event_timeout post_ui_msg err=%d\n", err);
    }
    else
    {
        lvgl_timerout_msg_remain_flag = 1;
    }
}

/**
 * @brief 按键发送失败重试超时回调
 * @param p 未使用参数
 * @note 移植自demo_lvgl_main.c
 */
static void lvgl_key_drop_key_handle_timeout_cb(void *p)
{
    int msg[2 + sizeof(struct key_event) / 4];
    msg[0] = UI_MSG_KEY;
    memcpy(&msg[1], &s_drop_key, sizeof(struct key_event));

    if (os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg), msg))
    {
        puts("lvgl_key_event_handler post failed 0\n");
        lvgl_drop_key_hande_timeout_id = sys_timeout_add(NULL, lvgl_key_drop_key_handle_timeout_cb, 30);
    }
    else
    {
        ++lvgl_key_msg_remain_cnt;
        lvgl_drop_key_hande_timeout_id = 0;
    }
}
/**
 * @brief 按键事件处理回调(用于按键唤醒和消息分发)
 * @note 移植自demo_lvgl_main.c，在按键事件处理中调用
 *       当检测到屏保状态时,按键操作会自动唤醒屏幕
 *       否则将按键事件封装为消息发送到LVGL任务处理
 *
 * @param key 按键事件结构体指针
 * @return 1-接管事件, 0-不处理
 *
 * 使用说明:
 * 1. 在ui_key_remap.c或按键驱动中注册此回调
 * 2. 此函数会自动处理屏保唤醒和正常状态下的按键分发
 * 3. 需要定义struct key_event结构体和相关按键动作宏
 */
/*
 * down事件不发给UI,等到按键抬起后up事件拆分为2次事件发给UI
 * 这样做的好处是能区分出短按和长按,例如按键短按和长按分别有不同UI功能时
 * */

static int lvgl_key_event_handler(struct key_event *key)
{
    int ret = 0;
    int msg_p[2 + sizeof(struct key_event) / 4];

    //编码器旋钮
    if (key->event == KEY_ACTION_RDEC_ROTATE) {
        // 707彩屏仓没有编码器旋钮
        return 1;//接管事件
    }

    if ((key->event == KEY_ACTION_UP) && (key->value != s_last_key.value)) {
        puts("lvgl_key_event_handler post failed 1\n");
        return 1;
    }

    if (key->event == KEY_ACTION_LVGL_DOWN) {
        //按下事件不发给UI
        s_last_key.value = key->value;
        s_last_key.event = key->event;
        return -EINVAL;
    }

    if (lvgl_drop_key_hande_timeout_id) {
        puts("lvgl_key_event_handler post failed 2\n");
        return 1;
    }

    if (lvgl_key_msg_remain_cnt > 2) {
        puts("lvgl_key_event_handler post failed 3\n");
        goto __retry;
    }


    //新增：电源键UP事件抑制 - 不拆分投递，等待后续的CLICK/DOUBLE_CLICK/LONG事件
    //这样避免了"LVGL先处理DOWN+UP触发UI元素，然后才执行息屏"的问题
    if (key->event == KEY_ACTION_UP) {
        //新增：电源键的UP事件不投递给LVGL，由后续的CLICK/DOUBLE_CLICK/LONG事件统一处理
        if (key->value == KEY_POWER_HOME) {
            s_last_key.event = key->event;
            return 1; // 消费UP事件，不投递
        }
        //原代码：非电源键保持原有UP拆分逻辑
        u8 event_split = 2;
        g_printf("<%s>[%d]lvgl key event->type:%d  key->event:%d  key->value:%d", __func__,__LINE__,key->type, key->event, key->value);
        if (s_last_key.event == KEY_ACTION_HOLD || s_last_key.event == KEY_ACTION_LONG) {
            //长按后的抬起UI只响应一次up
            event_split = 1;
        }
        //按键抬起后才开始分发2次key事件,一次down 一次up
        s_last_key.event = key->event;
        for (int i = 0; i < event_split; i++) {
            msg_p[0] = UI_MSG_KEY;
            if (event_split == 2) {
                key->event = (i == 0) ? KEY_ACTION_LVGL_DOWN : KEY_ACTION_UP;
            }

            memcpy(&msg_p[1], key, sizeof(struct key_event));

            if (os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg_p), msg_p))   {
                r_printf("lvgl_key_event_handler post failed 4");
                goto  __retry;
            } else {
                s_last_key.value = key->value;
                ++lvgl_key_msg_remain_cnt;
            }
        }
    }
    //新增：添加DOUBLE_CLICK、TRIPLE_CLICK事件投递支持
    else if (key->event == KEY_ACTION_LONG || key->event == KEY_ACTION_HOLD ||
             key->event == KEY_ACTION_CLICK ||
             key->event == KEY_ACTION_DOUBLE_CLICK ||   //新增：双击事件
             key->event == KEY_ACTION_TRIPLE_CLICK) {   //新增：三击事件

        msg_p[0] = UI_MSG_KEY;
        memcpy(&msg_p[1], key, sizeof(struct key_event));

        s_last_key.event = key->event;
        g_printf("<%s>[%d]lvgl key event->type:%d  key->event:%d  key->value:%d",  __func__,__LINE__,key->type, key->event, key->value);
        if (os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg_p), msg_p)) {
            r_printf("lvgl_key_event_handler post failed 4");
            goto  __retry;
        } else {
            s_last_key.value = key->value;
            ++lvgl_key_msg_remain_cnt;
        }
    }

    return 1;

__retry:

    if ((key->event == KEY_ACTION_UP) && (key->value == s_last_key.value)) {
        memcpy(&s_drop_key, key, sizeof(struct key_event));
        lvgl_drop_key_hande_timeout_id = sys_timeout_add(NULL, lvgl_key_drop_key_handle_timeout_cb, 30);
    }

    return 1;
}
/**
 * @brief 消息模型相关接口
 * @param 
 * @note 移植自br35sdk:lvgl_main.c
 */
_WEAK_ int gui_scr_action_cb_ext(int page_id, int action)
{
    return 0;
}
void gui_scr_action_cb(int page_id, int action)
{
    for (const struct ui_screen_action_handler *p = ui_screen_action_handler_begin; p < ui_screen_action_handler_end; p++) {
        if (p->page_id == page_id) {
            p->onchange(action);
            break;
        }
    }
    gui_scr_action_cb_ext(page_id, action);
}

static void gui_varable_reg_action_change(const struct ui_varable_reg_t *p, int access, gui_msg_data_t *data, gui_msg_data_type_t data_type)
{
    if (access == 0 && p->get_set_value_cb) {
        p->get_set_value_cb(0);
    }

    switch (data_type) {
    case VALUE_CHAR:
    case VALUE_BOOL:
        if (access == 0) {
            data->value_int = *(u8 *)p->ptr;
        } else if (access == 1) {
            *(u8 *)p->ptr = data->value_int;
        }
        break;
    case VALUE_SHORT:
        if (access == 0) {
            data->value_int = *(u16 *)p->ptr;
        } else if (access == 1) {
            *(u16 *)p->ptr = data->value_int;
        }
        break;
    case VALUE_INT:
        if (access == 0) {
            data->value_int = *(u32 *)p->ptr;
        } else if (access == 1) {
            *(u32 *)p->ptr = data->value_int;
        }
        break;
    case VALUE_COORD:
        if (access == 0) {
            data->value_int = *(lv_coord_t *)p->ptr;
        } else if (access == 1) {
            *(lv_coord_t *)p->ptr = data->value_int;
        }
        break;
    case VALUE_STRING:
        if (access == 0) {
            data->value_string = p->ptr;
        } else if (access == 1) {
            strcpy(p->ptr, (char *)data->value_string);
        }
        break;
    case VALUE_COLOR:
        if (access == 0) {
            data->value_color = *(lv_color_t *)p->ptr;
        } else if (access == 1) {
            *(lv_color_t *)p->ptr = data->value_color;
        }
        break;
    case VALUE_POINT:
        if (access == 0) {
            data->value_point = *(lv_point_t *)p->ptr;
        } else if (access == 1) {
            *(lv_point_t *)p->ptr = data->value_point;
        }
        break;

    case VALUE_DATE:
        if (access == 0) {
            data->value_date = *(lv_calendar_date_t *)p->ptr;
        } else if (access == 1) {
            *(lv_calendar_date_t *)p->ptr = data->value_date;
        }
        break;
    case VALUE_TIME:
        if (access == 0) {
            data->value_time = *(struct tm *)p->ptr;
        } else if (access == 1) {
            *(struct tm *)p->ptr = data->value_time;
        }
        break;
    case VALUE_ARRAY:
        if (access == 0) {
            data->value_array.ptr = p->ptr;
            data->value_array.len = p->len;
        } else if (access == 1) {
            memcpy(p->ptr, (char *)data->value_array.ptr, data->value_array.len);
        }
        break;
    }

    if (access == 1 && p->get_set_value_cb) {
        p->get_set_value_cb(1);
    }
}

static struct list_head list_head = LIST_HEAD_INIT(list_head);
static struct list_head group_list_head = LIST_HEAD_INIT(group_list_head);
static spinlock_t list_spinlock;
static spinlock_t group_list_spinlock;

enum LVGL_MODULE_MSG_TYPE {
    LVGL_MODULE_MSG_CONST_OR_VALUE = 0x10000,//从这个立即数开始是为了删消息池使用,不可更改
    LVGL_MODULE_MSG_PTR = 0x20000,
    LVGL_MODULE_MSG_GROUP = 0x40000,
};

typedef struct {
    struct list_head entry;
    u32 msg_id;
    u32 msg_len;
    enum LVGL_MODULE_MSG_TYPE msg_type;
    char data[];
} lvgl_module_msg_t;

typedef struct {
    struct list_head entry;
    struct list_head head;
    spinlock_t spinlock;
    u32 group_id;
} lvgl_module_msg_group_t;
int lvgl_module_msg_send_global_ptr(unsigned int msg_id, const void *ptr, unsigned int len, char refr_now)
{
    if (lvgl_suspend_flag) {
        printf("lvgl_module_msg_send_global_ptr_or_value suspended \n");
        return -1;
    }


    if (!strcmp(os_current_task(), LVGL_TASK_NAME)) {
        int error = 0;
        if (!module_msg_in_deal) {
            module_msg_in_deal = true;
            if (gui_msg_send(msg_id, (void *)ptr, len)) {
                printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, msg_id);
                error = -1;
            }
            module_msg_in_deal = false;
            return error;
        }
    }


    int err;
    int msg[5];
    msg[0] = refr_now ? UI_MSG_MODULE_CHANGE_REFRESH_NOW : UI_MSG_MODULE_CHANGE;
    msg[1] = LVGL_MODULE_MSG_CONST_OR_VALUE;
    msg[2] = msg_id;
    msg[3] = (int)ptr;
    msg[4] = len;

    err = os_taskq_del_type(LVGL_TASK_NAME, Q_MSG | LVGL_MODULE_MSG_CONST_OR_VALUE | msg_id);
    if (err == 0) {
        printf("lvgl_module_msg_send_global_ptr_or_value[%u] del\n", msg_id);
    }
    err =  os_taskq_post_type(LVGL_TASK_NAME, Q_MSG | LVGL_MODULE_MSG_CONST_OR_VALUE | msg_id, ARRAY_SIZE(msg), msg);
    if (err) {
        printf("lvgl_module_msg_send_global_ptr_or_value err=%d\n", err);
    }
    return err;

}
int lvgl_module_msg_send_string(unsigned int msg_id, const char *string, char refr_now)
{
    return lvgl_module_msg_send_global_ptr(msg_id, (const void *)string, 4, refr_now);
}
int lvgl_module_msg_send_value(unsigned int msg_id, unsigned int value, char refr_now)
{
    return lvgl_module_msg_send_global_ptr(msg_id, (const void *)value, 4, refr_now);
}
void *lvgl_module_msg_get_ptr(unsigned int msg_id, unsigned int len)
{
    if (lvgl_suspend_flag) {
        printf("lvgl_module_msg_get_ptr suspended \n");
        return NULL;
    }

    lvgl_module_msg_t *p = malloc(sizeof(lvgl_module_msg_t) + len);
    LV_ASSERT_MALLOC(p);
    p->msg_id = msg_id;
    p->msg_len = len;
    return p->data;
}

int lvgl_module_msg_send_ptr(void *ptr, char refr_now)
{
    if (ptr == NULL) {
        return -1;
    }

    // if (lvgl_suspend_flag) {
    //     printf("lvgl_module_msg_send_ptr suspended \n");
    //     free(ptr);
    //     return -1;
    // }

    // lvgl_module_msg_t *p = (lvgl_module_msg_t *)ptr - 1;
    lvgl_module_msg_t *p = (lvgl_module_msg_t *)((char *)ptr - offsetof(lvgl_module_msg_t, data));
    if (lvgl_suspend_flag) {
        printf("lvgl_module_msg_send_ptr suspended \n");
        free(p);
        return -1;
    }

    if (!strcmp(os_current_task(), LVGL_TASK_NAME)) {
        int error = 0;
        if (!module_msg_in_deal) {
            module_msg_in_deal = true;
            if (gui_msg_send(p->msg_id, (void *)p->data, p->msg_len)) {
                printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, p->msg_id);
                error = -1;
            }
            free(p);
            module_msg_in_deal = false;
            return error;
        }
    }

    spin_lock(&list_spinlock);
    list_add_tail(&p->entry, &list_head);
    spin_unlock(&list_spinlock);

    int err;
    int msg[3];
    msg[0] = refr_now ? UI_MSG_MODULE_CHANGE_REFRESH_NOW : UI_MSG_MODULE_CHANGE;
    msg[1] = LVGL_MODULE_MSG_PTR;
    msg[2] = (int)p;

    err = os_taskq_del_type(LVGL_TASK_NAME, Q_MSG | LVGL_MODULE_MSG_PTR | p->msg_id);
    if (err == 0) {
        printf("lvgl_module_msg[%d] del\n", p->msg_id);

        //同时把链表里面的节点内存释放掉
        struct list_head *pos, *node;
        lvgl_module_msg_t *oldp;
        char find = 0;
        spin_lock(&list_spinlock);
        list_for_each_safe(pos, node, &list_head) {
            oldp = list_entry(pos, lvgl_module_msg_t, entry);
            if (oldp && oldp->msg_id == p->msg_id) {
                list_del(&oldp->entry);
                spin_unlock(&list_spinlock);
                free(oldp);
                find = 1;
                break;
            }
        }
        ASSERT(find, "%s list_del failed!\n", __FUNCTION__);
        if (!find) {
            spin_unlock(&list_spinlock);
        }

    }
    err =  os_taskq_post_type(LVGL_TASK_NAME, Q_MSG | LVGL_MODULE_MSG_PTR | p->msg_id, ARRAY_SIZE(msg), msg);
    if (err) {
        printf("lvgl_module_msg_send err=%d\n", err);

        spin_lock(&list_spinlock);
        list_del(&p->entry);
        spin_unlock(&list_spinlock);
        free(p);
    }
    return err;
}


void *lvgl_module_group_create(unsigned int group_id)
{
    if (lvgl_suspend_flag) {
        printf("lvgl_module_msg_group_create suspended \n");
        return NULL;
    }

    lvgl_module_msg_group_t *pgroup = malloc(sizeof(lvgl_module_msg_group_t));
    LV_ASSERT_MALLOC(pgroup);

    spin_lock_init(&pgroup->spinlock);
    INIT_LIST_HEAD(&pgroup->head);
    pgroup->group_id = group_id;

    spin_lock(&group_list_spinlock);
    list_add_tail(&pgroup->entry, &group_list_head);
    spin_unlock(&group_list_spinlock);

    return pgroup;

}

int lvgl_module_msg_group_add_global_ptr(void *group, unsigned int msg_id, const void *ptr, unsigned int len)
{
    if (group == NULL) {
        return -1;
    }

    if (lvgl_suspend_flag) {
        printf("lvgl_module_msg_group_add_global_ptr_or_value suspended \n");
        return -1;
    }

    lvgl_module_msg_group_t *pgroup = group;

    lvgl_module_msg_t *p = malloc(sizeof(lvgl_module_msg_t) + 4);
    LV_ASSERT_MALLOC(p);
    p->msg_type = LVGL_MODULE_MSG_CONST_OR_VALUE;
    p->msg_id = msg_id;
    p->msg_len = len;
    *(int *)p->data = (int)ptr;

    spin_lock(&pgroup->spinlock);
    list_add_tail(&p->entry, &pgroup->head);
    spin_unlock(&pgroup->spinlock);

    return 0;
}
int lvgl_module_msg_group_add_value(void *group, unsigned int msg_id, unsigned int value)
{
    return lvgl_module_msg_group_add_global_ptr(group, msg_id, (void *)value, 4);
}

int lvgl_module_msg_group_add_string(void *group, unsigned int msg_id, const char *string)
{
    return lvgl_module_msg_group_add_global_ptr(group, msg_id, (const void *)string, 4);
}

void *lvgl_module_msg_group_add_ptr(void *group, unsigned int msg_id, unsigned int len)
{
    if (group == NULL) {
        return NULL;
    }

    if (lvgl_suspend_flag) {
        printf("lvgl_module_msg_group_add_ptr suspended \n");
        return NULL;
    }

    lvgl_module_msg_group_t *pgroup = group;

    lvgl_module_msg_t *p = malloc(sizeof(lvgl_module_msg_t) + len);
    LV_ASSERT_MALLOC(p);
    p->msg_type = LVGL_MODULE_MSG_PTR;
    p->msg_id = msg_id;
    p->msg_len = len;

    spin_lock(&pgroup->spinlock);
    list_add_tail(&p->entry, &pgroup->head);
    spin_unlock(&pgroup->spinlock);

    return p->data;
}

int lvgl_module_msg_group_send(void *group, char refr_now)
{
    if (group == NULL) {
        return -1;
    }

    lvgl_module_msg_group_t *pgroup = group;

    if (lvgl_suspend_flag) {
        printf("lvgl_module_msg_group_send suspended \n");

        spin_lock(&group_list_spinlock);
        list_del(&pgroup->entry);
        spin_unlock(&group_list_spinlock);

        lvgl_module_msg_t *p, *n;
        list_for_each_entry_safe(p, n, &pgroup->head, entry) {
            free(p);
        }

        free(pgroup);

        return -1;
    }

    if (!strcmp(os_current_task(), LVGL_TASK_NAME)) {
        if (!module_group_in_deal) {
            module_group_in_deal = true;

            spin_lock(&group_list_spinlock);
            list_del(&pgroup->entry);
            spin_unlock(&group_list_spinlock);

            lvgl_module_msg_t *p, *n;
            int error = 0;
            list_for_each_entry_safe(p, n, &pgroup->head, entry) {
                if (p->msg_type == LVGL_MODULE_MSG_CONST_OR_VALUE) {
                    if (gui_msg_send(p->msg_id, (void *)(*(int *)p->data), p->msg_len)) {
                        printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, p->msg_id);
                        error = -1;
                    }
                } else if (p->msg_type == LVGL_MODULE_MSG_PTR) {
                    if (gui_msg_send(p->msg_id, (void *)p->data, p->msg_len)) {
                        printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, p->msg_id);
                        error = -1;
                    }
                }
                free(p);
            }
            free(pgroup);

            module_group_in_deal = false;
            return error;
        }
    }

    int err;
    int msg[3];
    msg[0] = refr_now ? UI_MSG_MODULE_CHANGE_REFRESH_NOW : UI_MSG_MODULE_CHANGE;
    msg[1] = LVGL_MODULE_MSG_GROUP;
    msg[2] = (int)pgroup;

    err = os_taskq_del_type(LVGL_TASK_NAME, Q_MSG | LVGL_MODULE_MSG_GROUP | pgroup->group_id);
    if (err == 0) {
        printf("lvgl_module_msg[%d] del\n", pgroup->group_id);

        //同时把组链表里面的节点内存释放掉
        struct list_head *pos, *node;
        lvgl_module_msg_group_t *oldg;
        char find = 0;
        spin_lock(&group_list_spinlock);
        list_for_each_safe(pos, node, &group_list_head) {
            oldg = list_entry(pos, lvgl_module_msg_group_t, entry);
            if (oldg && oldg->group_id == pgroup->group_id) {
                list_del(&oldg->entry);
                spin_unlock(&group_list_spinlock);

                lvgl_module_msg_t *oldp;
                //同时把链表里面的节点内存释放掉,链表已经脱钩,不需要保护
                list_for_each_safe(pos, node, &oldg->head) {
                    oldp = list_entry(pos, lvgl_module_msg_t, entry);
                    list_del(&oldp->entry);
                    free(oldp);
                }

                free(oldg);
                find = 1;
                break;
            }
        }
        ASSERT(find, "%s list_del failed!\n", __FUNCTION__);
        if (!find) {
            spin_unlock(&group_list_spinlock);
        }

    }
    err =  os_taskq_post_type(LVGL_TASK_NAME, Q_MSG | LVGL_MODULE_MSG_GROUP | pgroup->group_id, ARRAY_SIZE(msg), msg);
    if (err) {
        printf("lvgl_module_group_send err=%d\n", err);

        spin_lock(&group_list_spinlock);
        list_del(&pgroup->entry);
        spin_unlock(&group_list_spinlock);

        lvgl_module_msg_t *p, *n;
        list_for_each_entry_safe(p, n, &pgroup->head, entry) {
            free(p);
        }

        free(pgroup);
    }
    return err;
}

int lvgl_module_varable_reg_send(unsigned int msg_id, char refr_now)
{
    for (const struct ui_varable_reg_t *p = ui_varable_reg_tab_begin; p < ui_varable_reg_tab_end; p++) {
        if (p->msg_id == msg_id) {
            lvgl_module_msg_send_global_ptr(msg_id, p->ptr, p->len, refr_now);
            break;
        }
    }

    return 0;
}


int lvgl_module_varable_reg_group_add(void *group, unsigned int msg_id)
{
    for (const struct ui_varable_reg_t *p = ui_varable_reg_tab_begin; p < ui_varable_reg_tab_end; p++) {
        if (p->msg_id == msg_id) {
            lvgl_module_msg_group_add_global_ptr(group, msg_id, p->ptr, p->len);
            break;
        }
    }

    return 0;
}

int lvgl_module_varable_reg_group_send(void *group, char refr_now)
{
    return lvgl_module_msg_group_send(group, refr_now);
}

static void lvgl_module_msg_deal(int *msg)
{
    if (msg[1] == LVGL_MODULE_MSG_CONST_OR_VALUE) {
        if (gui_msg_send(msg[2], (void *)msg[3], msg[4])) {
            printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, msg[2]);
        }

    } else if (msg[1] == LVGL_MODULE_MSG_PTR) {
        lvgl_module_msg_t *p = (lvgl_module_msg_t *)msg[2];
        if (gui_msg_send(p->msg_id, (void *)p->data, p->msg_len)) {
            printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, p->msg_id);
        }
        spin_lock(&list_spinlock);
        list_del(&p->entry);
        spin_unlock(&list_spinlock);
        free(p);
    } else if (msg[1] == LVGL_MODULE_MSG_GROUP) {
        lvgl_module_msg_group_t *pgroup = (lvgl_module_msg_group_t *)msg[2];

        spin_lock(&group_list_spinlock);
        list_del(&pgroup->entry);
        spin_unlock(&group_list_spinlock);

        lvgl_module_msg_t *p, *n;
        list_for_each_entry_safe(p, n, &pgroup->head, entry) {
            if (p->msg_type == LVGL_MODULE_MSG_CONST_OR_VALUE) {
                if (gui_msg_send(p->msg_id, (void *)(*(int *)p->data), p->msg_len)) {
                    printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, p->msg_id);
                }
            } else if (p->msg_type == LVGL_MODULE_MSG_PTR) {
                if (gui_msg_send(p->msg_id, (void *)p->data, p->msg_len)) {
                    printf("%s[%d] gui msg_id[%d] had unsubscribe\r\n", __func__, __LINE__, p->msg_id);
                }
            }
            free(p);
        }
        free(pgroup);
    }
}

static void lvgl_rpc_post_func_deal(int msg[])
{
    if (msg[1] == 0) {
        ((void (*)(void))msg[2])();
    } else if (msg[1] == 1) {
        ((void (*)(int))msg[2])(msg[3]);
    } else if (msg[1] == 2) {
        ((void (*)(int, int))msg[2])(msg[3], msg[4]);
    } else if (msg[1] == 3) {
        ((void (*)(int, int, int))msg[2])(msg[3], msg[4], msg[5]);
    } else if (msg[1] == 4) {
        ((void (*)(int, int, int, int))msg[2])(msg[3], msg[4], msg[5], msg[6]);
    } else if (msg[1] == 5) {
        ((void (*)(int, int, int, int, int))msg[2])(msg[3], msg[4], msg[5], msg[6], msg[7]);
    }
}

int lvgl_rpc_post_func(void (*rpc_func)(void *, ...), int argc, ...)
{
    int err;

    if (lvgl_suspend_flag) {
        printf("lvgl_rpc_post suspended \n");
        return -1;
    }

    int msg[8];

    msg[0] = UI_MSG_RPC_FUNC;
    msg[1] = argc;
    msg[2] = (int)rpc_func;

    ASSERT(argc <= ARRAY_SIZE(msg) - 3, "%s argc too long!\n", __FUNCTION__);

    va_list argptr;
    va_start(argptr, argc);
    for (int i = 0; i < argc; i++) {
        msg[i + 3] = va_arg(argptr, int);
    }
    va_end(argptr);


_RETRY:
    err = os_taskq_post_type(LVGL_TASK_NAME, Q_USER, ARRAY_SIZE(msg), msg);
    if (err) {
        printf("lvgl_rpc_post_func err=%d\n", err);
        msleep(20);
        goto _RETRY;
    }
    return 0;
}

/*============================================================================*/
//移植自internal 88586051: 新增：判断当前活动屏是否为"禁止熄屏"界面(升级屏)，替代从未被置1的死标志 during_power_on_off
//升级屏: 升级中灭屏会中断升级流程(原仅KEY CLICK分支单独挡UPGRADE，现统一收口到本函数)
//注意: 只能在ui任务上下文调用(内部读LVGL活动屏)
//release适配: internal原版还判断GUI_SCREEN_POWER_ON/GUI_SCREEN_POWER_OFF(开关机屏)，
//release的gui_screen_id_t枚举(generated/common.h)只有WALLPAPER/CHARGE/SYS_SET/UPGRADE，
//无开关机屏，故仅保留UPGRADE判断
static int lvgl_scr_screen_off_forbidden(void)
{
    gui_scr_t *act_scr = gui_scr_get_act();
    if (act_scr) {
        int id = (int)gui_scr_get_id(act_scr);
        return (id == GUI_SCREEN_UPGRADE); //release适配: 仅升级屏(internal另含POWER_ON/POWER_OFF)
    }
    return 0;
}
int during_power_on_off = 0; //已废弃:全工程从未置1；禁止熄屏判断改用上面的 lvgl_scr_screen_off_forbidden()
int lvgl_main(int argc, char **argv)
{
    (void)argc; /*Unused*/
    (void)argv; /*Unused*/

    printf("Hello lvgl");

    printf("%s %d", __func__, __LINE__);
    mem_stats();

    /*Initialize LVGL*/
    lv_init();
    printf("%s %d", __func__, __LINE__);
    mem_stats();
    /*Initialize the HAL (display, input devices, tick) for LVGL*/
    extern void hal_init(void);
    hal_init(); // 5k
    // 移植自br35的lvglsdk，触摸和按键的初始化使用lv_port_indev_init();
    extern void lv_port_indev_init(void);
    lv_port_indev_init();
    extern void lv_port_fs_init(void);
    lv_port_fs_init();

    // 移植自demo_lvgl_main.c - 初始化息屏管理(需在LVGL初始化完成后调用)
    lv_screen_manage_init();
    lvgl_suspend_flag = 0;
    setup_ui(&guider_ui);
    events_init(&guider_ui);
    custom_init(&guider_ui);
    // LVGL按键回调注册 todo:修改ui_key_remap.c
    lvgl_ui_key_set_send_event_cb(lvgl_key_event_handler);

    printf("%s %d", __func__, __LINE__);
    mem_stats();
    //是否正在运行开关机页面的标志位
    extern int during_power_on_off;
    // 移植自demo_lvgl_main.c - 低功耗框架的关键变量
    int msg[8] = {0}; // 消息缓冲区
    int ret;          // 消息接收结果
    lvgl_touch_timer_status = 0;
    char lvgl_task_pend_timeout_refr_flag = 0; // 模型改变刷新标志
    u32 time_till_next;
    u8 timeout = 3;

    // 刷新第一帧不需要事件触发
    time_till_next = lv_timer_handler();
    if (time_till_next != 0xFFFFFFFF)
    {
        sys_hi_timeout_add(NULL, lvgl_timer_event_timeout, time_till_next);
    }


    while (1)
    {
        // 移植自demo_lvgl_main.c - 使用阻塞式消息接收
        // 正常状态: timeout=3, 最多阻塞3ms
        // 挂起状态: timeout=0, 无限期阻塞直到有消息(唤醒)
        ret = os_taskq_pend_timeout(NULL, msg, ARRAY_SIZE(msg), timeout);

        if (ret != OS_TASKQ && ret != OS_TIMEOUT)
        {
            printf("lvgl_main_task os_taskq_pend err=%d %d\n", ret, msg[0]);
            continue;
        }

        // 移植自demo_lvgl_main.c - 屏保/低功耗相关消息处理
        if (ret == OS_TIMEOUT)
        {
            if (lvgl_task_pend_timeout_refr_flag == 0)
            {
                // 超时但没有模型改变消息，继续等待
                continue;
            }
            else
            {
                // 有模型改变消息需要刷新
                puts("ui task pend timeout, module change happend\n");
            }
            lvgl_task_pend_timeout_refr_flag = 0;
        }
        else if (ret == OS_TASKQ)
        {
            // 有消息需要处理
            if (msg[1] == UI_MSG_SUSPEND)
            {
                timeout = 0;
                lvgl_suspend_flag = 1;

                if (msg[2]) {
                    os_sem_post((OS_SEM *)msg[2]);
                }
                continue;
            }
            else if (msg[1] == UI_MSG_RESUME)
            {
                timeout = 3;
                lvgl_suspend_flag = 0;

                lv_screen_recover();

                if (msg[2]) {
                    os_sem_post((OS_SEM *)msg[2]);
                }                
            }
            else if (msg[1] == UI_MSG_TOUCH)
            {
#if 0 //移植自internal 88586051: during_power_on_off为全工程从未置1的死标志,原判断保留备查
                // 处于开关机页面时不响应
                if(during_power_on_off)continue;
#endif
                //移植自internal 88586051: 升级屏不响应触摸(检查act scr,替代死标志during_power_on_off)。
                //★吞事件路径必须落到循环底部 lv_timer_handler()+刷新定时器重排,不能continue:
                //continue既跳过该次刷新,又因cnt<=0门控打断sys_timeout刷新链——定时器到期消息被排在
                //触摸消息前消费时,重排被cnt>0拦住,随后触摸消息再continue跳过底部,泵就死了:
                //LVGL从此不再刷新,屏亮着但UI冻结
                if (lvgl_scr_screen_off_forbidden())
                {
                    y_printf("[707lvgl] touch msg on no-sleep screen(upgrade), ignored\n");
                }
                else
                {
                    // 移植自demo_lvgl_main.c - 触摸唤醒处理
                    g_printf("[UI_MSG_TOUCH]lv_set_timer_read_touch_mode\n");
                    lv_set_timer_read_touch_mode((u16)msg[2], (u16)msg[3], (u8)msg[4]);
                }
            }
            else if (msg[1] == UI_MSG_KEY)
            {
                // 移植自demo_lvgl_main.c - 按键唤醒处理
                --lvgl_key_msg_remain_cnt;
#if 0 //移植自internal 88586051: during_power_on_off为全工程从未置1的死标志,原判断与原分发结构保留备查
                // 处于开关机页面时不响应
                if(during_power_on_off)continue;
                //新增：获取按键事件结构体，用于后续事件类型判断
                struct key_event *key_e = (struct key_event *)&msg[2];

                // 屏保状态：任何按键事件都唤醒屏幕
                if (lv_get_screen_saver_status())
                {
                    // 检测到屏保状态,按键唤醒
                    lvgl_ui_task_suspend_resume(1);
                    continue; // 消费掉按键事件,不传递给UI
                }

                //新增：电源/主页按键的特殊事件分发(单击息屏/双击切页/长按预留)
                if (key_e->value == KEY_POWER_HOME) {
                    switch (key_e->event) {
                    case KEY_ACTION_CLICK:
                        // 单击：进入息屏
                        lv_screen_saver(NULL);
                        continue;
                    case KEY_ACTION_DOUBLE_CLICK:
                        //新增：双击切换到独立特殊页面
                        //TODO: 在此调用 ui_load_scr 切换到目标页面
                        y_printf("[707lvgl] KEY_POWER_HOME double click -> switch page\n");
                        // ui_shutdown_restart_reboot_show();
                        continue;
                    case KEY_ACTION_LONG:
                        // 跳转sys_set界面
                        {
                            gui_scr_t *screen = ui_get_scr(GUI_SCREEN_SYS_SET);
                            if (screen) {
                                ui_load_scr_anim(&guider_ui, screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, true);
                            }
                        }
                        continue;
                    case KEY_ACTION_HOLD:
                        //新增：持续长按预留
                        continue;
                    default:
                        // 电源键的LVGL_DOWN/UP不会到达这里(已在handler中抑制)
                        continue;
                    }
                }

                // 非电源键事件：传递给LVGL输入系统正常处理
                if (lvgl_suspend_flag) {
                    continue;
                }
                lv_indev_timer_read_key(key_e);
#else
                //移植自internal 88586051: 升级屏不响应按键(检查act scr,替代从未置1的死标志during_power_on_off)。
                //★吞键路径必须落到循环底部 lv_timer_handler()+刷新定时器重排,不能continue(同下方
                //KEY_ACTION_LONG 的 continue→break 修复,移植自internal 977be91c):continue既跳过该次刷新,
                //又因cnt<=0门控打断sys_timeout刷新链——定时器到期消息被排在按键消息前消费时,重排被
                //cnt>0拦住,随后按键消息再continue跳过底部,泵就死了:LVGL从此不再刷新,屏亮着但UI冻结
                if (lvgl_scr_screen_off_forbidden())
                {
                    y_printf("[707lvgl] key msg on no-sleep screen(upgrade), ignored\n");
                }
                else
                {
                    //新增：获取按键事件结构体，用于后续事件类型判断
                    struct key_event *key_e = (struct key_event *)&msg[2];

                    // 屏保状态：任何按键事件都唤醒屏幕
                    if (lv_get_screen_saver_status())
                    {
                        // 检测到屏保状态,按键唤醒
                        lvgl_ui_task_suspend_resume(1);
                        continue; // 消费掉按键事件,不传递给UI
                    }

                    //新增：电源/主页按键的特殊事件分发(单击息屏/双击切页/长按进sys_set)
                    if (key_e->value == KEY_POWER_HOME) {
                        switch (key_e->event) {
                        case KEY_ACTION_CLICK:
                            // 单击：进入息屏
                            lv_screen_saver(NULL);
                            continue;
                        case KEY_ACTION_DOUBLE_CLICK:
                            //新增：双击切换到独立特殊页面
                            //TODO: 在此调用 ui_load_scr 切换到目标页面
                            y_printf("[707lvgl] KEY_POWER_HOME double click -> switch page\n");
                            // ui_shutdown_restart_reboot_show();
                            continue;
                        case KEY_ACTION_LONG:
                            // 跳转sys_set界面
                            //新增(移植自internal 977be91c):此处必须 break,不能 continue。ui_load_scr_anim
                            //只把 sys_set 挂上,首帧要靠循环底部的 lv_timer_handler() 才会画出。原 continue
                            //既跳过该刷新,又因按键消息计数把刷新定时器重排卡死( cnt<=0 门控),
                            //新屏要等下一条非按键消息(如触摸)驱动刷新才显示——表现即"长按没反应,摸一下才弹"。
                            //break 后由下方 else 跳过 lv_indev_timer_read_key(电源键不进LVGL输入系统),
                            //落到循环底部 lv_timer_handler() 完成绘制;此时 cnt 已减到 0,定时器重排也正常。
                            {
                                gui_scr_t *screen = ui_get_scr(GUI_SCREEN_SYS_SET);
                                if (screen) {
                                    ui_load_scr_anim(&guider_ui, screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, true);
                                }
                            }
                            break;
                        case KEY_ACTION_HOLD:
                            //新增：持续长按预留(sys_set 已由 LONG 那帧画出,HOLD 无需再刷新)
                            continue;
                        default:
                            // 电源键的LVGL_DOWN/UP不会到达这里(已在handler中抑制)
                            continue;
                        }
                        //仅 KEY_ACTION_LONG 走 break 到此:电源键不经 LVGL 输入系统,直接落到
                        //循环底部 lv_timer_handler() 把刚加载的 sys_set 画出来
                    }
                    else {
                        // 非电源键事件：传递给LVGL输入系统正常处理
                        if (lvgl_suspend_flag) {
                            continue;
                        }
                        lv_indev_timer_read_key(key_e);
                    }
                } //else(非禁熄屏屏)结束:禁熄屏屏吞键路径由此落到循环底部,保住刷新链
#endif
            }
            else if(msg[1] == UI_MSG_MODULE_CHANGE || msg[1] == UI_MSG_MODULE_CHANGE_REFRESH_NOW)
            {
                lvgl_module_msg_deal(&msg[1]);

                if (msg[1] == UI_MSG_MODULE_CHANGE) {

                    if (timer_get_ms() - lv_get_timer_handler_start_time_ms() < 20) {//对于不需要立刻刷屏的模型改变的消息,限制最大间隔20毫秒刷屏一次
                        /*printf("UI_MSG_MODULE_CHANGE DELAY");*/
                        lvgl_task_pend_timeout_refr_flag = 1;
                        continue;
                    } else {
                        /*printf("UI_MSG_MODULE_CHANGE REFRESH NOW");*/
                    }
                }
            }
            else if (msg[1] == UI_MSG_RPC_FUNC) 
            {
                // 处于开关机页面时不响应
                if(during_power_on_off)continue;
                lvgl_rpc_post_func_deal(&msg[1]);
            }
            else if (msg[1] == UI_MSG_TIMER_TIMEOUT)
            {
                lvgl_timerout_msg_remain_flag = 2; // 标记LVGL定时器超时消息已经消耗掉
            }
            else if (msg[1] == UI_MSG_HALL_SCREEN_SAVER)
            {
                //新增：霍尔开关-进入屏保/息屏消息处理
                y_printf("[707lvgl] UI_MSG_HALL_SCREEN_SAVER received\n");
#if 0 //移植自internal 88586051: during_power_on_off为全工程从未置1的死标志,原判断保留备查
                // 处于开关机页面时不响应
                if(during_power_on_off)continue;
                if (!lv_get_screen_saver_status())
                {
                    lv_screen_saver(NULL);
                    continue;
                }
#else
                //移植自internal 88586051: 升级屏禁止熄屏(霍尔关盖息屏同样拦截，检查act scr)。
                //吞掉后不continue:须落到循环底部lv_timer_handler+定时器重排保住刷新链
                //(同UI_MSG_KEY/UI_MSG_TOUCH吞事件路径,continue会打断sys_timeout刷新链致UI冻结)
                if (lvgl_scr_screen_off_forbidden())
                {
                }
                else if (!lv_get_screen_saver_status())
                {
                    lv_screen_saver(NULL);
                    continue;
                }
#endif
            }
            else if (msg[1] == UI_MSG_HALL_SCREEN_RECOVER)
            {
                // 处于开关机页面时不响应
                if(during_power_on_off)continue;
                //新增：霍尔开关-退出屏保/亮屏消息处理
                y_printf("[707lvgl] UI_MSG_HALL_SCREEN_RECOVER received\n");
                //lv_screen_recover();
                if (lv_get_screen_saver_status())
                {
                    // 检测到屏保状态,hall唤醒
                    lvgl_ui_task_suspend_resume(1);
                    continue; // 消费掉hall事件,不传递给UI
                }
            }
            else if (msg[1] == UI_MSG_TP_DOUBLE_CLICK_RECOVER)
            {
                // 处于开关机页面时不响应
                if(during_power_on_off)continue;
#if TP_DOUBLE_CLICK_WAKEUP
                //新增：触摸双击亮屏
                y_printf("[707lvgl] UI_MSG_TP_DOUBLE_CLICK_RECOVER received\n");
                //lv_screen_recover();
                if (lv_get_screen_saver_status())
                {
                    // 检测到屏保状态,按键唤醒
                    lvgl_ui_task_suspend_resume(1);
                    continue; // 消费掉触摸双击事件,不传递给UI
                }
#endif
            }
        }

        // 移植自demo_lvgl_main.c - 根据挂起状态决定是否刷新LVGL
        if (lvgl_suspend_flag)
        {
            // 挂起状态，跳过LVGL刷新，等待下一次消息唤醒
            // 此时timeout=0，主循环会阻塞等待
            time_till_next = 0xFFFFFFFF;
        }
        else
        {
            // 正常状态，执行LVGL定时器处理
            time_till_next = lv_timer_handler();
        }

#ifdef WIN32
        usleep(1 * 1000);
        lv_tick_inc(10);
#endif

        // 移植自demo_lvgl_main.c - LVGL定时器管理
        // 如果有LVGL定时器需要处理，注册超时回调
        if (lvgl_key_msg_remain_cnt <= 0)
        { // 按键事件已处理完
            if (time_till_next != 0xFFFFFFFF)
            {
                if (lvgl_timerout_msg_remain_flag == 2)
                {
                    lvgl_timerout_msg_remain_flag = 0;
                    lvgl_timeout_id = sys_timeout_add(NULL, lvgl_timer_event_timeout, time_till_next < 3 ? 3 : time_till_next);
                }
                else if (lvgl_timerout_msg_remain_flag == 1)
                {
                    lvgl_timerout_msg_remain_flag = 0;
                    // 删除旧的超时事件
                    if (os_taskq_del_type(LVGL_TASK_NAME, Q_EVENT))
                    {
                        // 可能由于定时器和LVGL任务不同导致执行乱序,不过不会造成不良影响
                    }
                    lvgl_timeout_id = sys_timeout_add(NULL, lvgl_timer_event_timeout, time_till_next < 3 ? 3 : time_till_next);
                }
                else
                {
                    // 超时函数未跑起，修改超时时间
                    if (lvgl_timeout_id)
                    {
                        sys_timer_modify(lvgl_timeout_id, time_till_next < 3 ? 3 : time_till_next);
                    }
                }
            }
        }
    }

#ifdef WIN32
    hal_deinit();
#endif
    return 0;
}
