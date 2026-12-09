# 需要编译的 .c 文件
c_SRC_FILES := \
	apps/common/app_mode_manager/app_mode_manager.c \
	apps/common/bt_common/bt_test_api.c \
	apps/common/c++/cpp_run_init.c \
	apps/common/charge_box/chargeIc_manage.c \
	apps/common/charge_box/charge_ic/charge_ic_ac982.c \
	apps/common/charge_box/charge_ic/charge_ic_sy7609.c \
	apps/common/charge_box/chgbox_box.c \
	apps/common/charge_box/chgbox_ctrl.c \
	apps/common/charge_box/chgbox_det.c \
	apps/common/charge_box/chgbox_full_timer.c \
	apps/common/charge_box/chgbox_handshake.c \
	apps/common/charge_box/chgbox_ui.c \
	apps/common/charge_box/chgbox_wireless.c \
	apps/common/charge_box/soc.c \
	apps/common/clock_manager/clock_manager.c \
	apps/common/config/app_config.c \
	apps/common/config/bt_name_parse.c \
	apps/common/config/bt_profile_config.c \
	apps/common/config/cfg_tool_cdc.c \
	apps/common/config/cfg_tool_statistics_functions/cfg_tool_statistics.c \
	apps/common/config/ci_transport_uart.c \
	apps/common/config/new_cfg_tool.c \
	apps/common/debug/assert.c \
	apps/common/debug/debug.c \
	apps/common/debug/debug_lite.c \
	apps/common/debug/debug_uart_config.c \
	apps/common/dev_manager/dev_manager.c \
	apps/common/dev_manager/dev_reg.c \
	apps/common/dev_manager/dev_update.c \
	apps/common/device/in_ear_detect/in_ear_detect.c \
	apps/common/device/in_ear_detect/in_ear_manage.c \
	apps/common/device/key/adkey.c \
	apps/common/device/key/adkey_rtcvdd.c \
	apps/common/device/key/ctmu_touch_key.c \
	apps/common/device/key/iokey.c \
	apps/common/device/key/irkey.c \
	apps/common/device/key/key_driver.c \
	apps/common/device/key/rdec_key.c \
	apps/common/device/key/touch_key.c \
	apps/common/device/key/uart_key.c \
	apps/common/device/sensor/ir_sensor/ir_manage.c \
	apps/common/device/sensor/ir_sensor/jsa1221.c \
	apps/common/device/sensor/ntc/ntc_det.c \
	apps/common/device/storage_device/nandflash/ftl_device.c \
	apps/common/device/storage_device/nandflash/nandflash.c \
	apps/common/device/storage_device/nandflash/nandflash_part.c \
	apps/common/device/storage_device/norflash/inside_norflash.c \
	apps/common/device/storage_device/norflash/norflash_espi.c \
	apps/common/device/storage_device/norflash/norflash_sfc.c \
	apps/common/device/touch_panel/cst816d/cst816d.c \
	apps/common/device/touch_panel/cst816d/cst815c.c \
	apps/common/device/touch_panel/ft3x68/ft3x68.c \
	apps/common/device/touch_panel/spt5113c/spt5113c.c \
	apps/common/fat_nor/cfg_private.c \
	apps/common/fat_nor/virfat_flash.c \
	apps/common/file_operate/file_bs_deal.c \
	apps/common/file_operate/file_manager.c \
	apps/common/flashdb/fal.c \
	apps/common/flashdb/src/fdb.c \
	apps/common/flashdb/src/fdb_kvdb.c \
	apps/common/flashdb/src/fdb_tsdb.c \
	apps/common/flashdb/src/fdb_util.c \
	apps/common/music/breakpoint.c \
	apps/common/music/music_decrypt.c \
	apps/common/music/music_id3.c \
	apps/common/music/music_player.c \
	apps/common/net/lwip_2_1_3/port/LwIP.c \
	apps/common/net/lwip_2_1_3/port/bt_ethernetif.c \
	apps/common/net/lwip_2_1_3/port/ext_wireless_ethernetif.c \
	apps/common/net/lwip_2_1_3/port/sys_arch.c \
	apps/common/net/lwip_2_1_3/port/wireless_ethernetif.c \
	apps/common/pay/upay_t_head_v2/app/antchain/src/bot_adapter.c \
	apps/common/pay/upay_t_head_v2/hal/csi/hsc32i1/hs_private.c \
	apps/common/pay/upay_t_head_v2/hal/csi/softse/aes.c \
	apps/common/pay/upay_t_head_v2/hal/csi/softse/kdf.c \
	apps/common/pay/upay_t_head_v2/hal/csi/softse/sha256.c \
	apps/common/pay/upay_t_head_v2/hal/csi/softse/utils.c \
	apps/common/pay/upay_t_head_v2/hal/csi/vendor_cache.c \
	apps/common/pay/upay_t_head_v2/hal/csi/vendor_crypto.c \
	apps/common/pay/upay_t_head_v2/hal/csi/vendor_product.c \
	apps/common/pay/upay_t_head_v2/hal/csi/vendor_rot.c \
	apps/common/pay/upay_t_head_v2/hal/csi/vendor_ssp.c \
	apps/common/pay/upay_t_head_v2/hal/network/alipay_net_kal.c \
	apps/common/pay/upay_t_head_v2/jl_transitcode/transit_other_adapation.c \
	apps/common/pay/upay_t_head_v2/jl_transitcode/transit_task.c \
	apps/common/perf_counter/perf_counter.c \
	apps/common/temp_trim/dtemp_pll_trim.c \
	apps/common/test/fs_test.c \
	apps/common/time/time.c \
	apps/common/timestamp/timestamp.c \
	apps/common/ui/lcd/lcd_ui_api.c \
	apps/common/ui/lcd/lcd_ui_return_page.c \
	apps/common/update/ex_flash_file_download.c \
	apps/common/update/lc_flash_ufw_update.c \
	apps/common/update/norflash_ufw_update.c \
	apps/common/update/reusable_update.c \
	apps/common/update/testbox_uart_update.c \
	apps/common/update/testbox_update.c \
	apps/common/update/uart_update.c \
	apps/common/update/uart_update_master.c \
	apps/common/update/update.c \
	apps/common/update/user_file_download/ext_flash_file_download.c \
	apps/common/update/user_file_download/nand_zone_file_download.c \
	apps/common/update/user_file_download/reserve_file_download.c \
	apps/common/update/user_file_download/user_file_download.c \
	apps/watch/app_main.c \
	apps/watch/audio/jlstream_event_handler.c \
	apps/watch/audio/mix_record_api.c \
	apps/watch/audio/scene_switch.c \
	apps/watch/audio/tone_table.c \
	apps/watch/audio/vol_sync.c \
	apps/watch/board/adkey_config.c \
	apps/watch/board/br35/board_ac7074_demo/board_ac7074_demo.c \
	apps/watch/board/br35/board_ac707n_csc_demo/board_ac707n_csc_demo.c \
	apps/watch/board/br35/board_ac707n_demo/board_ac707n_demo.c \
	apps/watch/board/iokey_config.c \
	apps/watch/board/rdeckey_config.c \
	apps/watch/call/call_common.c \
	apps/watch/data_storage/data_call_log_storage.c \
	apps/watch/data_storage/data_message_storage.c \
	apps/watch/data_storage/data_phonebook_storage.c \
	apps/watch/data_storage/data_rcsp_interface.c \
	apps/watch/data_storage/data_storage_fdb.c \
	apps/watch/data_storage/data_storage_null.c \
	apps/watch/data_storage/data_storage_vm.c \
	apps/watch/data_storage/data_weather_storage.c \
	apps/watch/demo/pbg_demo.c \
	apps/watch/demo/trans_data_demo.c \
	apps/watch/health_manager/algo/shm_algo_gsensor.c \
	apps/watch/health_manager/common/health_manager.c \
	apps/watch/health_manager/common/shm_common_api.c \
	apps/watch/health_manager/common/shm_file_api.c \
	apps/watch/health_manager/common/shm_info_storage.c \
	apps/watch/health_manager/detect/shm_det_mense.c \
	apps/watch/health_manager/module/shm_mod_blood_oxygen.c \
	apps/watch/health_manager/module/shm_mod_daily_active.c \
	apps/watch/health_manager/module/shm_mod_heart_rate.c \
	apps/watch/health_manager/module/shm_mod_sleep.c \
	apps/watch/health_manager/module/shm_mod_sport.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_bt_disconn.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_continuous_heart_rate.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_exercise_heart_rate.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_fall_detection.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_personal_info.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_pressure_detection.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_raise_wrist.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_rcsp_interface.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_sedentary.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_sensor_opt.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_info_opt/sport_info_sleep_detection.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_opt/sport_data_rcsp_interface.c \
	apps/watch/health_manager/rcsp_adaptor/sport_data_sync_opt/sport_data_sync_rcsp_interface.c \
	apps/watch/log_config/app_config.c \
	apps/watch/log_config/lib_btctrler_config.c \
	apps/watch/log_config/lib_btstack_config.c \
	apps/watch/log_config/lib_driver_config.c \
	apps/watch/log_config/lib_jlui_config.c \
	apps/watch/log_config/lib_media_config.c \
	apps/watch/log_config/lib_net_config.c \
	apps/watch/log_config/lib_system_config.c \
	apps/watch/log_config/lib_update_config.c \
	apps/watch/message/adapter/app_msg.c \
	apps/watch/message/adapter/audio_player.c \
	apps/watch/message/adapter/battery.c \
	apps/watch/message/adapter/btstack.c \
	apps/watch/message/adapter/driver.c \
	apps/watch/message/adapter/key.c \
	apps/watch/mode/bt/a2dp_play.c \
	apps/watch/mode/bt/bt.c \
	apps/watch/mode/bt/bt_app_msg_handler.c \
	apps/watch/mode/bt/bt_background.c \
	apps/watch/mode/bt/bt_emitter.c \
	apps/watch/mode/bt/bt_event_func.c \
	apps/watch/mode/bt/bt_key_func.c \
	apps/watch/mode/bt/bt_key_msg_table.c \
	apps/watch/mode/bt/bt_slience_detect.c \
	apps/watch/mode/bt/dual_conn.c \
	apps/watch/mode/bt/low_latency.c \
	apps/watch/mode/bt/poweroff.c \
	apps/watch/mode/bt/sniff.c \
	apps/watch/mode/bt/tone.c \
	apps/watch/mode/common/app_default_msg_handler.c \
	apps/watch/mode/common/dev_multiplex_api.c \
	apps/watch/mode/common/dev_status.c \
	apps/watch/mode/idle/idle.c \
	apps/watch/mode/idle/idle_app_msg_handler.c \
	apps/watch/mode/idle/idle_key_msg_table.c \
	apps/watch/mode/key_tone.c \
	apps/watch/mode/music/music.c \
	apps/watch/mode/music/music_app_msg_handler.c \
	apps/watch/mode/music/music_key_msg_table.c \
	apps/watch/mode/power_on/power_on.c \
	apps/watch/mode/update/update.c \
	apps/watch/net/net_event.c \
	apps/watch/product_test/product_test.c \
	apps/watch/product_test/pt_gpio.c \
	apps/watch/product_test/pt_gsensor.c \
	apps/watch/product_test/pt_hr.c \
	apps/watch/product_test/pt_lcd_tp.c \
	apps/watch/product_test/pt_motor.c \
	apps/watch/product_test/pt_sd.c \
	apps/watch/product_test/pt_speaker_mic.c \
	apps/watch/sensor_hub/algo_motion_config.c \
	apps/watch/sensor_hub/gsensor/sc7a20.c \
	apps/watch/sensor_hub/msensor/driver_mmc5603.c \
	apps/watch/sensor_hub/sensor_driver.c \
	apps/watch/sensor_hub/sensor_driver_p11.c \
	apps/watch/sensor_hub/sensor_hal_acceler.c \
	apps/watch/sensor_hub/sensor_hal_gyro.c \
	apps/watch/sensor_hub/sensor_hal_magnetic.c \
	apps/watch/sensor_hub/sensor_hal_vc_hr_11.c \
	apps/watch/sensor_hub/sensor_hal_wrist_tilt.c \
	apps/watch/sensor_hub/sensor_hub.c \
	apps/watch/sensor_hub/sensor_service_compass.c \
	apps/watch/sensor_hub/sensor_service_motion.c \
	apps/watch/sensor_hub/sensor_service_vc_hr_spo2.c \
	apps/watch/sensor_hub/sensor_service_wrist_tilt.c \
	apps/watch/test/rssi.c \
	apps/watch/third_part/app_protocol_deal.c \
	apps/watch/third_part/ear1103_trans/slim_smartbox_core_code.c \
	apps/watch/tools/app_testbox.c \
	apps/watch/ui/jlgpu_demo/demo_lcd_dual_buf.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_affine.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_blend.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_color_swap.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_compress.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_custom.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_dither.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_flash_565.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_football.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_gaussianblur.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_main.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_mask.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_output.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_permult.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_perspective.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_ram_565.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_ram_L1.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_res.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_scale_inherit.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_task.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_task_fill.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_task_linegrad.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_texture.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_texture_affine.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_texture_crop.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_texture_edge.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_texture_input.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_texture_mask.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_texture_perspective.c \
	apps/watch/ui/jlgpu_demo/gpu_demo_with_psram.c \
	apps/watch/ui/jlgpu_demo/jpeg_demo.c \
	apps/watch/ui/jlui_app/STYLE_CSC_PUBLIC_MOLDS/smartbox_info_manager.c \
	apps/watch/ui/jlui_app/lyrics_api.c \
	apps/watch/ui/jlui_app/ui_app_msg_watch_style.c \
	apps/watch/ui/jlui_app/ui_dial_manage.c \
	apps/watch/ui/jlui_app/ui_screen_saver.c \
	apps/watch/ui/jlui_app/ui_sys_param_api.c \
	apps/watch/ui/jlui_app/watch_syscfg_manage.c \
	apps/watch/ui/ui_app_module/mense_manage/mense_manage.c \
	apps/watch/ui/ui_app_module/ui_app_effect/ui_app_effect.c \
	apps/watch/ui/ui_app_module/ui_global_msg/ui_global_msg.c \
	apps/watch/ui/ui_key_remap.c \
	apps/watch/user_cfg.c \
	cpu/br35/charge/charge.c \
	cpu/br35/charge/charge_config.c \
	cpu/br35/charge/chargebox_hw.c \
	cpu/br35/charge/chargestore.c \
	cpu/br35/charge/chargestore_config.c \
	cpu/br35/charge/charge_soc.c \
	cpu/br35/overlay_code.c \
	cpu/br35/periph/led/pwm_led.c \
	cpu/br35/periph/mcpwm.c \
	cpu/br35/periph/touch/lpctmu_hw.c \
	cpu/br35/power/key_wakeup.c \
	cpu/br35/power/p11_cbuf.c \
	cpu/br35/power/power_app.c \
	cpu/br35/power/power_config.c \
	cpu/br35/power/power_gate.c \
	cpu/br35/power/power_port.c \
	cpu/br35/setup.c \
	cpu/br35/ui_driver/interface/gpu_demo.c \
	cpu/br35/ui_driver/interface/gpu_draw.c \
	cpu/br35/ui_driver/interface/gpu_port_demo.c \
	cpu/br35/ui_driver/interface/gpu_task.c \
	cpu/br35/ui_driver/interface/jpeg_manager.c \
	cpu/br35/ui_driver/interface/lcd_task.c \
	cpu/br35/ui_driver/interface/ui_buf_manager.c \
	cpu/br35/ui_driver/interface/ui_platform.c \
	cpu/br35/ui_driver/interface/ui_resource.c \
	cpu/br35/ui_driver/lcd_drive/lcd_drive.c \
	cpu/br35/ui_driver/lcd_drive/lcd_mcu/lcd_mcu_JD5858_360x360.c \
	cpu/br35/ui_driver/lcd_drive/lcd_rgb/lcd_rgb_480x272.c \
	cpu/br35/ui_driver/lcd_drive/lcd_rgb/lcd_rgb_st7789v_240x240.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_GC9B71_320x386.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_ICNA3310B_466x466.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_JD9161C_480x480.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_JD9853_320x172.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_SD3302_466x466.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_ST77903_400x400_v2.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_sh8501a_240x296.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_qspi_st77916_320x385.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_gc9307_RQ_BOE_172x320.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_gc9307_RQ_BOE_240x296.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_gc9307_RQ_BOE_360x360.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_rm69330_454x454.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_sh8601a_454x454.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_st7789_BOE1.54_update_240x240.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_st7789v_240x240.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/oled_spi_nb3030_172x320.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_co5300_466x466_v1.c \
	cpu/br35/ui_driver/lcd_drive/lcd_spi/lcd_spi_st7775s_176x220.c \
	cpu/components/iic_api.c \
	cpu/components/iic_soft.c \
	cpu/components/ir_decoder.c \
	cpu/components/ir_encoder.c \
	cpu/components/rdec.c \
	cpu/components/rdec_soft.c \
	cpu/config/gpio_config.c \
	cpu/config/gpio_file_parse.c \
	cpu/config/lib_power_config.c \
	cpu/periph_demo/gptimer_demo.c \
	cpu/periph_demo/iic_master_demo.c \
	cpu/periph_demo/iic_slave_demo.c \
	cpu/periph_demo/ir_encoder_decoder_demo.c \
	cpu/periph_demo/ledc_test.c \
	cpu/periph_demo/pwm_led_test.c \
	cpu/periph_demo/rdec_soft_demo.c \
	cpu/periph_demo/sd_test.c \
	cpu/periph_demo/spi_test.c \
	cpu/periph_demo/syscfg_otp_demo.c \
	cpu/periph_demo/uart_test.c \
	cpu/power/msg.c \


