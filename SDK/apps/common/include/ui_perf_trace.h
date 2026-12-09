/**
 * @file ui_perf_trace.h
 * @brief 触摸/按键→UI全链路性能打点(临时调试设施,用于定位触摸响应卡顿)
 *
 * 打点输出: 统一前缀 "[TPP]t=<us> st=<站点> ...", t 为 get_system_us() 低32位
 * (u32回绕相减仍正确,约71分钟回绕一次)。配合串口日志自身毫秒时间戳交叉对齐。
 *
 * 两类打点,避免打印本身拖慢系统(2M波特率一行约0.3ms):
 *   1. 边沿打点: 触摸/按键按下抬起沿、消息投递/消费 —— 每次操作最多几条
 *   2. 阈值异常打点: 渲染/flush/主循环耗时超阈值才打印 —— 常态零输出
 *
 * 开关用法: 只改下方 UI_PERF_TRACE_SWITCH 一处(1=开, 0=关)。
 *   开: 仅实机(CONFIG_CPU_BR35且非WIN32)生效,PC模拟器仍关闭。
 *   关: 打印/时间戳全部消失,但所有打点代码仍可编译(提供零开销桩,见下)。
 *
 * 兼容性设计: 部分打点是"裸调用"(直接 uint32_t x = ui_perf_now_us(); 而非
 * 走宏),分布在 lcd_drive.c/main.c 等。因此关闭态也提供
 * 同签名的 ui_perf_now_us() 内联桩(返回0,常量折叠后零开销),两种模式都能编译,
 * 不需要在各调用点加 #if。
 *
 * 运行期开关(仅开启态): 全局变量 ui_perf_trace_en(默认1),调试器置0可静默边沿
 * 打点;阈值变量 ui_perf_th_*_ms 可运行期调整。
 *
 * 临时调试代码,定位完成后整体删除本文件及各文件中的 UI_PERF_XX 与 ui_perf_XX 调用即可。
 */
#ifndef UI_PERF_TRACE_H
#define UI_PERF_TRACE_H

/* 打点总开关: 改这一处即可全局开/关(仅对实机生效,PC模拟器恒关)
 * 移植适配(release): 允许lv_conf.h统一定义该开关(lv_conf.h用户区尾部UI_PERF_TRACE_SWITCH),
 * 未定义时保持本文件内默认值0=关闭。注意: 不包含lv_conf.h的编译单元(key_driver.c/lcd_drive.c)
 * 读到的是本文件默认值,开启打点调试时两处需同步置1 */
#ifndef UI_PERF_TRACE_SWITCH //移植自internal 9a25f333(增加#ifndef保护以兼容lv_conf.h统一定义)
#define UI_PERF_TRACE_SWITCH 0 /* 0=关闭(当前), 1=开启 */
#endif

#if defined(CONFIG_CPU_BR35) && !defined(WIN32) && UI_PERF_TRACE_SWITCH
#define UI_PERF_TRACE_ON 1
#else
#define UI_PERF_TRACE_ON 0
#endif

/* 两种模式都提供 uint32_t: 裸调用点(局部变量声明)直接用了该类型。
 * 注: 不能 include <stdio.h> —— 该SDK的 interface/utils/fs/fs.h 自定义了
 * FILE/fread 等,与工具链 stdio.h 冲突;需 printf 处用兼容声明。 */
#include <stdint.h>

#if UI_PERF_TRACE_ON

#include "perf_counter/perf_counter.h"
extern int printf(const char *fmt, ...);

/* ---------- 运行期开关与阈值(定义在 main/src/main.c) ---------- */
extern int ui_perf_trace_en;          /* 总开关,0=关边沿打点 */

extern unsigned int ui_perf_th_handler_ms; /* lv_timer_handler 单次耗时告警阈值 */
extern unsigned int ui_perf_th_flush_ms;   /* flush_cb 单次耗时告警阈值 */
extern unsigned int ui_perf_th_loop_ms;    /* ui任务主循环单圈间隔告警阈值 */

