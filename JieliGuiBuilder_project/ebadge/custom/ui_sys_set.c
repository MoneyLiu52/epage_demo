#include "custom.h"

#if !LV_USE_GUIBUILDER_SIMULATOR
#include "app_config.h"
#include "ui/ui_api.h"
#include "events_adapter.h"
#endif
extern void watch_reboot_or_shutdown(u8 flag, u8 erase);

void ui_sys_set_scr_event(lv_obj_t* src, int event) {
    if (event == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir & LV_DIR_RIGHT) {
            lv_indev_t *indev = lv_indev_get_act();
            lv_indev_reset(indev, NULL);
            lv_indev_wait_release(indev);
            ui_scr_stack_pop_anim(&guider_ui, LV_SCR_LOAD_ANIM_NONE, 0, 0, true, true, false);
        }
    }
}

void ui_sys_set_reset_event(lv_obj_t* src, int event) {
    if (event == LV_EVENT_CLICKED) {
        watch_reboot_or_shutdown(1, 1);
    }
}

void ui_sys_set_restart_event(lv_obj_t* src, int event) {
    if (event == LV_EVENT_CLICKED) {
        watch_reboot_or_shutdown(1, 0);
    }
}

void ui_sys_set_poweroff_event(lv_obj_t* src, int event) {
    if (event == LV_EVENT_CLICKED) {
        watch_reboot_or_shutdown(0, 0);
    }
}