# 需要编译的 .S 文件
S_SRC_FILES := \
	apps/watch/sdk_version.z.S \


# 需要编译的 .s 文件
s_SRC_FILES :=


# 需要编译的 .cpp 文件
cpp_SRC_FILES := \
	apps/common/c++/cxx_runtime.cpp \


# 需要编译的 .cc 文件
cc_SRC_FILES :=


# 需要编译的 .cxx 文件
cxx_SRC_FILES :=


include build/fileList.mk

# 链接参数
LFLAGS := \
	--plugin-opt=-pi32v2-always-use-itblock=false \
	--plugin-opt=-enable-ipra=true \
	--plugin-opt=-pi32v2-merge-max-offset=4096 \
	--plugin-opt=-pi32v2-enable-simd=true \
	--plugin-opt=mcpu=r3 \
	--plugin-opt=-global-merge-on-const \
	--plugin-opt=-inline-threshold=5 \
	--plugin-opt=-inline-max-allocated-size=32 \
	--plugin-opt=-inline-normal-into-special-section=true \
	--plugin-opt=-dont-used-symbol-list=malloc,free,sprintf,printf,puts,putchar \
	--plugin-opt=save-temps \
	--plugin-opt=-pi32v2-enable-rep-memop \
	--plugin-opt=-warn-stack-size=256 \
	--sort-common \
	--plugin-opt=-used-symbol-file=apps/watch/sdk_used_list.used \
	--plugin-opt=-enable-movable-region=true \
	--plugin-opt=-movable-region-section-prefix=.movable.slot. \
	--plugin-opt=-movable-region-stub-section-prefix=.movable.stub. \
	--plugin-opt=-movable-region-prefix=.movable.region. \
	--plugin-opt=-movable-region-stub-prefix=__movable_stub_ \
	--plugin-opt=-movable-region-stub-swi-number=-2 \
	--plugin-opt=-movable-region-map-file-list=apps/watch/movable/funcname.txt \
	--plugin-opt=-movable-region-section-map-file-list=apps/watch/movable/section.txt \
	--plugin-opt=-movable-region-exclude-func-file-list=apps/watch/movable/exclude.txt \
	--plugin-opt=-pi32v2-large-program=true \
	--plugin-opt=-floating-point-may-trap=true \
	--gc-sections \
	--plugin-opt=-pi32v2-csync-before-rti=true \
	--start-group \
	cpu/br35/liba/cpu.a \
	cpu/br35/liba/system.a \
	cpu/br35/liba/btstack.a \
	cpu/br35/liba/rcsp_stack.a \
	cpu/br35/liba/btctrler.a \
	cpu/br35/liba/aec.a \
	cpu/br35/liba/media.a \
	cpu/br35/liba/alpay_iot_vendor.a \
	cpu/br35/liba/fmna_stack.a \
	cpu/br35/liba/lib_fmy_auth_br35.a \
	cpu/br35/liba/libepmotion.a \
	cpu/br35/liba/libAptFilt_pi32v2_OnChip.a \
	cpu/br35/liba/libEchoSuppress_pi32v2_OnChip.a \
	cpu/br35/liba/libNoiseSuppress_pi32v2_OnChip.a \
	cpu/br35/liba/libSplittingFilter_pi32v2_OnChip.a \
	cpu/br35/liba/libSMS_TDE_pi32v2_OnChip.a \
	cpu/br35/liba/libDelayEstimate_pi32v2_OnChip.a \
	cpu/br35/liba/libDualMicSystem_pi32v2_OnChip.a \
	cpu/br35/liba/libAdaptiveEchoSuppress_pi32v2_OnChip.a \
	cpu/br35/liba/libOpcore_maskrom_pi32v2_OnChip.a \
	cpu/br35/liba/lib_esco_audio_plc.a \
	cpu/br35/liba/noisegate.a \
	cpu/br35/liba/sbc_eng_lib.a \
	cpu/br35/liba/lib_mp3_dec.a \
	cpu/br35/liba/mp3_decstream_lib.a \
	cpu/br35/liba/lib_mty_dec.a \
	cpu/br35/liba/lib_wav_dec.a \
	cpu/br35/liba/lib_adpcm_code.a \
	cpu/br35/liba/lib_adpcm_ima_code.a \
	cpu/br35/liba/lib_mp3_encode.a \
	cpu/br35/liba/agreement.a \
	cpu/br35/liba/lc3_codec_lib.a \
	cpu/br35/liba/opus_enc_lib.a \
	cpu/br35/liba/libLHDCv4DecodeLib.a \
	cpu/br35/liba/lib_ldac_dec.a \
	cpu/br35/liba/lib_ogg_opus_dec.a \
	cpu/br35/liba/lib_ogg_vorbis_dec.a \
	cpu/br35/liba/libjlsp.a \
	cpu/br35/liba/libjlsp_kws.a \
	cpu/br35/liba/lib_advaudio_plc.a \
	cpu/br35/liba/drc.a \
	cpu/br35/liba/lib_drc_advance.a \
	cpu/br35/liba/DynamicEQ.a \
	cpu/br35/liba/lib_ape_dec.a \
	cpu/br35/liba/VirtualBass.a \
	cpu/br35/liba/lib_plateReverb_adv.a \
	cpu/br35/liba/lib_reverb_cal.a \
	cpu/br35/liba/lib_wtgv2_dec.a \
	cpu/br35/liba/lib_voiceChanger.a \
	cpu/br35/liba/lib_flac_dec.a \
	cpu/br35/liba/lib_pitch_speed.a \
	cpu/br35/liba/lib_Chorus.a \
	cpu/br35/liba/lib_PcmDelay.a \
	cpu/br35/liba/lib_wma_dec.a \
	cpu/br35/liba/lib_FrequencyShift.a \
	cpu/br35/liba/howling.a \
	cpu/br35/liba/SpectrumShow.a \
	cpu/br35/liba/lib_StereoWidener.a \
	cpu/br35/liba/lib_HarmonicExciter.a \
	cpu/br35/liba/lib_drc_detect.a \
	cpu/br35/liba/lib_mp2_code.a \
	cpu/br35/liba/lib_SurroundEffect.a \
	cpu/br35/liba/lib_resample_fast_cal.a \
	cpu/br35/liba/lib_AutoWah.a \
	cpu/br35/liba/lib_PingPongDelay.a \
	cpu/br35/liba/lib_ThreeD_effect.a \
	cpu/br35/liba/libllns.a \
	cpu/br35/liba/libkwscommon.a \
	cpu/br35/liba/libjlsp_kws_far_keyword.a \
	cpu/br35/liba/lib_msbc_codec.a \
	cpu/br35/liba/lib_f2a_dec.a \
	cpu/br35/liba/lib_ccm_cipher.a \
	cpu/br35/liba/lib_limiter.a \
	cpu/br35/liba/lib_speex_codec.a \
	cpu/br35/liba/qr_code.a \
	cpu/br35/liba/noisegate.a  \
	cpu/br35/liba/sensor_algorithm_jl_compass.a \
	cpu/br35/liba/sensor_algorithm_jl_motion.a \
	apps/watch/sensor_hub/driver_vc_hr_11/vc_lib_hr_v637_jieli_NA_01.a \
	apps/watch/sensor_hub/driver_vc_hr_11/vc_lib_spo2_lc11s_int_JieLi_NA_01.a \
	apps/watch/sensor_hub/driver_vc_hr_11/vc_lib_sportMotion_std_int_jieli_NA_01.a \
	cpu/br35/liba/lib_SW_FFT_pi32v2_OnChip.a \
	cpu/br35/liba/lib_wtg_dec.a \
	cpu/br35/liba/bfilterfun_lib.a \
	cpu/br35/liba/lib_wtgv2_rom_dec.a \
	cpu/br35/liba/lib_bt_aac_dec.a \
	cpu/br35/liba/crypto_toolbox_Osize.a \
	cpu/br35/liba/lib_dns.a \
	cpu/br35/liba/update.a \
	cpu/br35/liba/quickjs.a \
	cpu/br35/liba/mbedtls_3_4_0.a \
	cpu/br35/liba/lwip_2_1_3.a \
	cpu/br35/liba/websocket.a \
	cpu/br35/liba/http_cli.a \
	--whole-archive \
	apps/common/pay/upay_t_head_v2/3rdparty/protobuf-c/lib/lib3rdparty_protobuf-c_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/3rdparty/mbedtls/lib/lib3rdparty_mbedtls_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/3rdparty/regex/lib/lib3rdparty_regex_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/3rdparty/sm3/lib/lib3rdparty_sm3_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/3rdparty/uEcc/lib/lib3rdparty_uEcc_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/3rdparty/cJSON/lib/lib3rdparty_cJSON_pi32_jl.a \
	--no-whole-archive \
	--whole-archive  \
	apps/common/pay/upay_t_head_v2/app/aid_code/lib/libapp_aid_code_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/app/bind_ble/lib/libapp_bind_ble_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/app/pay_code/lib/libapp_pay_code_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/app/pay_result/lib/libapp_pay_result_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/app/provision/lib/libapp_provision_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/app/scan_pay/lib/libapp_scan_pay_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/app/setting/lib/libapp_setting_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/app/trans_code/lib/libapp_trans_code_pi32_jl.a \
	--no-whole-archive  \
	--whole-archive   \
	apps/common/pay/upay_t_head_v2/fwk/bind_status/lib/libfwk_bind_status_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/ble_communicate/lib/libfwk_ble_communicate_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/common/lib/libfwk_common_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/crypt/lib/libfwk_crypt_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/crypt_ext/lib/libfwk_crypt_ext_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/device_certificate/lib/libfwk_device_certificate_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/js_api/lib/libfwk_js_api_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/network/lib/libfwk_network_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/quickjs_adapt/lib/libfwk_quickjs_adapt_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/secure_mode_se/lib/libfwk_secure_mode_se_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/sm2/lib/libfwk_sm2_pi32_jl.a \
	apps/common/pay/upay_t_head_v2/fwk/storage/lib/libfwk_storage_pi32_jl.a \
	--no-whole-archive   \
	--whole-archive    \
	apps/common/pay/upay_t_head_v2/hal/csi/lib/libhal_csi_pi32_jl.a \
	--no-whole-archive    \
	--whole-archive     \
	apps/common/pay/upay_t_head_v2/share/common/lib/libshare_common_pi32_jl.a \
	--no-whole-archive     \
	--whole-archive      \
	apps/common/pay/upay_t_head_v2/app/antchain/lib/libapp_antchain_JL_gcc.a \
	--no-whole-archive      \
	apps/common/c++/libstdc++/ucos/libemutls.a \
	apps/common/c++/libstdc++/ucos/libc++.a \
	apps/common/c++/libstdc++/ucos/libc++abi.a \
	cpu/br35/liba/common_lib.a \
	cpu/br35/liba/cbuf.a \
	cpu/br35/liba/lbuf.a \
	cpu/br35/liba/printf.a \
	cpu/br35/liba/device.a \
	cpu/br35/liba/fs.a \
	cpu/br35/liba/ascii.a \
	cpu/br35/liba/cfg_tool.a \
	cpu/br35/liba/vm.a \
	cpu/br35/liba/ftl.a \
	cpu/br35/liba/debug_record.a \
	cpu/br35/liba/sscanf.a \
	--whole-archive     \
	cpu/br35/liba/gpu.a \
	--no-whole-archive      \
	cpu/br35/liba/res_new.a \
	cpu/br35/liba/ui_expand.a \
	cpu/br35/liba/font_new.a \
	cpu/br35/liba/ui_draw_new.a \
	cpu/br35/liba/jlui_effect.a \
	cpu/br35/liba/lvgl_v8.a \
	cpu/br35/liba/gif.a \
	lib_gpu/libgpu_szjl.a \
	--end-group \
	cpu/br35/liba/libc.a \
	-Tcpu/br35/sdk.ld \
	-M=cpu/br35/tools/sdk.map \
	--plugin-opt=mcpu=r3 \
	--plugin-opt=-mattr=+fprev1 \


