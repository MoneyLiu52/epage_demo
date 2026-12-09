//新增：壁纸数据管理层 —— 链表、扫描、jl_wallpaper_* 增删、Q_CALLBACK 线程转发、显示感知删除
#include "wallpaper_manager.h"
#include "custom.h"

#if !LV_USE_GUIBUILDER_SIMULATOR
#include "app_config.h"
#include "system/os/os_api.h"      // os_current_task / os_taskq_post_type
#include "system/os/os_type.h"     // Q_CALLBACK
#include "ui/ui_api.h"
#include "jlui_app/res_config.h"   // VIE_RES_NAME_SMALL
//新增：文件系统扫描 + 删除接口(库封装，不编造实现)
extern void virfat_flash_get_dirinfo(void *file_buf, u32 *file_num);
extern int  fdelete_by_name(const char *fname);
#ifndef RES_PATH
#define RES_PATH "storage/virfat_flash/C/"
#endif
#ifndef UI_TASK_NAME
#define UI_TASK_NAME "ui"
#endif
#endif

#include <string.h>
#include <stdlib.h>

#ifndef WP_MAX_ITEMS
#define WP_MAX_ITEMS 10
#endif
//新增：壁纸文件名前缀(可配置)，扫描只收录此前缀开头的文件
#ifndef WP_FILE_PREFIX
#define WP_FILE_PREFIX     VIE_RES_NAME_SMALL
#endif
#define WP_FILE_PREFIX_LEN (sizeof(WP_FILE_PREFIX) - 1)

/* ========== 新增：manager 内部状态 ========== */
static struct {
    wallpaper_node_t *head;
    int   count;
    int   cur_index;               // -1 表示空表
    bool  ready;
    void (*on_hide_display)(void); // 依赖倒置：由 effect 层注册
    void (*on_load_current)(void);
} wallpaper_manager;

/* ========== 新增：链表基础操作 ========== */
static wallpaper_node_t *wallpaper_manager_node_at(int idx)
{
    if (idx < 0) return NULL;
    wallpaper_node_t *n = wallpaper_manager.head;
    while (n && idx > 0) { n = n->next; idx--; }
    return n;
}

//新增：路径是否为 AVI(兼容 ".avi" 与 FAT 8.3 无点 "xxxavi")
static bool path_is_avi(const char *path)
{
    if (!path) return false;
    int len = strlen(path);
    if (len < 3) return false;
    char a = path[len - 3], b = path[len - 2], c = path[len - 1];
    if (a >= 'A' && a <= 'Z') a += 32;
    if (b >= 'A' && b <= 'Z') b += 32;
    if (c >= 'A' && c <= 'Z') c += 32;
    return (a == 'a' && b == 'v' && c == 'i');
}

//新增：大小写不敏感前缀匹配(让 WP_FILE_PREFIX 宏可写任意大小写)
static bool wallpaper_prefix_match(const char *name, const char *prefix, int len)
{
    if (!name || !prefix || len <= 0) return false;
    for (int i = 0; i < len; i++) {
        char a = name[i], b = prefix[i];
        if (a >= 'A' && a <= 'Z') a += 32;
        if (b >= 'A' && b <= 'Z') b += 32;
        if (a != b) return false;
        if (a == '\0') return false;
    }
    return true;
}

/* ========== 新增：链表突变实现(均运行于 UI 线程) ========== */
static int wallpaper_manager_add_impl(const char *path, uint8_t flags)
{
    if (!path || !path[0]) return -1;
    if (wallpaper_manager.count >= WP_MAX_ITEMS) return -1;
    wallpaper_node_t *node = lv_mem_alloc(sizeof(wallpaper_node_t));
    if (!node) return -1;
    node->path = lv_mem_alloc(strlen(path) + 1);
    if (!node->path) { lv_mem_free(node); return -1; }
    strcpy(node->path, path);
    node->flags = flags;
    node->next = NULL;
    if (!wallpaper_manager.head) wallpaper_manager.head = node;
    else {
        wallpaper_node_t *t = wallpaper_manager.head;
        while (t->next) t = t->next;
        t->next = node;
    }
    wallpaper_manager.count++;
    if (wallpaper_manager.cur_index < 0) wallpaper_manager.cur_index = 0;
    return 0;
}

