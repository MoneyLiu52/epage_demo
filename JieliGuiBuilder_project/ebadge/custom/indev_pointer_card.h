// /**
//  * @file indev_pointer_card.h
//  * @brief 卡片页面切换功能 - 头文件
//  */

// #ifndef __INDEV_POINTER_CARD_H__
// #define __INDEV_POINTER_CARD_H__

// #ifdef __cplusplus
// extern "C" {
// #endif

// /*********************
//  *      INCLUDES
//  *********************/
// #include "lvgl.h"

// /*********************
//  *      DEFINES
//  *********************/

// /*********************
//  * GLOBAL PROTOTYPES
//  *********************/
// extern lv_dir_t gui_scr_switch_get_dir(lv_point_t *start_pos, lv_point_t *end_pos);
// /**
//  * @brief 初始化卡片输入设备
//  * @note 需要在custom_init()中调用
//  */
// void indev_pointer_card_init(void);

// /**
//  * @brief 设置卡片切换动画模式
//  * @param mode 动画模式
//  *             - MOVE_MODE_FLIP: 平移模式（默认）
//  *             - MOVE_MODE_EDGE: 边沿翻转模式
//  *             - MOVE_MODE_FLIP_ZOOM: 缩放平移模式
//  */
// void indev_pointer_card_set_mode(int32_t mode);

// int is_cardanim_end();

// /**
//  * @brief 设置当前激活的菜单界面ID
//  * @param menu_screen_id 菜单界面ID (GUI_SCREEN_ARC_MENU 或 GUI_SCREEN_STAR_MENU)
//  */
// void indev_pointer_card_set_active_menu(int32_t menu_screen_id);

// #ifdef __cplusplus
// }
// #endif

// #endif /* __INDEV_POINTER_CARD_H__ */
