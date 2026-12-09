// /**
//  * @file indev_pointer_card.c
//  * @brief 卡片页面切换功能 - 简化版
//  *
//  * 功能说明：
//  * 1. 实现水平方向的触摸跟手左右滑动切换页面
//  * 2. 支持循环切换（最后一个页面左滑回到第一个，第一个页面右滑到最后一个）
//  * 3. 检测子控件滚动，避免冲突
//  * 4. 支持多种切换动画模式（平移/边沿翻转/缩放）
//  * 5. 支持普通界面右滑返回上一级（带跟手效果）
//  */
// #include "src/hal/lv_hal_tick.h"
// #if 1
// /*********************
//  *      INCLUDES
//  *********************/
// #include "indev_pointer_card.h"
// #include "custom.h"
// #include "../generated/gui_scr/ui_scr_manager.h"  // 获取card_page_list声明
// #if LV_USE_GUIBUILDER_SIMULATOR
//     #include "lv_drivers/sdl/sdl.h"
// #endif
// //#include "gui_guider.h"

// /*********************
//  *      DEFINES
//  *********************/
// // /* 切换阈值：滑动超过屏幕的百分比后触发切换 */
// #define CARD_SWITCH_THRESHOLD 2  // 30%

// /**********************
//  *      TYPEDEFS
//  **********************/

// /**********************
//  *  STATIC PROTOTYPES
//  **********************/
// static void card_switch_init(void);
// static void indev_read_timer_cb(lv_timer_t * timer);
// static void indev_proc(lv_indev_t * indev, lv_indev_data_t * data);
// static void indev_proc_press(_lv_indev_proc_t * proc);
// static void indev_proc_release(_lv_indev_proc_t * proc);
// static void indev_proc_reset_query_handler(lv_indev_t * indev);

// static void anim_start_cb(int32_t src_id);
// static void anim_end_cb(int32_t src_id);
// static void load_scr_cb(int32_t src_id);
// static void release_scr_cb(int32_t scr_id);
// static gui_scr_t * get_setuped_scr(int32_t scr_id);
// /* 新增：普通界面返回的回调函数 */
// static gui_scr_t * normal_back_get_scr(int32_t scr_id);

// /**********************
//  *  STATIC VARIABLES
//  **********************/
// /* 输入设备和驱动 */
// static lv_indev_drv_t indev_pointer_drv;
// static lv_indev_t * indev;

// /* 页面切换状态 */
// static gui_scr_switch_t card_switch;
// static gui_scr_switch_anim_t card_switch_anim;

// /* 状态标志 */
// static bool is_switch_enable = true;  /* 标记是否启用页面切换 */
// static bool is_first_press = false;  /* 标记是否为初次按下状态 */
// static bool is_moving = false;       /* 标记是否为移动状态（正在跟手滑动） */
// static bool is_scroll_obj = false;   /* 标记当前是否有正在滑动的控件 */
// /* 新增：动画运行标志，动画播放期间禁止响应触摸 */
// // 同时用于smartbox
// static bool is_card_anim_running = false;
// /* 新增：普通界面返回操作标志 */
// static bool is_normal_back = false;  /* 标记是否为普通界面的返回操作 */
// /* 新增：普通界面返回的临时管理器 */
// static gui_scr_manager_t normal_back_manager;
// static int32_t normal_back_prev_screen_id = -1;   // 保存上一级页面的ID，而不是指针
// static bool using_normal_back_manager = false;  /* 标记是否正在使用普通界面返回管理器 */

// /* 新增：菜单界面相关变量 */
// static int32_t active_menu_screen_id = GUI_SCREEN_ARC_MENU;  /* 当前激活的菜单界面ID，可运行时配置 */
// static bool is_menu_operation = false;  /* 标记是否为菜单操作 */
// static bool is_entering_menu = false;  /* 标记是否正在进入菜单 */
// static bool is_returning_from_menu = false;  /* 标记是否从菜单返回 */
// static gui_scr_manager_t menu_manager;  /* 菜单操作的临时管理器 */
// static gui_scr_t * menu_prev_screen = NULL;  /* 菜单的上一级页面（WALLPAPER） */
// /**********************
//  * GLOBAL PROTOTYPES
//  **********************/

// /**********************
//  *      FUNCTIONS
//  **********************/

// /**
//  * @brief 初始化卡片输入设备
//  */
// void indev_pointer_card_init(void)
// {
//     /* 初始化输入设备驱动 */
//     lv_indev_drv_init(&indev_pointer_drv);
//     indev_pointer_drv.type = LV_INDEV_TYPE_POINTER;

// #if LV_USE_GUIBUILDER_SIMULATOR
//     /* 仿真环境使用SDL鼠标 */
//     indev_pointer_drv.read_cb = sdl_mouse_read;
// #else
//     /* 实际设备需要实现触摸读取函数 */
//     void touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data);
//     //extern void my_mouse_read(lv_indev_t * indev, lv_indev_data_t * data);
//     indev_pointer_drv.read_cb = touchpad_read;  // TODO: 需要修改为设备自定义的触摸读取函数
// #endif