static void wallpaper_manager_clear_impl(void)
{
    wallpaper_node_t *n = wallpaper_manager.head;
    while (n) {
        wallpaper_node_t *nx = n->next;
        if (n->path) lv_mem_free(n->path);
        lv_mem_free(n);
        n = nx;
    }
    wallpaper_manager.head = NULL;
    wallpaper_manager.count = 0;
    wallpaper_manager.cur_index = -1;
}

//新增：显示感知删除(见 spec §6)
static int wallpaper_manager_remove_impl(int idx)
{
    if (idx < 0 || idx >= wallpaper_manager.count) return -1;
    bool was_current = (idx == wallpaper_manager.cur_index);

    // 1) 正在被显示：先隐藏控件，防删文件瞬间 GPU/解码器仍读
    if (was_current && wallpaper_manager.on_hide_display)
        wallpaper_manager.on_hide_display();

    // 2) 摘除节点
    wallpaper_node_t *prev = NULL, *cur = wallpaper_manager.head;
    for (int i = 0; i < idx && cur; i++) { prev = cur; cur = cur->next; }
    if (!cur) return -1;
    if (prev) prev->next = cur->next; else wallpaper_manager.head = cur->next;

    // 3) 删除实际文件
#if !LV_USE_GUIBUILDER_SIMULATOR
    if (cur->path) {
        int err = fdelete_by_name(cur->path);
        printf("[WPMGR] fdelete_by_name '%s' err=%d", cur->path, err);
    }
#endif
    if (cur->path) lv_mem_free(cur->path);
    lv_mem_free(cur);
    wallpaper_manager.count--;

    // 4) 调整 cur_index
    if (wallpaper_manager.count == 0) {
        wallpaper_manager.cur_index = -1;
    } else if (was_current) {
        if (wallpaper_manager.cur_index >= wallpaper_manager.count)
            wallpaper_manager.cur_index = wallpaper_manager.count - 1;
    } else if (idx < wallpaper_manager.cur_index) {
        wallpaper_manager.cur_index--;
    }

    // 5) 正在被显示：set src 恢复显示
    if (was_current && wallpaper_manager.on_load_current)
        wallpaper_manager.on_load_current();

    return 0;
}

static int wallpaper_manager_find_index_by_path(const char *path)
{
    if (!path) return -1;
    int i = 0;
    for (wallpaper_node_t *n = wallpaper_manager.head; n; n = n->next, i++)
        if (n->path && strcmp(n->path, path) == 0) return i;
    return -1;
}

