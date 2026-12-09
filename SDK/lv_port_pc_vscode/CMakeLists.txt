cmake_minimum_required(VERSION 3.10)
project(lvgl)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

INCLUDE_DIRECTORIES(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/recoder
    ${PROJECT_SOURCE_DIR}/lv_lib_100ask
    ${PROJECT_SOURCE_DIR}/ui
    ${PROJECT_SOURCE_DIR}/ui/components
    ${PROJECT_SOURCE_DIR}/ui/screens
)

file(GLOB_RECURSE INCLUDES "lv_drivers/*.h" "lvgl/demos/*.h" "lvgl/*.h" "./*.h" "lvgl/examples/*.h" "recoder/*.h" "lv_lib_100ask/*.h")
file(GLOB_RECURSE SOURCES 
    "lv_drivers/*.c" 
    "lvgl/demos/*.c" 
    "lvgl/src/**/*.c"  # 使用 **/ 确保递归搜索所有子目录
    "lvgl/examples/*.c" 
    "recoder/*.c" 
    "lv_lib_100ask/*.c"
    "ui/*.c"
    "ui/**/*.c"  # 递归包含ui目录下的所有.c文件
)

# 添加ui子目录
add_subdirectory(ui)

# 排除build目录下的文件
list(FILTER SOURCES EXCLUDE REGEX ".*build.*")

SET(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
SET(CMAKE_CXX_FLAGS "-O3")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -lstdc++")

find_package(SDL2 REQUIRED SDL2)
include_directories(${SDL2_INCLUDE_DIRS})
add_executable(main main/src/main.c main/src/mouse_cursor_icon.c  lvgl/tests/src/test_fonts/ubuntu_font.c ${SOURCES} ${INCLUDES})
add_compile_definitions(LV_CONF_INCLUDE_SIMPLE)

add_compile_definitions(LV_LIB_100ASK_CONF_INCLUDE_SIMPLE)

# 链接库
target_link_libraries(main PRIVATE SDL2 ui)

add_custom_target(run COMMAND ${EXECUTABLE_OUTPUT_PATH}/main)