//     /* 注册输入设备 */
//     indev = lv_indev_drv_register(&indev_pointer_drv);

//     /* 替换默认的读取定时器，使用我们自定义的处理函数 */
//     if(indev->driver->read_timer) {
//         lv_timer_del(indev->driver->read_timer);
//     }
//     indev->driver->read_timer = lv_timer_create(indev_read_timer_cb, LV_INDEV_DEF_READ_PERIOD, indev);

//     /* 初始化页面切换功能 */
//     card_switch_init();
// }

// /**
//  * @brief 设置卡片切换动画模式
//  * @param mode 动画模式 (GUI_SCR_MOVE_MODE_SLIDE/GUI_SCR_MOVE_MODE_EDGE_ROTATE/GUI_SCR_MOVE_MODE_SLIDE_SCALE)
//  */
// void indev_pointer_card_set_mode(int32_t mode)
// {
//     card_switch_anim.mode = mode;
// }

// /**
//  * @brief 设置当前激活的菜单界面ID
//  * @param menu_screen_id 菜单界面ID (GUI_SCREEN_ARC_MENU 或 GUI_SCREEN_STAR_MENU)
//  */
// void indev_pointer_card_set_active_menu(int32_t menu_screen_id)
// {
//     active_menu_screen_id = menu_screen_id;
//     printf("[Card Switch] Active menu screen ID set to: %d\n", menu_screen_id);
// }

// static void card_switch_timer_cb(lv_timer_t * timer) {
//     int len = gui_scr_stack_get_len();
//     printf("[Card Switch] Timer callback, stack length: %d------------------\n", len);
// }

// /**
//  * @brief 初始化卡片页面切换功能
//  */
// static void card_switch_init(void)
// {
//     /* 配置切换参数 */
//     card_switch.move_en = true;       /* 启用移动切换 */
//     card_switch.slide_en = true;      /* 启用滑动切换 */
//     card_switch.loop_head = true;     /* 允许在第一页继续向前切换到最后一页（循环） */
//     card_switch.loop_tail = true;     /* 允许在最后一页继续向后切换到第一页（循环） */

//     /* 设置默认切换动画模式为平移 */
//     card_switch_anim.mode = GUI_SCR_MOVE_MODE_SLIDE_SCALE;

//     /* 设置获取页面的回调函数 */
//     gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//     /*增加滚动过程中多余页面释放回调*/
//     gui_scr_switch_set_release_scr_cb(release_scr_cb);
//     /* 设置页面管理器 - 使用生成的card_page_list */
//     /* card_page_list已在ui_scr_manager.c中定义，在ui_scr_manager_init()中初始化 */
//     gui_scr_switch_set_manager(&card_manage);
//     lv_timer_create(card_switch_timer_cb, 1000, NULL);
// }

// /**
//  * @brief 输入设备读取定时器回调
//  * @param timer 定时器对象
//  */
// static void indev_read_timer_cb(lv_timer_t * timer)
// {
//     lv_indev_data_t data;

//     /* 获取输入设备 */
//     lv_indev_t * indev_timer = (lv_indev_t *)timer->user_data;

//     if(indev_timer->driver->disp == NULL) return;

//     /* 处理重置查询 */
//     indev_proc_reset_query_handler(indev_timer);

//     /* 如果输入设备被禁用，直接返回 */
//     if(indev_timer->proc.disabled) return;

//     /* 读取输入数据 */
//     _lv_indev_read(indev_timer, &data);

//     /* 处理重置查询（可能在读取过程中被设置） */
//     indev_proc_reset_query_handler(indev_timer);

//     /* 更新输入状态 */
//     indev_timer->proc.state = data.state;

//     /* 保存最后活动时间 */
//     if(indev_timer->proc.state == LV_INDEV_STATE_PRESSED) {
//         indev_timer->driver->disp->last_activity_time = lv_tick_get();
//     }

//     /* 处理输入数据 */
//     indev_proc(indev_timer, &data);
// }

// /**
//  * @brief 处理输入数据
//  * @param indev 输入设备
//  * @param data 输入数据
//  */
// static void indev_proc(lv_indev_t * indev, lv_indev_data_t * data)
// {
//     lv_disp_t * disp = indev->driver->disp;

//     /* 保存原始坐标点 */
//     indev->proc.types.pointer.last_raw_point.x = data->point.x;
//     indev->proc.types.pointer.last_raw_point.y = data->point.y;

//     /* 处理屏幕旋转 */
//     if(disp->driver->rotated == LV_DISP_ROT_180 || disp->driver->rotated == LV_DISP_ROT_270) {
//         data->point.x = disp->driver->hor_res - data->point.x - 1;
//         data->point.y = disp->driver->ver_res - data->point.y - 1;
//     }
//     if(disp->driver->rotated == LV_DISP_ROT_90 || disp->driver->rotated == LV_DISP_ROT_270) {
//         lv_coord_t tmp = data->point.y;
//         data->point.y = data->point.x;
//         data->point.x = disp->driver->ver_res - tmp - 1;
//     }