/* ========== 新增：开机扫描(PSRAM 关时过滤 AVI) ========== */
#if !LV_USE_GUIBUILDER_SIMULATOR
static void wallpaper_manager_scan(void)
{
    wallpaper_manager_clear_impl();

    u32 file_num = 0;
    virfat_flash_get_dirinfo(NULL, &file_num);
    printf("[WPMGR] scan total=%d", file_num);
    if (file_num == 0) return;

    char *fname_buf = lv_mem_alloc(file_num * 12);
    if (!fname_buf) return;
    memset(fname_buf, 0, file_num * 12);
    virfat_flash_get_dirinfo(fname_buf, &file_num);

    const char *root = RES_PATH;
    int rlen = strlen(root);

    for (u32 i = 0; i < file_num && wallpaper_manager.count < WP_MAX_ITEMS; i++) {
        char *raw = &fname_buf[i * 12];
        char full_name[13] = {0};
        int ni = 0;
        for (int j = 0; j < 8; j++) {
            if (raw[j] == '\0' || raw[j] == ' ') break;
            full_name[ni++] = raw[j];
        }
        if (raw[8] != ' ' && raw[8] != '\0') {
            full_name[ni++] = '.';
            for (int j = 8; j < 11; j++) {
                if (raw[j] == ' ' || raw[j] == '\0') break;
                full_name[ni++] = raw[j];
            }
        }
        full_name[ni] = '\0';
        if (ni == 0) continue;
        for (int j = 0; full_name[j]; j++)
            if (full_name[j] >= 'A' && full_name[j] <= 'Z') full_name[j] += 32;

        if (!wallpaper_prefix_match(full_name, WP_FILE_PREFIX, WP_FILE_PREFIX_LEN)) continue;

        //新增：AVI 播放(lv_jlani)本身不依赖 PSRAM，仅"拖动滑动特效"需要 PSRAM，
        //故此处不再按 PSRAM 过滤 AVI；无论 PSRAM 是否使能都收录 AVI 与静态图。
        int flen = strlen(full_name);
        if (flen == 0) continue;
        char pathbuf[64];
        if (rlen + flen + 1 <= (int)sizeof(pathbuf)) {
            strcpy(pathbuf, root);
            strcat(pathbuf, full_name);
            //扫描到的文件视为可删除
            wallpaper_manager_add_impl(pathbuf, WALLPAPER_FLAG_DELETABLE);
        }
    }
    lv_mem_free(fname_buf);
    printf("[WPMGR] scan matched=%d", wallpaper_manager.count);
}
#endif

/* ========== 新增：Q_CALLBACK 跨线程转发 ========== */
typedef enum {
    WALLPAPER_OP_ADD,
    WALLPAPER_OP_REMOVE_IDX,
    WALLPAPER_OP_REMOVE_PATH,
    WALLPAPER_OP_CLEAR,
} wallpaper_op_kind_t;

//新增：跨线程操作包(用 malloc/free，RTOS 堆跨线程安全)
typedef struct {
    wallpaper_op_kind_t op;
    char *path;          // malloc 副本(调用方原 path 可能随即释放)
    uint8_t flags;
    int idx;
} wallpaper_op_t;

//新增：UI 线程内统一执行入口
static void wallpaper_manager_dispatch_in_ui_task(int op_ptr)
{
    wallpaper_op_t *w = (wallpaper_op_t *)op_ptr;
    if (!w) return;
    switch (w->op) {
    case WALLPAPER_OP_ADD:
        wallpaper_manager_add_impl(w->path, w->flags);
        break;
    case WALLPAPER_OP_REMOVE_IDX:
        wallpaper_manager_remove_impl(w->idx);
        break;
    case WALLPAPER_OP_REMOVE_PATH: {
        int idx = wallpaper_manager_find_index_by_path(w->path);
        if (idx >= 0) wallpaper_manager_remove_impl(idx);
        break;
    }
    case WALLPAPER_OP_CLEAR:
        wallpaper_manager_clear_impl();
        break;
    }
    if (w->path) free(w->path);
    free(w);
}

//新增：已在 UI 线程则直执，否则打包转发
static int wallpaper_manager_run_in_ui_task(wallpaper_op_t *w)
{
#if !LV_USE_GUIBUILDER_SIMULATOR
    if (strcmp(os_current_task(), UI_TASK_NAME) != 0) {
        int argv[3] = { (int)wallpaper_manager_dispatch_in_ui_task, 1, (int)w };
        if (os_taskq_post_type(UI_TASK_NAME, Q_CALLBACK, 3, argv)) {
            if (w->path) free(w->path);
            free(w);
            return -1;
        }
        return 0;
    }
#endif
    wallpaper_manager_dispatch_in_ui_task((int)w);
    return 0;
}

/* ========== 新增：jl_wallpaper_* 公开增删接口 ========== */
int jl_wallpaper_add(const char *path, uint8_t flags)
{
    if (!path) return -1;
    wallpaper_op_t *w = (wallpaper_op_t *)malloc(sizeof(wallpaper_op_t));
    if (!w) return -1;
    w->op = WALLPAPER_OP_ADD; w->flags = flags; w->idx = 0; w->path = NULL;
    w->path = (char *)malloc(strlen(path) + 1);
    if (!w->path) { free(w); return -1; }
    strcpy(w->path, path);
    return wallpaper_manager_run_in_ui_task(w);
}

