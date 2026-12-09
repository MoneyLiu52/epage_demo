/**
 * @file lv_draw_sdl_utils.h
 *
 */
#ifndef LV_DRAW_SDL_UTILS_H
#define LV_DRAW_SDL_UTILS_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../lv_conf_internal.h"
#if LV_USE_GPU_SDL

#include "lv_draw_sdl.h"
#include "../../misc/lv_color.h"
#include "../../misc/lv_area.h"

#include LV_GPU_SDL_INCLUDE_PATH

/*********************
 *      DEFINES
 *********************/
extern int aaaaa;
#define SDL_DestroyTexture(...)
#define SDL_SetRenderDrawColor(...) 
#define SDL_SetRenderDrawBlendMode(...) 
#define SDL_RenderFillRect(...) 
#define SDL_RenderCopy(...) 
#define  SDL_RenderSetClipRect(...) 
#define SDL_LockTexture(...) 0
#define SDL_SetPaletteColors(...)
#define SDL_RenderCopyEx(...)
#define SDL_SetTextureAlphaMod(...)
#define SDL_SetRenderTarget(...)
#define SDL_SetTextureColorMod(...)
#define SDL_FreeSurface(...)
#define SDL_CreateTextureFromSurface(...) 0
#define SDL_GetRenderTarget(...) 0
#define SDL_CreateTexture(...) 0
#define SDL_CreateRGBSurfaceFrom(...) 0
#define SDL_QueryTexture(...) 0
#define SDL_BITSPERPIXEL(...) 0
#define SDL_UnlockTexture(...) 
#define SDL_strlen(...)  0
#define SDL_SetSurfacePalette(...)  (aaaaa = aaaaa)
#define SDL_FreePalette(...) (aaaaa = aaaaa)
#define SDL_ConvertSurfaceFormat(...) (aaaaa = aaaaa)
#define SDL_RectEmpty(...) (aaaaa = aaaaa)
#define SDL_ComposeCustomBlendMode(...) (aaaaa = aaaaa)
#define SDL_memcmp(...) (aaaaa = aaaaa)
#define SDL_pow(...) (aaaaa = aaaaa)
#define SDL_atan2(...) (aaaaa = aaaaa)
#define SDL_sqrt(...) (aaaaa = aaaaa)
#define SDL_RectEquals(...) (aaaaa = aaaaa)
#define SDL_SetColorKey(...) (aaaaa = aaaaa)



#define SDL_assert  LV_ASSERT

#define  SDL_Renderer void


#define  SDL_Texture  void


typedef struct {
    int x;
    int y;
    int w;
    int h;
} SDL_Rect;

typedef struct {
    int x;
    int y;
} SDL_Point;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} SDL_Color;

typedef void SDL_Palette;

#define SDL_FLIP_HORIZONTAL 1
#define SDL_FLIP_VERTICAL 2

#define M_PI 3.1415926535

#define SDL_SetTextureBlendMode(a,b)    

#define SDL_BLENDMODE_NONE 1
#define SDL_BLENDMODE_BLEND 2
#define SDL_BLENDMODE_ADD 3
#define SDL_BLENDMODE_MOD 4

#define SDL_BLENDFACTOR_ZERO 1
#define SDL_BLENDFACTOR_ONE 2
#define SDL_BLENDFACTOR_SRC_COLOR 3
#define SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR 4
#define SDL_BLENDFACTOR_SRC_ALPHA 5
#define SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA 6
#define SDL_BLENDFACTOR_DST_COLOR 7
#define SDL_BLENDFACTOR_ONE_MINUS_DST_COLOR 8
#define SDL_BLENDFACTOR_DST_ALPHA 9
#define SDL_BLENDFACTOR_ONE_MINUS_DST_ALPHA 10
#define SDL_BLENDOPERATION_ADD 1
#define SDL_BLENDOPERATION_SUBTRACT 2
#define SDL_BLENDOPERATION_REV_SUBTRACT 3
#define SDL_BLENDOPERATION_MINIMUM 4
#define SDL_BLENDOPERATION_MAXIMUM 5

#define SDL_TEXTUREACCESS_STREAMING 0
#define SDL_TEXTUREACCESS_STATIC 1
#define SDL_TEXTUREACCESS_TARGET 2

typedef int SDL_BlendMode;
typedef int Uint32;
typedef void * SDL_Surface;

#define SDL_TRUE    1
#define SDL_FALSE   0

#define SDL_malloc lv_mem_alloc
#define SDL_free lv_mem_free
#define SDL_memset lv_memset
#define SDL_memcpy  lv_memcpy

#define SDL_AllocPalette lv_mem_alloc

#define SDL_FLIP_NONE 1

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

void _lv_draw_sdl_utils_init();

void _lv_draw_sdl_utils_deinit();

void lv_area_to_sdl_rect(const lv_area_t * in, SDL_Rect * out);

void lv_color_to_sdl_color(const lv_color_t * in, SDL_Color * out);

void lv_area_zoom_to_sdl_rect(const lv_area_t * in, SDL_Rect * out, uint16_t zoom, const lv_point_t * pivot);

SDL_Palette * lv_sdl_alloc_palette_for_bpp(const uint8_t * mapping, uint8_t bpp);

SDL_Surface * lv_sdl_create_opa_surface(lv_opa_t * opa, lv_coord_t width, lv_coord_t height, lv_coord_t stride);

SDL_Texture * lv_sdl_create_opa_texture(SDL_Renderer * renderer, lv_opa_t * pixels, lv_coord_t width,
                                        lv_coord_t height, lv_coord_t stride);

void lv_sdl_to_8bpp(uint8_t * dest, const uint8_t * src, int width, int height, int stride, uint8_t bpp);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_GPU_SDL*/
#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_DRAW_SDL_UTILS_H*/