//     /* 更新活动坐标点 */
//     indev->proc.types.pointer.act_point.x = data->point.x;
//     indev->proc.types.pointer.act_point.y = data->point.y;

//     /* 根据输入状态进行处理 */
//     if(data->state == LV_INDEV_STATE_PRESSED) {
//         indev_proc_press(&indev->proc);
//     }
//     else if(data->state == LV_INDEV_STATE_RELEASED) {
//         indev_proc_release(&indev->proc);
//     }

//     /* 保存当前坐标点作为上一次坐标点 */
//     indev->proc.types.pointer.last_point.x = indev->proc.types.pointer.act_point.x;
//     indev->proc.types.pointer.last_point.y = indev->proc.types.pointer.act_point.y;
// }

// /**
//  * @brief 处理触摸按下事件
//  * @param proc 输入处理对象
//  */
// static void indev_proc_press(_lv_indev_proc_t * proc)
// {
//     /* ========== 新增：动画运行期间不响应触摸 ========== */
//     if(is_card_anim_running) {
//         // 动画正在播放，直接返回，不处理触摸
//         return;
//     }
//     /* ========== 新增结束 ========== */
//     /* 如果是初次按下 */
//     if(!is_first_press) {
//         is_first_press = true;

//         /* ========== 新增：检测当前页面类型 ========== */
//         gui_scr_t * act_scr = gui_scr_get_act();
//         if(act_scr != NULL) {
//             int32_t act_scr_id = gui_scr_get_id(act_scr);
//             int32_t idx = gui_scr_manager_get_idx(&card_manage, act_scr_id);

//             /* 检查是否是WALLPAPER界面，需要特殊处理 */
//             if(act_scr_id == GUI_SCREEN_WALLPAPER) {
//                 /* WALLPAPER在卡片管理器中，但是有特殊的菜单处理逻辑 */
//                 /* 右滑进入菜单，左划进行正常的卡片切换 */
//                 printf("[Menu] On WALLPAPER screen (in card manager), right swipe for menu, left swipe for card switch\n");
//                 is_entering_menu = true;  /* 标记可能进入菜单 */
//                 is_normal_back = false;
//                 is_menu_operation = false;

//             /* 注意：不在这里初始化菜单管理器，等待检测到右滑时才切换 */
//             }
//             /* 检查是否是菜单界面 */
//             else if(act_scr_id == GUI_SCREEN_ARC_MENU || act_scr_id == GUI_SCREEN_STAR_MENU) {
//                 /* 在菜单界面，左右划都返回到WALLPAPER */
//                 printf("[Menu] On menu screen (%d), will return to WALLPAPER on swipe\n", act_scr_id);
//                 is_menu_operation = true;
//                 is_entering_menu = false;
//                 is_normal_back = false;

//                 /* 初始化临时管理器：WALLPAPER <-> MENU */
//                 gui_scr_manager_init(&menu_manager);
//                 gui_scr_manager_add(&menu_manager, GUI_SCREEN_WALLPAPER);
//                 gui_scr_manager_add(&menu_manager, act_scr_id);

//                 /* 临时切换到菜单管理器 */
//                 gui_scr_switch_set_manager(&menu_manager);
//                 gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//                 is_returning_from_menu = true;
//             }
//             /* 检查是否是普通界面，且需要右滑返回 */
//             /* 在 indev_proc_press 中，找到普通界面检测部分 */
//             else if(idx == -1 && !gui_scr_stack_is_empty()) {
//                 uint32_t stack_len = gui_scr_stack_get_len();
//                 printf("[Normal Back] Normal screen detected - Page ID: %d, Stack length: %u\n", act_scr_id, stack_len);

//                 // 从栈顶获取上一级页面ID（不保存指针，只保存ID）
//                 gui_scr_t * prev = gui_scr_stack_top();
//                 if(prev != NULL) {
//                     is_normal_back = true;
//                     normal_back_prev_screen_id = gui_scr_get_id(prev);
//                     printf("[Normal Back] Previous page ID: %d\n", normal_back_prev_screen_id);

//                     // 初始化临时管理器，使用ID而非指针
//                     gui_scr_manager_init(&normal_back_manager);
//                     gui_scr_manager_add(&normal_back_manager, normal_back_prev_screen_id);
//                     gui_scr_manager_add(&normal_back_manager, act_scr_id);

//                     gui_scr_switch_set_manager(&normal_back_manager);
//                     gui_scr_switch_set_get_scr_cb(normal_back_get_scr);
//                     using_normal_back_manager = true;
//                 } else {
//                     is_normal_back = false;
//                 }
//             } else {
//                 /* 在卡片管理器中或页面栈为空，不是普通界面返回 */
//                 is_normal_back = false;
//                 if(idx == -1 && gui_scr_stack_is_empty()) {
//                     printf("[Normal Back] Normal screen but stack is empty - Page ID: %d\n", act_scr_id);
//                 } else if (gui_scr_stack_is_empty()) {
//                     gui_scr_switch_set_manager(&card_manage);
//                 }
//             }
//         } else {
//             is_normal_back = false;
//         }