int jl_wallpaper_remove_by_index(int idx)
{
    wallpaper_op_t *w = (wallpaper_op_t *)malloc(sizeof(wallpaper_op_t));
    if (!w) return -1;
    w->op = WALLPAPER_OP_REMOVE_IDX; w->idx = idx; w->flags = 0; w->path = NULL;
    return wallpaper_manager_run_in_ui_task(w);
}

int jl_wallpaper_remove_by_path(const char *path)
{
    if (!path) return -1;
    wallpaper_op_t *w = (wallpaper_op_t *)malloc(sizeof(wallpaper_op_t));
    if (!w) return -1;
    w->op = WALLPAPER_OP_REMOVE_PATH; w->idx = -1; w->flags = 0; w->path = NULL;
    w->path = (char *)malloc(strlen(path) + 1);
    if (!w->path) { free(w); return -1; }
    strcpy(w->path, path);
    return wallpaper_manager_run_in_ui_task(w);
}

void jl_wallpaper_clear(void)
{
    wallpaper_op_t *w = (wallpaper_op_t *)malloc(sizeof(wallpaper_op_t));
    if (!w) return;
    w->op = WALLPAPER_OP_CLEAR; w->idx = -1; w->flags = 0; w->path = NULL;
    wallpaper_manager_run_in_ui_task(w);
}

/* ========== 新增：内部查询/切换/生命周期 ========== */
void wallpaper_manager_init(void)
{
    if (wallpaper_manager.ready) return;
    wallpaper_manager.ready = true;
    wallpaper_manager.cur_index = -1;
#if !LV_USE_GUIBUILDER_SIMULATOR
    wallpaper_manager_scan();
#endif
    wallpaper_manager_debug_dump();
}

int  wallpaper_manager_get_count(void) { return wallpaper_manager.count; }

int  wallpaper_manager_get_current_index(void) { return wallpaper_manager.cur_index; }

void wallpaper_manager_set_current_index(int idx)
{
    if (wallpaper_manager.count <= 0) { wallpaper_manager.cur_index = -1; return; }
    if (idx < 0) idx = 0;
    if (idx >= wallpaper_manager.count) idx = wallpaper_manager.count - 1;
    wallpaper_manager.cur_index = idx;
}

const char *wallpaper_manager_get_path_by_index(int idx)
{
    wallpaper_node_t *n = wallpaper_manager_node_at(idx);
    return n ? n->path : NULL;
}

bool wallpaper_manager_is_deletable(int idx)
{
    wallpaper_node_t *n = wallpaper_manager_node_at(idx);
    return n ? (n->flags & WALLPAPER_FLAG_DELETABLE) : false;
}

bool wallpaper_manager_is_avi(int idx)
{
    return path_is_avi(wallpaper_manager_get_path_by_index(idx));
}

int wallpaper_manager_get_next_index(int dir)
{
    if (wallpaper_manager.count <= 0) return -1;
    int t = wallpaper_manager.cur_index + (dir > 0 ? 1 : -1);
    if (t < 0) t = wallpaper_manager.count - 1;
    if (t >= wallpaper_manager.count) t = 0;
    return t;
}

void wallpaper_manager_bind_display_ops(void (*hide)(void), void (*load_current)(void))
{
    wallpaper_manager.on_hide_display = hide;
    wallpaper_manager.on_load_current = load_current;
}

void wallpaper_manager_debug_dump(void)
{
    printf("====== WPMGR DUMP count=%d cur=%d ======",
           wallpaper_manager.count, wallpaper_manager.cur_index);
    int i = 0;
    for (wallpaper_node_t *n = wallpaper_manager.head; n; n = n->next, i++)
        printf("WPMGR [%d] %s flags=%d", i, n->path ? n->path : "(null)", n->flags);
}