LIBPATHS := \
	-L$(SYS_LIB_DIR) \


LIBS := \
	$(SYS_LIB_DIR)/libm.a \
	$(SYS_LIB_DIR)/libc.a \
	$(SYS_LIB_DIR)/libm.a \
	$(SYS_LIB_DIR)/libcompiler-rt.a \



c_OBJS    := $(c_SRC_FILES:%.c=%.c.o)
S_OBJS    := $(S_SRC_FILES:%.S=%.S.o)
s_OBJS    := $(s_SRC_FILES:%.s=%.s.o)
cpp_OBJS  := $(cpp_SRC_FILES:%.cpp=%.cpp.o)
cxx_OBJS  := $(cxx_SRC_FILES:%.cxx=%.cxx.o)
cc_OBJS   := $(cc_SRC_FILES:%.cc=%.cc.o)



OBJS      := $(c_OBJS) $(S_OBJS) $(s_OBJS) $(cpp_OBJS) $(cxx_OBJS) $(cc_OBJS) 

include mylvgl.mk

DEP_FILES := $(OBJS:%.o=%.d)


OBJS      := $(addprefix $(BUILD_DIR)/, $(OBJS))
DEP_FILES := $(addprefix $(BUILD_DIR)/, $(DEP_FILES))





# 表示下面的不是一个文件的名字，无论是否存在 all, clean, pre_build 这样的文件
# 还是要执行命令
# see: https://www.gnu.org/software/make/manual/html_node/Phony-Targets.html
.PHONY: all clean pre_build