//         /* 检查是否启用页面切换 */
//         if(is_normal_back) {
//             /* 普通界面：不依赖gui_scr_switch_is_enable，直接启用右滑返回 */
//             is_switch_enable = true;
//         } else if(is_entering_menu) {
//             /* WALLPAPER界面：不依赖gui_scr_switch_is_enable，启用滑动处理 */
//             is_switch_enable = true;
//         } else {
//             /* 卡片界面：使用原有的检查逻辑 */
//             is_switch_enable = gui_scr_switch_is_enable() & card_switch.move_en;
//         }

//         if(!is_switch_enable) return;
//         /* ========== 新增结束 ========== */

//         /* 初始化切换状态 */
//         card_switch.start_pos = proc->types.pointer.act_point;
//         card_switch.end_pos = proc->types.pointer.act_point;
//         card_switch.cur_pos = proc->types.pointer.act_point;
//         card_switch.start_left = proc->types.pointer.act_point.x;
//         card_switch.start_pos_x = proc->types.pointer.act_point.x;

//         /* 获取当前页面的偏移量（用于处理页面切换动画中断的情况） */
//         lv_obj_t * scr = lv_scr_act();
//         card_switch.scr_offset_pos.x = lv_obj_get_x(scr);
//         card_switch.scr_offset_pos.y = lv_obj_get_y(scr);

//         /* 获取初始滑动方向 */
//         card_switch.first_result = gui_scr_switch_get_dir(&card_switch.start_pos, &card_switch.end_pos);
//         card_switch.result = card_switch.first_result;
//     }
//     else {
//         /* 如果已经在触摸过程中 */

//         /* 如果已经有滚动的控件，不进行页面切换 */
//         if(is_scroll_obj) return;

//         /* 检测是否有子控件正在滚动 */
//         if(!is_scroll_obj && !is_moving) {
//             lv_obj_t * act_obj = NULL;
//             lv_disp_t * disp = lv_disp_get_default();
//             /* 在系统层、顶层、活动层中查找对象 */
//             act_obj = lv_indev_search_obj(lv_disp_get_layer_sys(disp), &proc->types.pointer.act_point);
//             if(act_obj == NULL) act_obj = lv_indev_search_obj(lv_disp_get_layer_top(disp), &proc->types.pointer.act_point);
//             if(act_obj == NULL) act_obj = lv_indev_search_obj(lv_disp_get_scr_act(disp), &proc->types.pointer.act_point);

//             /* 向上遍历父对象，检查是否有滚动控件 */
//             if(act_obj != NULL) {
//                 while(act_obj != NULL) {
//                     if(lv_obj_is_scrolling(act_obj)) {
//                         is_scroll_obj = true;
//                         return;
//                     }
//                     act_obj = lv_obj_get_parent(act_obj);
//                 }
//             }
//         }
//         /* 如果不允许切换，直接返回 */
//         if(!is_switch_enable) return;
//         if(is_scroll_obj) return;

//         /* 更新当前坐标和方向 */
//         card_switch.cur_pos = proc->types.pointer.act_point;
//         card_switch.result = gui_scr_switch_get_dir(&card_switch.start_pos, &card_switch.cur_pos);
//         /* 如果还没有开始移动，检查是否达到移动条件 */
//         if(!is_moving) {
//             /* ========== 新增：不同界面的滑动处理 ========== */
//             if(is_normal_back) {
//                 /* 普通界面只有右滑才触发返回（从左向右滑动） */
//                 if(card_switch.result & LV_DIR_RIGHT) {
//                     is_moving = true;
//                 }
//             } else if(is_menu_operation) {
//                 /* 菜单界面：左右划都触发返回到WALLPAPER */
//                 if(card_switch.result & (LV_DIR_LEFT | LV_DIR_RIGHT)) {
//                     is_moving = true;
//                 }
//             } else if(is_entering_menu) {
//                 /* WALLPAPER界面：右滑进入菜单，左滑进行卡片切换 */
//                 if(card_switch.result & LV_DIR_RIGHT) {
//                     /* 右滑：进入菜单 */
//                     is_moving = true;
//                     /* 设置菜单操作标志，清除进入菜单标志 */
//                     is_entering_menu = false;
//                     is_menu_operation = true;
//                     printf("[WALLPAPER] Right swipe detected, will enter menu\n");

