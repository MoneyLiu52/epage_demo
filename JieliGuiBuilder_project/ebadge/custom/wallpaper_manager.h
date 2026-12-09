//新增：壁纸数据管理层头文件 —— 链表节点 + jl_wallpaper_* 增删接口 + manager 内部接口
#ifndef __WALLPAPER_MANAGER_H_
#define __WALLPAPER_MANAGER_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/* ========== 新增：PSRAM 特效总开关 ==========
 * 默认 = PSRAM 使能 && JL 动画库 && 真机。改 0 即关闭全部特效(立即切换)。
 * 定义在 manager.h 以便 effect 层(manager 的上层)与 manager 扫描过滤共用。
 * TCFG_PSRAM_DEV_ENABLE 由 sdk_config.h(经 app_config.h) 提供；此处不预定义，
 * 仅在 #if 中消费，未定义时按 0 处理，避免与 sdk_config.h 的无条件定义冲突。
 */
/* LV_USE_JLANI / LV_USE_GUIBUILDER_SIMULATOR 由 custom.h(lv_conf) 提供；
 * 未定义时在 #if 中按 0 处理，不影响宏展开。 */
#define WALLPAPER_USE_PSRAM_EFFECT  (TCFG_PSRAM_DEV_ENABLE && LV_USE_JLANI && (!LV_USE_GUIBUILDER_SIMULATOR))

/* ========== 新增：链表节点 ========== */
#define WALLPAPER_FLAG_DELETABLE  0x01   // bit0：可删除；bit1~7 预留

typedef struct wallpaper_node {
    char *path;                     // 完整路径，如 "storage/virfat_flash/C/bgp001.avi"
    uint8_t flags;                  // bit0=deletable，bit1~7=reserved
    struct wallpaper_node *next;
} wallpaper_node_t;

/* ========== 新增：公开增删接口(其他模块调用，跨线程安全) ========== */
int  jl_wallpaper_add(const char *path, uint8_t flags);          // 追加；flags 见 WALLPAPER_FLAG_*
int  jl_wallpaper_remove_by_index(int idx);                      // 删链表节点 + 实际文件
int  jl_wallpaper_remove_by_path(const char *path);              // 按路径删(内部找索引)
void jl_wallpaper_clear(void);                                   // 仅清链表，不删实际文件

/* ========== 新增：内部接口(入口/特效层调用，仅 UI 线程) ========== */
void        wallpaper_manager_init(void);                        // 开机扫描建表(幂等)
int         wallpaper_manager_get_count(void);
int         wallpaper_manager_get_current_index(void);
const char *wallpaper_manager_get_path_by_index(int idx);
bool        wallpaper_manager_is_deletable(int idx);
bool        wallpaper_manager_is_avi(int idx);
int         wallpaper_manager_get_next_index(int dir);           // dir=+1/-1，带环绕
void        wallpaper_manager_set_current_index(int idx);
void        wallpaper_manager_debug_dump(void);
void        wallpaper_manager_bind_display_ops(void (*hide)(void), void (*load_current)(void));

#ifdef __cplusplus
}
#endif
#endif /* __WALLPAPER_MANAGER_H_ */
