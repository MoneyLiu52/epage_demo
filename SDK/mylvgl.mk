


# LVGL组件使能开关,默认使能
CONFIG_LVGL_ENABLE ?= 1    

# GPU库编译开关，默认关闭
CONFIG_BUILD_GPU_LIB ?= 1

# GPU库编译开关，默认关闭
# CONFIG_DEL_LIB_SRC ?= 1

# 定义独立的GPU库目录
GPU_LIB_STANDALONE_DIR := lib_gpu
GPU_LIB_NAME := libgpu_szjl.a


GPU_SRC_DIRS := \
  lv_port_pc_vscode/lvgl/src/draw/custom_gpu \
  lv_port_pc_vscode/lvgl/src/extra/libs/jlani/lib \
  lv_port_pc_vscode/lvgl/src/extra/libs/jlani/lib/A \
  lv_port_pc_vscode/lvgl/src/extra/libs/jlani/lib/B \
  lv_port_pc_vscode/lvgl/src/extra/libs/jlparse
GPU_SRC_FILES := $(foreach dir,$(GPU_SRC_DIRS),$(wildcard $(dir)/*.c))


GPU_HEAD_DIRS := \
  lv_port_pc_vscode/lvgl/src/extra/libs/jlani/lib \
  lv_port_pc_vscode/lvgl/src/extra/libs/jlani/lib/A \
  lv_port_pc_vscode/lvgl/src/extra/libs/jlani/lib/B \

GPU_HEAD_FILES := $(foreach dir,$(GPU_HEAD_DIRS),$(wildcard $(dir)/*.h))


DEL_SRC_FILES := \
  $(GPU_SRC_FILES)\
  $(GPU_HEAD_FILES)\


# 根据编译开关决定GPU库路径
ifeq ($(CONFIG_BUILD_GPU_LIB), 1)
  # 编译模式：输出到独立目录
  GPU_OBJ_FILES := $(addprefix $(BUILD_DIR)/,$(GPU_SRC_FILES:.c=.o))
  GPU_LIB := $(GPU_LIB_STANDALONE_DIR)/$(GPU_LIB_NAME)
else
  # 链接模式：从独立目录链接
  GPU_OBJ_FILES :=
      
  $(shell rm -f $(DEL_SRC_FILES))

  GPU_LIB := $(GPU_LIB_STANDALONE_DIR)/$(GPU_LIB_NAME)

  LFLAGS += \
    $(GPU_LIB) 
endif


# LIBS := \
#  	$(GPU_LIB) \


ifeq ($(strip $(CONFIG_LVGL_ENABLE)),1)

# v8
LVGL_DIR = lv_port_pc_vscode
LVGL_DIR_NAME = lvgl

# v9
# LVGL_PATH ?= lv_port_pc_vscode/lvgl 

include lv_port_pc_vscode/lvgl/lvgl.mk
INCLUDES += -Ilv_port_pc_vscode/lv_conf.h
INCLUDES += -Ilv_port_pc_vscode/lvgl
INCLUDES += -Ilv_port_pc_vscode/ui
INCLUDES += -Ilv_port_pc_vscode/lvgl/tests/src/extra/libs/jlparse

CSRCS += lv_port_pc_vscode/main/src/main.c
CSRCS += lv_port_pc_vscode/main/src/main_gpu.c
CSRCS += lv_port_pc_vscode/main/src/mouse_cursor_icon.c
CSRCS += lv_port_pc_vscode/main/src/myFont.c

# CSRCS += lv_port_pc_vscode/lvgl/tests/src/test_fonts/ubuntu_font.c
# \lv_port_pc_vscode\lvgl\demos\benchmark\assets/img_benchmark_cogwheel_rgb565a8.c


CSRCS += $(shell find -L $(LVGL_DIR)/ui  -name "*.c")

COBJS := $(CSRCS:%.c=%.c.o)
endif



OBJS      += $(if $(filter 1,$(CONFIG_LVGL_ENABLE)),$(COBJS))


# # 根据编译开关决定是否将GPU库作为依赖
# ifeq ($(CONFIG_BUILD_GPU_LIB), 1)
# # all:= pre_build $(GPU_LIB) $(OUT_ELF)
# # else
# # all:= pre_build $(OUT_ELF)
# endif




# 添加静态库编译规则
# GPU库编译规则