//                     /* 立即切换到菜单管理器，让滑动时就能看到菜单页面的效果 */
//                     gui_scr_manager_init(&menu_manager);
//                     gui_scr_manager_add(&menu_manager, GUI_SCREEN_WALLPAPER);
//                     gui_scr_manager_add(&menu_manager, active_menu_screen_id);
//                     gui_scr_switch_set_manager(&menu_manager);
//                     gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//                     is_returning_from_menu = false;
//                 } else if(card_switch.result & LV_DIR_LEFT) {
//                     /* 左滑：进行正常的卡片切换 */
//                     is_moving = true;
//                     /* 取消菜单逻辑，使用卡片逻辑 */
//                     is_entering_menu = false;
//                     printf("[WALLPAPER] Left swipe detected, will use card switch\n");
//                 }
//             } else {
//                 /* 卡片界面：左右滑动都支持 */
//                 if(card_switch.result & (LV_DIR_LEFT | LV_DIR_RIGHT)) {
//                     is_moving = true;
//                 }
//             }
//             /* ========== 新增结束 ========== */
//         }
//         else {
//             /* 已经在移动中，执行跟手移动 */

//             /* ========== 新增：WALLPAPER界面的特殊处理 ========== */
//             /* 检查当前是否在WALLPAPER界面且还在等待方向判定 */
//             if(is_entering_menu) {
//                 gui_scr_t * current_screen = gui_scr_get_act();
//                 if(current_screen != NULL && gui_scr_get_id(current_screen) == GUI_SCREEN_WALLPAPER) {
//                     /* 计算实际滑动距离 */
//                     lv_coord_t slide_distance = card_switch.cur_pos.x - card_switch.start_pos.x;

//                     /* 如果滑动距离超过5像素，判定为右滑 */
//                     if(slide_distance > 5) {
//                         /* 右滑：进入菜单 */
//                         is_entering_menu = false;
//                         is_menu_operation = true;
//                         printf("[WALLPAPER] Right swipe detected (distance: %d), switching to menu manager\n", slide_distance);

//                         /* 立即切换到菜单管理器，让滑动时就能看到菜单页面的效果 */
//                         gui_scr_switch_set_manager(&menu_manager);
//                         gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//                         is_returning_from_menu = false;
//                     }
//                     /* 如果滑动距离小于-5像素，判定为左滑 */
//                     else if(slide_distance < -5) {
//                         /* 左滑：进行正常的卡片切换 */
//                         is_entering_menu = false;
//                         printf("[WALLPAPER] Left swipe detected (distance: %d), using card manager\n", slide_distance);
//                     }
//                 }
//             }

//             /* 统一使用gui_scr_switch_move，无论是卡片界面还是普通界面 */
//             printf("[Touch Move] is_menu_operation: %d, mode: %d\n", is_menu_operation, card_switch_anim.mode);
//             gui_scr_switch_move(&card_switch, card_switch_anim.mode);
//         }
//     }
// }

// /**
//  * @brief 处理触摸释放事件
//  * @param proc 输入处理对象
//  */
// static void indev_proc_release(_lv_indev_proc_t * proc)
// {
//     /* 重置状态 */
//     is_switch_enable = true;
//     is_first_press = false;

//     /* 如果正在移动，执行页面切换动画 */
//     if(is_moving) {
//         printf("Card release - trigger switch animation");
//         is_moving = false;

//         /* ========== 新增：WALLPAPER界面右滑进入菜单处理 ========== */
//         /* 使用is_menu_operation来判断是否在WALLPAPER界面右滑进入菜单 */
//         if(is_menu_operation && (card_switch.result & LV_DIR_RIGHT)) {
//             /* 计算滑动距离（从左向右滑动） */
//             lv_coord_t slide_distance = card_switch.cur_pos.x - card_switch.start_pos.x;

//             /* 只有滑动距离超过阈值（屏幕宽度的30%）才触发进入菜单 */
//             lv_disp_t * disp = lv_disp_get_default();
//             lv_coord_t threshold = disp->driver->hor_res * 3 / 10;  // 30% of screen width

//             // if(slide_distance > threshold) {
//             //     printf("WALLPAPER - enter menu screen, distance: %d", slide_distance);

                
//             // } else {
//             //     printf("WALLPAPER - slide distance %d not enough (threshold: %d), cancel enter menu",
//             //                slide_distance, threshold);
//             //     /* 恢复卡片管理器 */
//             //     gui_scr_switch_set_manager(&card_manage);
//             //     gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//             //     is_menu_operation = false;
//             // }
//             /* 统一使用gui_scr_switch_move_anim实现卡片效果 */
//                 card_switch_anim.anim_start_cb = anim_start_cb;
//                 card_switch_anim.anim_end_cb = anim_end_cb;
//                 card_switch_anim.load_scr = load_scr_cb;
//                 card_switch_anim.src_id = card_switch.src_in_touchdown;

//                 printf("[WALLPAPER Release] Executing menu switch animation\n");
//                 /* 执行页面切换动画 */
//                 gui_scr_switch_move_anim(&card_switch_anim);

//             /* 重置滚动标志 */
//             is_scroll_obj = false;
//             return;
//         }
//         /* ========== 新增结束 ========== */