# 不要使用 make 预设置的规则
# see: https://www.gnu.org/software/make/manual/html_node/Suffix-Rules.html
.SUFFIXES:

all: pre_build $(GPU_LIB) $(OUT_ELF) 
	$(info +POST-BUILD)
	$(QUITE) $(RUN_POST_SCRIPT) sdk

pre_build:
	$(info +PRE-BUILD)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P apps/watch/sdk_used_list.c -o apps/watch/sdk_used_list.used
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P apps/watch/movable/section.c -o apps/watch/movable/section.txt
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P cpu/br35/sdk_ld.c -o cpu/br35/sdk.ld
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P cpu/br35/tools/download.c -o $(POST_SCRIPT)
	$(QUITE) $(FIXBAT) $(POST_SCRIPT)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P cpu/br35/tools/isd_config_rule.c -o cpu/br35/tools/isd_config.ini

ifeq ($(LINK_AT), 1)
$(OUT_ELF): $(OBJS)
	$(info +LINK $@)
	$(shell $(MKDIR) $(@D))
	$(file >$(OBJ_FILE), $(OBJS))
	$(QUITE) $(LD) -o $(OUT_ELF) @$(OBJ_FILE) $(LFLAGS) $(LIBPATHS) $(LIBS)
else
$(OUT_ELF): $(OBJS)
	$(info +LINK $@)
	$(shell $(MKDIR) $(@D))
	$(QUITE) $(LD) -o $(OUT_ELF) $(OBJS) $(LFLAGS) $(LIBPATHS) $(LIBS)
