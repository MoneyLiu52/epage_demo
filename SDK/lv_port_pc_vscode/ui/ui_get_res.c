#include "ui_get_res.h"
#include "fs/fs.h"


UI_RESFILE *specfile;
// struct image_file file ={0};

static int usr_res_flash_info_get(struct flash_file_info *file_info, char *path, char *str, int mmu_tab)
{
#if TCFG_NANDFLASH_DEV_ENABLE
    return 0;
#else
    // return __ui_res_flash_info_get(file_info, path, str,  1, TCFG_SDFILE_FLASH_DEV_PATY_BASE, mmu_tab);  // TCFG_SDFILE_FLASH_DEV_PATY_BASE 需要配置成自己的分区基地址
#endif
}

struct flash_file_info file_info1;
lv_img_dsc_info_t * lv_get_img_by_id(const void * src)
{
    char *u8_p = (char *)src;
    struct flash_file_info file_info;
    struct image_file file = {0};

    int dsc_len = sizeof(lv_img_dsc_info_t);
    printf("dsc_len:%d\n" , dsc_len);
    lv_img_dsc_info_t * dsc = (lv_img_dsc_info_t *)lv_mem_alloc(dsc_len);

    lv_img_dsc_t * img_dsc  = &dsc->img_dsc;
    usr_data_t * img_file = &dsc->file;

    int id = 0;
    if(src == NULL) return NULL;
    if(dsc == NULL) return NULL;
    char path[] = "storage/res_nor_mode/C/res/ui.res";
    if(!specfile){
        specfile =  res_fopen(path, "r");
        usr_res_flash_info_get(&file_info1, path, "res", true);
    }
    // printf("func:%s , src = %s\n", __func__ , u8_p);
    if(u8_p){
        id = strtol(u8_p, NULL, 16);
        printf("id:0x%x \n" , id);
        struct flash_file_info file_info;

        int open_image_by_id(int prj, UI_RESFILE *specfile, struct image_file *f, int id, int page);
        open_image_by_id(0 , specfile, &file, (id & 0xffff), id >> 16);
        ui_res_get_image_flash_info(&file_info,&file_info1 ,&file);
        // printf("file_info.offset:0x%x , file_info.tab[0]:0x%x , addr:0x%x \n" , file_info.offset , file_info.tab[0] , file_info.offset +file_info.tab[0]);
        // printf("file_info1.offset:0x%x , file_info1.tab[0]:0x%x\n" , file_info1.offset , file_info1.tab[0]);
        // printf("file->compress:%d,\n file->offset:0x%x.\n file->len:%d,\n file->width:%d,\n file->height:%d\n",file.compress , file.offset , file.len , file.width , file.height);

        img_dsc->header.always_zero = 0;
        img_dsc->header.cf = LV_IMG_CF_TRUE_COLOR_ALPHA; // 可以设置成对应的图片格式
        img_dsc->header.h = file.height;
        img_dsc->header.w = file.width;
        img_dsc->data_size = file.len;
        img_dsc->data = (const uint8_t *)(file_info.tab[0] + file_info.offset);
        img_dsc->header.reserved |= BIT(0); // 设置为自定义解码格式
        img_file->compress = file.compress;
        // printf("img_dsc->data:%p , dsc:0x%x \n", img_dsc->data , dsc);
        return dsc;
    }   
    return NULL;
}

void lv_football_get_res_by_id(const void * src , struct ui_image_attrs *file_attr)
{
    char *u8_p = (char *)src;
    int id = 0;
    if(src == NULL) return ;
    if(file_attr == NULL) return ;
    char path[] = "storage/res_nor_mode/C/res/ui.res";
    if(!specfile){
        specfile =  res_fopen(path, "r");
        usr_res_flash_info_get(&file_info1, path, "res", true);
    }
    if(u8_p){
        id = strtol(u8_p, NULL, 16);
        printf("id:0x%x \n" , id);
        struct flash_file_info file_info;
        struct image_file file = {0};
        int open_image_by_id(int prj, UI_RESFILE *specfile, struct image_file *f, int id, int page);
        open_image_by_id(0 , specfile, &file, (id & 0xffff), id >> 16);
        ui_res_get_image_flash_info(&file_info,&file_info1 ,&file);
        printf("file.compress:%d,\n file.offset:0x%x.\n file.len:%d,\n file.width:%d,\n file.height:%d\n",\
        file.compress , file.offset , file.len , file.width , file.height);

        file_attr->width = file.width;
        file_attr->height = file.height;
        file_attr->format = file.format;
        file_attr->clut_format = file.clut_format;
        file_attr->compress = file.compress;
        file_attr->clut_format = file.clut_format;
        file_attr->has_clut = file.has_clut;
        file_attr->tab = file_info.tab;
        file_attr->data = file_info.offset;
        file_attr->len = file.len;
        file_attr->gpu_format = res_format_to_gpu(file.format);

    }
}