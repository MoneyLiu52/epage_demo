#include "app_config.h"
#include "cpu/includes.h"
#include "asm/charge.h"
#include "system/init.h"
#include "asm/power_interface.h"
#include "gpio.h"

//新增：以下 wakeup 配置从 #if TCFG_CHARGE_ENABLE 块内挪出
//原因：!CHGBOX && !CHARGE 场景下也需要 LDOIN 唤醒中断来触发 ldoin_wakeup_isr 重启 ldo5v_detect 定时器
//否则 boot 时未在位 → 定时器不启动 → 后续插入检测不到
static void vpwr_wakeup_callback(P33_IO_WKUP_EDGE edge)
{
    // ldoin_wakeup_isr();
}

static const struct _p33_io_wakeup_config vbat_port = {
    .edge               = BOTH_EDGE,        //唤醒方式选择,可选：上升沿\下降沿\双边沿
    .filter      		= PORT_FLT_16ms,
    .gpio               = IO_VBTCH_DET,     //唤醒口选择
    .callback			= vpwr_wakeup_callback,
};

static const struct _p33_io_wakeup_config ldoin_port = {
    .edge               = BOTH_EDGE,        //唤醒方式选择,可选：上升沿\下降沿\双边沿
    .filter      		= PORT_FLT_16ms,
    .gpio               = IO_LDOIN_DET,     //唤醒口选择
    .callback			= vpwr_wakeup_callback,
};

void charge_wakeup_init()
{
    p33_io_wakeup_port_init(&vbat_port);
    p33_io_wakeup_enable(IO_VBTCH_DET, 1);

    p33_io_wakeup_port_init(&ldoin_port);
    p33_io_wakeup_enable(IO_LDOIN_DET, 1);
}

#if TCFG_CHARGE_ENABLE

static const struct charge_platform_data charge_data  = {
    .charge_en              = TCFG_CHARGE_ENABLE,         //内置充电使能
    .charge_poweron_en      = TCFG_CHARGE_POWERON_ENABLE, //是否支持充电开机
    .charge_full_V          = TCFG_CHARGE_FULL_V,         //充电截止电压
    .charge_full_mA			= TCFG_CHARGE_FULL_MA,        //充电截止电流
    .charge_mA				= TCFG_CHARGE_MA,             //充电电流
    .charge_trickle_mA		= TCFG_CHARGE_TRICKLE_MA,     //涓流电流

    /* ldo5v拔出过滤值，过滤时间 = (filter*2 + 20)ms,
     * ldoin < 0.6V且时间大于过滤时间才认为拔出
     * 对于充满直接从5V掉到0V的充电仓，该值必须设置成0
     * 对于充满由5V先掉到0V之后再升压到xV的 充电仓，需要根据实际情况设置该值大小
     * */
    .ldo5v_off_filter		= TCFG_LDOIN_OFF_FILTER_TIME / 2,
    .ldo5v_on_filter        = TCFG_LDOIN_ON_FILTER_TIME / 2,
    .ldo5v_keep_filter      = TCFG_LDOIN_KEEP_FILTER_TIME / 2,
    .ldo5v_pulldown_lvl     = TCFG_LDOIN_PULLDOWN_LEV,
    .ldo5v_pulldown_keep    = TCFG_LDOIN_PULLDOWN_KEEP,

    /*
     * 1. 对于自动升压充电舱,若充电舱需要更大的负载才能检测到插入时，请将该变量置1
          并且根据需求配置下拉电阻档位
     * 2. 对于按键升压,并且是通过上拉电阻去提供维持电压的舱,请将该变量设置1,
          并且根据舱的上拉配置下拉需要的电阻挡位
     * 3. 对于常5V的舱,可将改变量设为0,省功耗
     */
    .ldo5v_pulldown_en		= TCFG_LDOIN_PULLDOWN_EN,
};

int board_charge_init()
{
    charge_wakeup_init();

    charge_init(&charge_data);

    if (get_charge_online_flag()) {
        power_set_mode(PWR_LDO15);
    } else {
        power_set_mode(TCFG_LOWPOWER_POWER_SEL);
    }
    return 0;
}

platform_initcall(board_charge_init);

#else

//新增：仅 LDO5V 检测场景（不开内部充电，不开充电舱）所需的最小 charge_platform_data
//charge_en=0 保证内部充电硬件不激活，仅用于启动 ldo5v_detect 定时器和 set_charge_online_flag
//不依赖 TCFG_LDOIN_* 宏（这些宏在 sdk_config.h 中被 #if TCFG_CHARGE_ENABLE 包裹，本场景未定义）
//filter 数值与 sdk_config.h 默认值一致：OFF=200ms / 2, ON=100ms / 2, KEEP=440ms / 2
#if !(defined(TCFG_CHARGE_BOX_ENABLE) && TCFG_CHARGE_BOX_ENABLE)
static const struct charge_platform_data charge_detect_data = {
    .charge_en              = 0,
    .charge_poweron_en      = 0,
    .charge_full_V          = CHARGE_FULL_V_4200_4P2V,
    .charge_full_mA         = 20,
    .charge_mA              = CHARGE_mA_200,
    .charge_trickle_mA      = CHARGE_mA_20,
    .ldo5v_off_filter       = 200 / 2,        //对应 TCFG_LDOIN_OFF_FILTER_TIME=200
    .ldo5v_on_filter        = 100 / 2,        //对应 TCFG_LDOIN_ON_FILTER_TIME=100
    .ldo5v_keep_filter      = 440 / 2,        //对应 TCFG_LDOIN_KEEP_FILTER_TIME=440
    .ldo5v_pulldown_lvl     = CHARGE_PULLDOWN_200K,
    .ldo5v_pulldown_keep    = 0,
    .ldo5v_pulldown_en      = 1,
};
#endif

//没开启充电时,关闭漏电寄存器(约2uA)
int board_charge_init()
{
    CHG_VILOOP_EN(0);
    CHG_VILOOP2_EN(0);

    //新增：仅 LDO5V 检测场景下（!CHGBOX && !CHARGE），启动 LDO5V 检测
    //1) charge_wakeup_init() 启用 P33 LDOIN 唤醒中断 → 插拔触发 ldoin_wakeup_isr 重启 ldo5v_detect 定时器
    //2) charge_init() 用 charge_en=0 的极简配置：CHARGE_EN(0)+CHGGO_EN(0) 内部充电硬件保持关闭
    //   只激活 LDOIN 下拉、ldo5v_detect 定时器、set_charge_online_flag
#if !(defined(TCFG_CHARGE_BOX_ENABLE) && TCFG_CHARGE_BOX_ENABLE)
    charge_wakeup_init();
    charge_init(&charge_detect_data);
#endif
    return 0;
}
platform_initcall(board_charge_init);

#endif