//         /* ========== 新增：菜单界面返回处理 ========== */
//         if(is_menu_operation && (card_switch.result & (LV_DIR_LEFT | LV_DIR_RIGHT))) {
//             /* 计算滑动距离 */
//             lv_coord_t slide_distance = LV_ABS(card_switch.cur_pos.x - card_switch.start_pos.x);

//             /* 只有滑动距离超过阈值（屏幕宽度的30%）才触发返回 */
//             lv_disp_t * disp = lv_disp_get_default();
//             lv_coord_t threshold = disp->driver->hor_res * 3 / 10;  // 30% of screen width

//             // if(slide_distance > threshold) {
//             //     printf("MENU - return to WALLPAPER");

                
//             // } else {
//             //     printf("MENU - slide distance %d not enough (threshold: %d), cancel return",
//             //                slide_distance, threshold);

//             //     /* 恢复卡片界面原来的管理器设置 */
//             //     gui_scr_switch_set_manager(&card_manage);
//             //     gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//             //     is_menu_operation = false;
//             //     is_returning_from_menu = false;
//             //     menu_prev_screen = NULL;
//             // }
//             /* 统一使用gui_scr_switch_move_anim实现卡片效果 */
//                 card_switch_anim.anim_start_cb = anim_start_cb;
//                 card_switch_anim.anim_end_cb = anim_end_cb;
//                 card_switch_anim.load_scr = load_scr_cb;
//                 card_switch_anim.src_id = card_switch.src_in_touchdown;

//                 /* 执行页面切换动画 */
//                 gui_scr_switch_move_anim(&card_switch_anim);
//             /* 重置菜单操作标志 */
//             is_menu_operation = false;

//             /* 重置滚动标志 */
//             is_scroll_obj = false;
//             return;
//         }

//         /* ========== 新增：WALLPAPER界面左滑处理 ========== */
//         /* 如果是在WALLPAPER界面左滑，需要确保使用卡片管理器 */
//         gui_scr_t * current_screen = gui_scr_get_act();
//         if(current_screen != NULL && gui_scr_get_id(current_screen) == GUI_SCREEN_WALLPAPER &&
//            (card_switch.result & LV_DIR_LEFT)) {
//             /* 恢复卡片管理器，确保左滑时使用卡片切换 */
//             gui_scr_switch_set_manager(&card_manage);
//             gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//             printf("[WALLPAPER] Left swipe - using card manager\n");
//         }
//         /* ========== 新增结束 ========== */

//         /* ========== 新增：普通界面右滑返回处理 ========== */
//         if(is_normal_back && (card_switch.result & LV_DIR_RIGHT)) {
//             lv_coord_t slide_distance = card_switch.cur_pos.x - card_switch.start_pos.x;
//             lv_disp_t * disp = lv_disp_get_default();
//             lv_coord_t threshold = disp->driver->hor_res * 3 / 10;

//             // if(slide_distance > threshold && !gui_scr_stack_is_empty()) {
//             //     printf("Normal screen - pop to previous screen\n");
                
//             // } else {
//             //     printf("Normal screen - slide distance %d not enough (threshold: %d) or stack empty, cancel return\n",
//             //         slide_distance, threshold);
//             //     // 取消返回，标记清除（末尾会统一恢复管理器，这里只需重置标志）
//             //     is_normal_back = false;
//             // }
//             card_switch_anim.anim_start_cb = anim_start_cb;
//             card_switch_anim.anim_end_cb = anim_end_cb;
//             card_switch_anim.load_scr = load_scr_cb;
//             card_switch_anim.src_id = card_switch.src_in_touchdown;
//             gui_scr_switch_move_anim(&card_switch_anim);
//             is_scroll_obj = false;
//             return;
//         }
//         /* ========== 新增结束 ========== */

//         /* 设置动画回调函数 */
//         card_switch_anim.anim_start_cb = anim_start_cb;
//         card_switch_anim.anim_end_cb = anim_end_cb;
//         card_switch_anim.load_scr = load_scr_cb;
//         card_switch_anim.src_id = card_switch.src_in_touchdown;

//         /* 执行页面切换动画 */
//         gui_scr_switch_move_anim(&card_switch_anim);
//     }

//     /* 重置滚动标志 */
//     is_scroll_obj = false;
//     /* 重置普通界面返回标志 */
//     is_normal_back = false;
//     /* 重置菜单相关标志 */
//     is_menu_operation = false;
//     is_entering_menu = false;

//     /* ========== 新增：恢复卡片界面原来的管理器设置 ========== */
//     // if(using_normal_back_manager) {
//     //     gui_scr_switch_set_manager(&card_manage);
//     //     gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//     //     // using_normal_back_manager = false;
//     //     normal_back_prev_screen_id = -1;
//     // }
//     if(is_returning_from_menu) {
//         gui_scr_switch_set_manager(&card_manage);
//         gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//         is_returning_from_menu = false;
//         menu_prev_screen = NULL;
//     }
//     /* ========== 新增结束 ========== */
// }

