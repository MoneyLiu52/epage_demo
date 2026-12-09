#ifndef __LV_CUSTOM_VERSION_H__
#define __LV_CUSTOM_VERSION_H__

#define LV_CUSTOM_LIB_INFO_DEBUG "DEBUG"
#define LV_CUSTOM_LIB_INFO_RELEASE "RELEASE"
#define LV_CUSTOM_LIB_INFO  LV_CUSTOM_LIB_INFO_RELEASE

const char * get_gpu_lib_build_time() ;
const char * get_gpu_lib_build_info();
void lv_custom_version_print();


#endif /*__LV_CUSTOM_VERSION_H__*/