endif


$(BUILD_DIR)/%.c.o : %.c
	$(info +CC $<)
	$(QUITE) $(MKDIR) $(@D)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -MMD -MF $(@:.o=.d) -c $< -o $@

$(BUILD_DIR)/%.S.o : %.S
	$(info +AS $<)
	$(QUITE) $(MKDIR) $(@D)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -MMD -MF $(@:.o=.d) -c $< -o $@

$(BUILD_DIR)/%.s.o : %.s
	$(info +AS $<)
	$(QUITE) $(MKDIR) $(@D)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -MMD -MF $(@:.o=.d) -c $< -o $@

$(BUILD_DIR)/%.cpp.o : %.cpp
	$(info +CXX $<)
	$(QUITE) $(MKDIR) $(@D)
	$(QUITE) $(CXX) $(CXXFLAGS) $(CFLAGS) $(DEFINES) $(INCLUDES) -MMD -MF $(@:.o=.d) -c $< -o $@

$(BUILD_DIR)/%.cxx.o : %.cxx
	$(info +CXX $<)
	$(QUITE) $(MKDIR) $(@D)
	$(QUITE) $(CXX) $(CXXFLAGS) $(CFLAGS) $(DEFINES) $(INCLUDES) -MMD -MF $(@:.o=.d) -c $< -o $@

$(BUILD_DIR)/%.cc.o : %.cc
	$(info +CXX $<)
	$(QUITE) $(MKDIR) $(@D)
	$(QUITE) $(CXX) $(CXXFLAGS) $(CFLAGS) $(DEFINES) $(INCLUDES) -MMD -MF $(@:.o=.d) -c $< -o $@

-include $(DEP_FILES)


ifeq ($(CONFIG_BUILD_GPU_LIB), 1)
# 编译规则：每个.c文件生成对应的.o文件
$(GPU_OBJ_FILES): $(BUILD_DIR)/%.o: %.c
	$(info +CC [LIB] $<)
	$(QUITE) $(MKDIR) $(@D)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -fvisibility=hidden -MMD -MF $(@:.o=.d) -c $< -o $@

# 打包规则：将所有.o文件打包成静态库
$(GPU_LIB): $(GPU_OBJ_FILES)
	$(info +AR $@)
	$(QUITE) $(MKDIR) $(GPU_LIB_STANDALONE_DIR)
	$(QUITE) $(AR) rc $@ $^
endif