// /**
//  * @brief 重置输入设备查询状态
//  * @param indev 输入设备
//  */
// static void indev_proc_reset_query_handler(lv_indev_t * indev)
// {
//     if(indev->proc.reset_query) {
//         indev->proc.types.pointer.act_obj = NULL;
//         indev->proc.types.pointer.last_obj = NULL;
//         indev->proc.types.pointer.scroll_obj = NULL;
//         indev->proc.long_pr_sent = 0;
//         indev->proc.pr_timestamp = 0;
//         indev->proc.longpr_rep_timestamp = 0;
//         indev->proc.types.pointer.scroll_sum.x = 0;
//         indev->proc.types.pointer.scroll_sum.y = 0;
//         indev->proc.types.pointer.scroll_dir = LV_DIR_NONE;
//         indev->proc.types.pointer.scroll_throw_vect.x = 0;
//         indev->proc.types.pointer.scroll_throw_vect.y = 0;
//         indev->proc.types.pointer.gesture_sum.x = 0;
//         indev->proc.types.pointer.gesture_sum.y = 0;
//         indev->proc.reset_query = 0;
//     }
// }

// static int anim_end_tick = 0;
// int is_cardanim_end()
// {
//     if(is_card_anim_running)return 0;
//     int tick_called = lv_tick_get();
//     if(tick_called -  anim_end_tick > 120)
//     {
//         return 1;
//     }else{
//         return 0;
//     }
//     return 0;
// }
// /**
//  * @brief 页面切换动画开始回调
//  * @param src_id 源页面ID
//  */
// static void anim_start_cb(int32_t src_id)
// {
//     printf("Card animation start - src_page: %d", src_id);
//     /* ========== 新增：设置动画运行标志 ========== */
//     is_card_anim_running = true;
//     /* ========== 新增结束 ========== */
// }

// /**
//  * @brief 页面切换动画结束回调
//  * @param src_id 源页面ID
//  */
// static void anim_end_cb(int32_t src_id)
// {
//     printf("Card animation end - src_page: %d", src_id);
//     /* ========== 新增：清除动画运行标志，恢复触摸响应 ========== */
//     is_card_anim_running = false;
//     /* ========== 新增结束 ========== */
//     anim_end_tick = lv_tick_get();
// }



// /**
//  * @brief 加载目标页面回调
//  * @param src_id 目标页面ID
//  */
// static void load_scr_cb(int32_t src_id)
// {
//     gui_scr_t * scr = gui_scr_get(src_id);
//     gui_scr_t * act_scr = gui_scr_get_act();
//     lv_disp_t * disp = lv_disp_get_default();
//     int32_t cur_src_id = gui_scr_get_id(act_scr);

//     printf("[Card Switch] Target page: %d, Current page: %d\n", src_id, cur_src_id);

//     /* 如果目标页面和当前页面相同，或者目标页面无效，不做处理 */
//     if(scr == act_scr || scr == NULL) {
//         disp->prev_scr = NULL;
//         disp->bg_scr = NULL;
//         printf("[Card Switch] Same page or invalid target, skip loading\n");
//     }
//     else {
//         /* 清理之前的页面引用 */
//         disp->prev_scr = NULL;
//         disp->bg_scr = NULL;

//         /* ========== 新增：菜单操作处理 ========== */
//         if(is_menu_operation || is_returning_from_menu) {
//             printf("[Menu] Menu operation completed - Target: %d, Current: %d\n", src_id, cur_src_id);

//             /* 如果是从菜单返回到WALLPAPER，从页面栈中弹出WALLPAPER */
//             if((cur_src_id == GUI_SCREEN_ARC_MENU || cur_src_id == GUI_SCREEN_STAR_MENU) && src_id == GUI_SCREEN_WALLPAPER) {
//                 if(!gui_scr_stack_is_empty()) {
//                     gui_scr_t * top_scr = gui_scr_stack_top();
//                     if(top_scr != NULL && gui_scr_get_id(top_scr) == GUI_SCREEN_WALLPAPER) {
//                         gui_scr_stack_pop();
//                         printf("[Menu] Popped WALLPAPER from stack\n");
//                     }
//                 }
//             }
//             /* 如果是进入菜单，将当前页面压入页面栈 */
//             else if(cur_src_id == GUI_SCREEN_WALLPAPER && (src_id == GUI_SCREEN_ARC_MENU || src_id == GUI_SCREEN_STAR_MENU)) {
//                 gui_scr_stack_push(act_scr);
//                 printf("[Menu] Pushed WALLPAPER to stack\n");
//             }

//             /* 恢复卡片界面原来的管理器设置 */
//             gui_scr_switch_set_manager(&card_manage);
//             gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//             is_menu_operation = false;
//             is_returning_from_menu = false;
//             menu_prev_screen = NULL;
//         }
//         /* ========== 新增结束 ========== */

//         /* ========== 新增：普通界面返回处理 ========== */
//         if(using_normal_back_manager) {
//             uint32_t stack_len_before = gui_scr_stack_get_len();
//             printf("[Normal Back] Before pop - Stack length: %u, Target page: %d\n", stack_len_before, src_id);

