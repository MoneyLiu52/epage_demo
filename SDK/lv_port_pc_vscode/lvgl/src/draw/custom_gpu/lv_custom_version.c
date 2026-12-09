#include <stdio.h>
#include "lv_custom_version.h"

// 声明时间戳全局变量（外部可引用）
const char * gpu_lib_build_time = "2025.11.17";
const char * gpu_lib_build_info = "2025.11.17";

// 可选：提供获取时间戳的函数
const char * get_gpu_lib_build_time() 
{
    return gpu_lib_build_time;
}

const char * get_gpu_lib_build_info()
{
    return gpu_lib_build_info;
}

void lv_custom_version_print()
{
    printf("*************************************************************");
    printf("\n");
    printf("\tGPU lib build Time: %s\n", gpu_lib_build_time);
    printf("\tGPU lib build Info: %s  %s\n", gpu_lib_build_info , LV_CUSTOM_LIB_INFO);
    printf("*************************************************************");
    printf("\n");
}