/* ---------- 触摸链路时间戳(跨任务传递,定义在 main/src/main.c) ----------
 * 写者: cst815c.c(ISR/touch_task); 读者: main.c/lv_port_indev.c(ui任务)
 * 单写单读 u32,无需加锁 */
extern volatile uint32_t ui_perf_t_irq;  /* T0: TP中断进入(ISR内只存不打印) */
extern volatile uint32_t ui_perf_t_wake; /* T1: touch_task 从信号量唤醒 */
extern volatile uint32_t ui_perf_t_i2c;  /* T2: I2C读点完成,g_touch_data已更新 */
extern volatile uint32_t ui_perf_t_post; /* T3: os_taskq_post_type(UI_MSG_TOUCH)调用前 */

/* ---------- 按键链路时间戳(跨任务传递,定义在 main/src/main.c) ----------
 * 定位"按键息屏/亮屏慢"。写者: key_driver.c(hi-timer ISR)、main.c(ui任务);
 * 读者: key.c/main.c/lcd_drive.c/cst815c.c。单写单读 u32,无需加锁。
 * 站点: K0_RAW(消抖前原始沿) K0_D(按下消抖完) K0_U(抬起消抖完)
 *       K0_N(NO_KEY=双击判定窗口结束,真实CLICK此刻才翻译出) K2(UI_MSG_KEY投递) */
extern volatile uint32_t ui_perf_t_key_raw;   /* K0_RAW: 扫描首次见到新键值(消抖前) */
extern volatile uint32_t ui_perf_t_key_down;  /* K0_D: 按下消抖完成,DOWN事件产生 */
extern volatile uint32_t ui_perf_t_key_up;    /* K0_U: 抬起消抖完成,UP事件产生 */
extern volatile uint32_t ui_perf_t_key_nokey; /* K0_N: NO_KEY事件(click窗口计时结束) */
extern volatile uint32_t ui_perf_t_key_post;  /* K2: UI_MSG_KEY投递到ui任务成功 */

/* 取当前微秒(u32截断,回绕相减仍正确) */
static inline uint32_t ui_perf_now_us(void)
{
    return (uint32_t)get_system_us();
}

/* 保存时间戳到打点变量: 关闭态展开为空,保证双平台(PC模拟器/实机)都能编译 */
#define UI_PERF_SAVE(var) ((var) = ui_perf_now_us())

/* 边沿打点: 低频路径(触摸/按键沿/消息投递消费),一行式打印 */
#define UI_PERF_TS(tag, fmt, ...) \
    do { \
        if (ui_perf_trace_en) { \
            printf("[TPP]t=%u st=%s " fmt "\n", ui_perf_now_us(), tag, ##__VA_ARGS__); \
        } \
    } while (0)

/* 阈值异常打点: 仅当耗时(微秒)超过阈值(毫秒)才打印,避免常态刷屏 */
#define UI_PERF_SLOW(tag, dur_us, th_ms, fmt, ...) \
    do { \
        if ((dur_us) >= (uint32_t)(th_ms) * 1000u) { \
            printf("[TPP]t=%u st=%s dur=%uus " fmt "\n", ui_perf_now_us(), tag, (unsigned)(dur_us), ##__VA_ARGS__); \
        } \
    } while (0)

#else /* !UI_PERF_TRACE_ON: 关闭态 —— 全部空实现 + 零开销桩 */

/* 与开启态同签名的桩: 裸调用点(uint32_t x = ui_perf_now_us();)无需修改即可编译,
 * 返回常量0,-Oz下相关计算全部折叠消失 */
static inline uint32_t ui_perf_now_us(void)
{
    return 0;
}

#define UI_PERF_TS(tag, fmt, ...)            do {} while (0)
#define UI_PERF_SLOW(tag, d, th, fmt, ...)   do {} while (0)
#define UI_PERF_SAVE(var)                    ((void)0)

#endif /* UI_PERF_TRACE_ON */
#endif /* UI_PERF_TRACE_H */