//             // 弹出栈顶页面（即当前正在离开的页面所对应的上一级）
//             if (!gui_scr_stack_is_empty()) {
//                 gui_scr_t * popped = gui_scr_stack_pop();
//                 printf("[Normal Back] Popped page ID: %d\n", gui_scr_get_id(popped));
//             } else {
//                 printf("[Normal Back] Stack is empty, cannot pop\n");
//             }

//             // 恢复卡片管理器
//             // gui_scr_switch_set_manager(&card_manage);
//             // gui_scr_switch_set_get_scr_cb(get_setuped_scr);
//             // using_normal_back_manager = false;
//             // normal_back_prev_screen_id = -1;

//             printf("[Normal Back] Loaded page: %d\n", src_id);
//         }
//         /* ========== 新增结束 ========== */

//         /* 加载目标页面（无动画，因为动画已经在gui_scr_switch_move_anim中处理） */
//         ui_load_scr_anim(&guider_ui, scr, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
//         // ui_load_scr_anim(&guider_ui, scr, LV_SCR_LOAD_ANIM_NONE, 0, 0,false, false, false);
//         printf("[Card Switch] Loaded page: %d -> %d\n", cur_src_id, src_id);
//     }
// }

// /**
//  * @brief 获取或创建指定页面
//  * @param scr_id 页面ID
//  * @return 页面对象指针，失败返回NULL
//  */
// static gui_scr_t * get_setuped_scr(int32_t scr_id)
// {
//     gui_scr_t * screen = ui_get_scr(scr_id);
//     if(screen == NULL) return NULL;

//     printf("[Card] Get page - ID: %d\n", scr_id);

//     /* 如果页面未创建或已删除，创建页面 */
//     if(screen->scr == NULL || lv_obj_is_valid(screen->scr) == false) {
//         if(screen->setup_cb != NULL) {
//             screen->scr = screen->setup_cb(&guider_ui);
//             screen->is_del = false;

//             /* 检查页面是否创建成功 */
//             if(screen->scr == NULL || lv_obj_is_valid(screen->scr) == false) {
//                 screen->is_del = true;
//                 printf("[Card] Failed to create page: %d\n", scr_id);
//                 return NULL;
//             }
//             else {
//                 /* 页面创建成功，初始化消息和事件 */
//                 gui_msg_init_ui();
//                 gui_msg_init_events();
//                 printf("[Card] Page created successfully: %d\n", scr_id);
//             }
//         }
//     }

//     return screen;
// }

// static void release_scr_cb(int32_t scr_id)
// {
//     gui_scr_t * scr = gui_scr_get(scr_id);
//     lv_disp_t * disp = lv_disp_get_default();
//     if(scr == NULL || gui_scr_is_act(scr)) return;
//     if(disp != NULL && scr->scr != NULL && disp->prev_scr == scr->scr) return;

//     if(scr->scr != NULL && lv_obj_is_valid(scr->scr)) {
//         lv_obj_del(scr->scr);
//     }

//     scr->scr = NULL;
//     scr->is_del = true;
//     scr->is_act = false;
//     scr->need_rebuild = false;

//     if(scr->unload_cb != NULL) {
//         scr->unload_cb(&guider_ui);
//     }
// }

// /**
//  * @brief 普通界面返回的获取页面回调
//  * @param scr_id 页面ID
//  * @return 页面对象指针，失败返回NULL
//  */
// static gui_scr_t * normal_back_get_scr(int32_t scr_id)
// {
//     // 如果请求的页面是上一级页面，从栈中重新获取（保证时效性）
//     if (scr_id == normal_back_prev_screen_id && !gui_scr_stack_is_empty()) {
//         gui_scr_t * prev_scr = gui_scr_stack_top();
//         if (prev_scr && gui_scr_get_id(prev_scr) == scr_id) {
//             // 页面未创建或已删除时重新创建
//             if (prev_scr->scr == NULL || lv_obj_is_valid(prev_scr->scr) == false) {
//                 if (prev_scr->setup_cb != NULL) {
//                     prev_scr->scr = prev_scr->setup_cb(&guider_ui);
//                     prev_scr->is_del = false;
//                     if (prev_scr->scr == NULL || lv_obj_is_valid(prev_scr->scr) == false) {
//                         prev_scr->is_del = true;
//                         printf("[Normal Back] Failed to create page: %d\n", scr_id);
//                         return NULL;
//                     }
//                     // 注意：不要在这里调用 gui_msg_init_ui/events，避免重复初始化
//                     printf("[Normal Back] Page created successfully: %d\n", scr_id);
//                 }
//             }
//             return prev_scr;
//         } else {
//             printf("[Normal Back] Stack top mismatch, expected ID %d, got %d\n",
//                    scr_id, prev_scr ? gui_scr_get_id(prev_scr) : -1);
//         }
//     }
//     // 其他页面（如当前页面）使用标准获取方式
//     return get_setuped_scr(scr_id);
// }
// #endif