#ifndef __ALARM_H__
#define __ALARM_H__


#define RTC_ALM_EN  1
#include "typedef.h"
#include "system/includes.h"

#pragma pack(1)
typedef struct _RTC_TIME {
    u16 dYear;		///<年份
    u8 	bMonth;		///<月份
    u8 	bDay;		///<天数
    u8 	bHour;		///<时
    u8 	bMin;		///<分
    u8 	bSec;		///<秒
    //    u8 	bWeekday;	///<星期几
} RTC_TIME;
#pragma pack()

typedef struct __ALARM__ {
    u8 index;
    u8 sw;
    u8 mode;
    struct sys_time time;
    u8 name_len;
} T_ALARM, *PT_ALARM;

typedef struct __alarm_vm__ {
    u16 head;
    T_ALARM alarm;
} T_ALARM_VM, *PT_ALARM_VM;

enum {
    E_ALARM_WRITE_VM_ERR = 0x00,
    E_ALARM_WRITE_VM_SUCC,
};

enum {
    E_ALARM_MODE_ONCE            = 0x00,
    E_ALARM_MODE_EVERY_DAY       = 0x01,
    E_ALARM_MODE_EVERY_MONDAY    = 0x02,
    E_ALARM_MODE_EVERY_TUESDAY   = 0x04,
    E_ALARM_MODE_EVERY_WEDNESDAY = 0x08,
    E_ALARM_MODE_EVERY_THURSDAY  = 0x10,
    E_ALARM_MODE_EVERY_FRIDAY    = 0x20,
    E_ALARM_MODE_EVERY_SATURDAY  = 0x40,
    E_ALARM_MODE_EVERY_SUNDAY    = 0x80,
};

enum {

    E_WEEK_MONDAY = 0x01,
    E_WEEK_TUESDAY,
    E_WEEK_WEDNESDAY,
    E_WEEK_THURSDAY,
    E_WEEK_FRIDAY,
    E_WEEK_SATURDAY,
    E_WEEK_SUNDAY,
};


typedef enum {
    TIME_MEMBER_YEAR = 0x0,
    TIME_MEMBER_MONTH,
    TIME_MEMBER_DAY,
    TIME_MEMBER_HOUR,
    TIME_MEMBER_MIN,
    TIME_MEMBER_SEC,
    TIME_MEMBER_MAX,
} TIME_MEMBER_ENUM;


enum {
    E_SUCCESS = 0x00,
    E_FAILURE,
};

/* macro */
#define M_MAX_SNOOZE_ALARM_NUM    1//目前贪睡闹钟只支持一个，该值不能修改
#define M_MAX_ALARM_NUMS          5
#define M_MAX_ALARM_NAME_LEN      32

#define M_MAX_ALARM_INDEX        (M_MAX_ALARM_NUMS-1)
#define M_MAX_ALARM_MODE         (0xFE)


void alarm_init();
u8   alarm_get_info(PT_ALARM p, u8 index);
void rtc_update_time_api(struct sys_time *time);
void alarm_ring_start();
void alarm_active_flag_set(u8 flag);
u8   alarm_active_flag_get(void);
u8   rtc_calculate_week_val(struct sys_time *data_time);
void rtc_calculate_next_few_day(struct sys_time *data_time, u8 days); //未来几天的日期
u16  month_for_day(u8 month, u16 year);
void *is_sys_time_online();
void alarm_update_info_after_isr(void);
// void alarm_event_handler(struct sys_event *event, void *priv);
u8 alarm_add(PT_ALARM p, u8 index);
void alarm_stop(u8 reason);
void alarm_delete(u8 index);
void alarm_delete_all(void);
u8 alarm_get_active_index(void);
u8 alarm_get_total(void);
u8 get_alarm_number2table(u8 num, u8 *table);
void alarm_print_all_info(void);
//新增：alarm_name_set/get 实际在 alarm_api.c 实现，但原 alarm.h 未声明
//外部模块（voice_assistant.c / ui_alarm.c）调用会触发 implicit declaration 警告
//这里补声明，与 alarm_api.c 内部 forward decl 签名保持一致
void alarm_name_set(u8 *p, u8 index, u8 len);
u8   alarm_name_get(u8 *p, u8 index);
//新增：AI 下发闹钟带的日期，存独立 VM（T_ALARM 结构定长不能改）
//全 0 视为无日期限制（退化为原有 ONCE 行为：响一次就清掉）
struct alarm_date {
    u16 year;
    u8  month;
    u8  day;
};

//新增：写日期到 VM_ALARM_DATE_X。{0,0,0} 表示清除日期限制
void alarm_date_set(u8 index, const struct alarm_date *d);

//新增：读日期。返回 0 表示无日期，1 表示有效日期
u8 alarm_date_get(u8 index, struct alarm_date *d);

//新增：alarm_update_info_after_isr 检测到日期不匹配时置 1，
//alarm_ring_start 入口检查后清零，跳过本次响铃
extern volatile u8 g_alarm_skip_ring;

void alarm_snooze();
void alm_wakeup_isr(void);

#endif  //end of __ALARM_H__

