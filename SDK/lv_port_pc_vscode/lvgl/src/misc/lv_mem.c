/**
 * @file lv_mem.c
 * General and portable implementation of malloc and free.
 * The dynamic memory monitoring is also supported.
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_mem.h"
#include "lv_tlsf.h"
#include "lv_gc.h"
#include "lv_assert.h"
#include "lv_log.h"

#if LV_MEM_CUSTOM != 0
    #include LV_MEM_CUSTOM_INCLUDE
#endif

#ifdef LV_MEM_POOL_INCLUDE
    #include LV_MEM_POOL_INCLUDE
#endif

/*********************
 *      DEFINES
 *********************/
/*memset the allocated memories to 0xaa and freed memories to 0xbb (just for testing purposes)*/
#ifndef LV_MEM_ADD_JUNK
    #define LV_MEM_ADD_JUNK  0
#endif

#ifdef LV_ARCH_64
    #define MEM_UNIT         uint64_t
    #define ALIGN_MASK       0x7
#else
    #define MEM_UNIT         uint32_t
    #define ALIGN_MASK       0x3
#endif

#define ZERO_MEM_SENTINEL  0xa1b2c3d4

//新增：内存泄漏追踪功能开关（在lv_conf.h或此处定义）
//设置为1启用内存泄漏追踪
#ifndef LV_MEM_LEAK_TRACK_ENABLE
    #define LV_MEM_LEAK_TRACK_ENABLE  0  
#endif

//新增：打印每次分配/释放的详细信息（调试时启用，会增加大量打印）
#ifndef LV_MEM_LEAK_TRACK_VERBOSE
    #define LV_MEM_LEAK_TRACK_VERBOSE  0
#endif

/**********************
 *      TYPEDEFS
 **********************/

#if LV_MEM_LEAK_TRACK_ENABLE
//新增：内存追踪记录结构体 - 按调用地址分组统计
typedef struct {
    uint32_t caller_addr;     //调用者地址（通过rets获取）
    uint32_t alloc_count;     //累计分配次数
    uint32_t free_count;      //累计释放次数
    uint32_t total_bytes;     //累计分配的总字节数
    uint32_t leaked_bytes;    //估算泄漏字节数（平均大小 × 未释放次数）
    uint8_t  is_active;       //槽位是否已激活（1=激活，0=未使用）
} mem_track_slot_t;

//新增：追踪槽位数量（可根据实际需要调整，越多能追踪越多的调用点）
#define MEM_TRACK_MAX_SLOTS  128

//新增：泄漏详情记录（记录最近N个未释放的分配详情）
#define LEAK_DETAIL_MAX_RECORDS  32
typedef struct {
    void    *ptr;            //分配的内存指针
    uint32_t caller_addr;    //调用者地址
    uint32_t size;           //分配的大小
    uint8_t  is_active;      //记录是否有效
} leak_detail_record_t;
#endif

/**********************
 *  STATIC PROTOTYPES
 **********************/
#if LV_MEM_CUSTOM == 0
    static void lv_mem_walker(void * ptr, size_t size, int used, void * user);
#endif

#if LV_MEM_LEAK_TRACK_ENABLE
//新增：静态函数声明
static uint32_t lv_mem_get_caller_address(void);                           //获取调用者返回地址
static mem_track_slot_t* lv_mem_find_or_create_slot(uint32_t caller_addr);  //查找或创建槽位
static void lv_mem_track_alloc(uint32_t size, uint32_t caller);             //记录分配
static void lv_mem_track_free(uint32_t caller);                            //记录释放
static void lv_mem_add_leak_detail(void *ptr, uint32_t size, uint32_t caller);  //添加泄漏详情
static void lv_mem_remove_leak_detail(void *ptr);                          //移除泄漏详情
#endif

/**********************
 *  STATIC VARIABLES
 **********************/
#if LV_MEM_CUSTOM == 0
    static lv_tlsf_t tlsf;
    static uint32_t cur_used;
    static uint32_t max_used;
#endif

static uint32_t zero_mem = ZERO_MEM_SENTINEL; /*Give the address of this variable if 0 byte should be allocated*/

#if LV_MEM_LEAK_TRACK_ENABLE
//新增：按调用地址分组的追踪表
static mem_track_slot_t mem_track_table[MEM_TRACK_MAX_SLOTS];
//新增：泄漏详情记录表（记录最近未释放的分配）
static leak_detail_record_t leak_detail_table[LEAK_DETAIL_MAX_RECORDS];
//新增：统计信息
static uint32_t total_alloc_count = 0;     //累计分配次数
static uint32_t total_free_count = 0;      //累计释放次数
static uint32_t slot_overflow_count = 0;   //槽位溢出次数
#endif

/**********************
 *      MACROS
 **********************/
#if LV_LOG_TRACE_MEM
    #define MEM_TRACE(...) LV_LOG_TRACE(__VA_ARGS__)
#else
    #define MEM_TRACE(...)
#endif

#define COPY32 *d32 = *s32; d32++; s32++;
#define COPY8 *d8 = *s8; d8++; s8++;
#define SET32(x) *d32 = x; d32++;
#define SET8(x) *d8 = x; d8++;
#define REPEAT8(expr) expr expr expr expr expr expr expr expr

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/**
 * Initialize the dyn_mem module (work memory and other variables)
 */
void lv_mem_init(void)
{
#if LV_MEM_CUSTOM == 0

#if LV_MEM_ADR == 0
#ifdef LV_MEM_POOL_ALLOC
    tlsf = lv_tlsf_create_with_pool((void *)LV_MEM_POOL_ALLOC(LV_MEM_SIZE), LV_MEM_SIZE);
#else
    /*Allocate a large array to store the dynamically allocated data*/
    static LV_ATTRIBUTE_LARGE_RAM_ARRAY MEM_UNIT work_mem_int[LV_MEM_SIZE / sizeof(MEM_UNIT)];
    tlsf = lv_tlsf_create_with_pool((void *)work_mem_int, LV_MEM_SIZE);
#endif
#else
    tlsf = lv_tlsf_create_with_pool((void *)LV_MEM_ADR, LV_MEM_SIZE);
#endif
#endif

#if LV_MEM_ADD_JUNK
    LV_LOG_WARN("LV_MEM_ADD_JUNK is enabled which makes LVGL much slower");
#endif
}

/**
 * Clean up the memory buffer which frees all the allocated memories.
 * @note It work only if `LV_MEM_CUSTOM == 0`
 */
void lv_mem_deinit(void)
{
#if LV_MEM_CUSTOM == 0
    lv_tlsf_destroy(tlsf);
    lv_mem_init();
#endif
}

/**
 * Allocate a memory dynamically
 * @param size size of the memory to allocate in bytes
 * @return pointer to the allocated memory
 */
void * lv_mem_alloc(size_t size)
{
    uint32_t rets;
    __asm__ volatile("%0 = rets" : "=r"(rets));
    MEM_TRACE("allocating %lu bytes", (unsigned long)size);
    if(size == 0) {
        MEM_TRACE("using zero_mem");
        return &zero_mem;
    }

#if LV_MEM_CUSTOM == 0
    void * alloc = lv_tlsf_malloc(tlsf, size);
#else
    void * alloc = LV_MEM_CUSTOM_ALLOC(size);
#endif

    if(alloc == NULL) {
        LV_LOG_INFO("couldn't allocate memory (%lu bytes)", (unsigned long)size);
#if LV_LOG_LEVEL <= LV_LOG_LEVEL_INFO
        lv_mem_monitor_t mon;
        lv_mem_monitor(&mon);
        LV_LOG_INFO("used: %6d (%3d %%), frag: %3d %%, biggest free: %6d",
                    (int)(mon.total_size - mon.free_size), mon.used_pct, mon.frag_pct,
                    (int)mon.free_biggest_size);
#endif
    }
#if LV_MEM_ADD_JUNK
    else {
        lv_memset(alloc, 0xaa, size);
    }
#endif

    if(alloc) {
#if LV_MEM_CUSTOM == 0
        cur_used += size;
        max_used = LV_MAX(cur_used, max_used);
#endif

#if LV_MEM_LEAK_TRACK_ENABLE
        //新增：记录分配信息（按调用地址分组统计）
        total_alloc_count++;
        lv_mem_track_alloc(size, rets);
        //同时记录泄漏详情
        lv_mem_add_leak_detail(alloc, size, rets);

#if LV_MEM_LEAK_TRACK_VERBOSE
        //详细打印：每次分配都打印（调试时启用）
        printf("[MEM_ALLOC] ptr=%p, size=%u, caller=0x%08x\n",
               (void*)alloc, (unsigned int)size, (unsigned int)rets);
#endif
#endif
        MEM_TRACE("allocated at %p", alloc);
    }
    return alloc;
}

/**
 * Free an allocated data
 * @param data pointer to an allocated memory
 */
void lv_mem_free(void * data)
{
    MEM_TRACE("freeing %p", data);
    if(data == &zero_mem) return;
    if(data == NULL) return;

#if LV_MEM_CUSTOM == 0
#  if LV_MEM_ADD_JUNK
    lv_memset(data, 0xbb, lv_tlsf_block_size(data));
#  endif
    size_t size = lv_tlsf_free(tlsf, data);
    if(cur_used > size) cur_used -= size;
    else cur_used = 0;

#if LV_MEM_LEAK_TRACK_ENABLE
    //新增：记录释放信息（按调用地址分组统计）
    total_free_count++;
    uint32_t rets;
    __asm__ volatile("%0 = rets" : "=r"(rets));
    lv_mem_track_free(rets);
    //同时移除泄漏详情
    lv_mem_remove_leak_detail(data);

#if LV_MEM_LEAK_TRACK_VERBOSE
    //详细打印：每次释放都打印（调试时启用）
    printf("[MEM_FREE] ptr=%p, size=%u, caller=0x%08x\n", data, (unsigned int)size, (unsigned int)rets);
#endif
#endif

#else
    LV_MEM_CUSTOM_FREE(data);

#if LV_MEM_LEAK_TRACK_ENABLE
    //新增：LV_MEM_CUSTOM模式下记录释放信息
    total_free_count++;
    uint32_t rets;
    __asm__ volatile("%0 = rets" : "=r"(rets));
    lv_mem_track_free(rets);
    //同时移除泄漏详情
    lv_mem_remove_leak_detail(data);

#if LV_MEM_LEAK_TRACK_VERBOSE
    //详细打印：每次释放都打印（调试时启用）
    printf("[MEM_FREE] ptr=%p, caller=0x%08x\n", data, (unsigned int)rets);
#endif
#endif
#endif
}

/**
 * Reallocate a memory with a new size. The old content will be kept.
 * @param data pointer to an allocated memory.
 * Its content will be copied to the new memory block and freed
 * @param new_size the desired new size in byte
 * @return pointer to the new memory
 */
void * lv_mem_realloc(void * data_p, size_t new_size)
{
    MEM_TRACE("reallocating %p with %lu size", data_p, (unsigned long)new_size);
    if(new_size == 0) {
        MEM_TRACE("using zero_mem");
        lv_mem_free(data_p);
        return &zero_mem;
    }

    if(data_p == &zero_mem) return lv_mem_alloc(new_size);

#if LV_MEM_LEAK_TRACK_ENABLE
    //新增：realloc前先移除旧的泄漏详情记录（因为指针会变化）
    lv_mem_remove_leak_detail(data_p);
#endif

#if LV_MEM_CUSTOM == 0
    void * new_p = lv_tlsf_realloc(tlsf, data_p, new_size);
#else
    void * new_p = LV_MEM_CUSTOM_REALLOC(data_p, new_size);
#endif
    if(new_p == NULL) {
        LV_LOG_ERROR("couldn't allocate memory");
        return NULL;
    }

#if LV_MEM_LEAK_TRACK_ENABLE
    //新增：realloc成功后，记录新的分配和释放
    if(new_p != NULL) {
        total_alloc_count++;
        total_free_count++;
        uint32_t rets;
        __asm__ volatile("%0 = rets" : "=r"(rets));
        lv_mem_track_free(rets);      //旧内存算作一次释放
        lv_mem_track_alloc(new_size, rets);  //新内存算作一次分配
        //添加新的泄漏详情记录
        lv_mem_add_leak_detail(new_p, new_size, rets);
    }
#endif

    MEM_TRACE("allocated at %p", new_p);
    return new_p;
}

lv_res_t lv_mem_test(void)
{
    if(zero_mem != ZERO_MEM_SENTINEL) {
        LV_LOG_WARN("zero_mem is written");
        return LV_RES_INV;
    }

#if LV_MEM_CUSTOM == 0
    if(lv_tlsf_check(tlsf)) {
        LV_LOG_WARN("failed");
        return LV_RES_INV;
    }

    if(lv_tlsf_check_pool(lv_tlsf_get_pool(tlsf))) {
        LV_LOG_WARN("pool failed");
        return LV_RES_INV;
    }
#endif
    MEM_TRACE("passed");
    return LV_RES_OK;
}

/**
 * Give information about the work memory of dynamic allocation
 * @param mon_p pointer to a lv_mem_monitor_t variable,
 *              the result of the analysis will be stored here
 */
void lv_mem_monitor(lv_mem_monitor_t * mon_p)
{
    /*Init the data*/
    lv_memset(mon_p, 0, sizeof(lv_mem_monitor_t));
#if LV_MEM_CUSTOM == 0
    MEM_TRACE("begin");

    lv_tlsf_walk_pool(lv_tlsf_get_pool(tlsf), lv_mem_walker, mon_p);

    mon_p->total_size = LV_MEM_SIZE;
    mon_p->used_pct = 100 - (100U * mon_p->free_size) / mon_p->total_size;
    if(mon_p->free_size > 0) {
        mon_p->frag_pct = mon_p->free_biggest_size * 100U / mon_p->free_size;
        mon_p->frag_pct = 100 - mon_p->frag_pct;
    }
    else {
        mon_p->frag_pct = 0; /*no fragmentation if all the RAM is used*/
    }

    mon_p->max_used = max_used;

    MEM_TRACE("finished");
#endif
}

/**
 * Get a temporal buffer with the given size.
 * @param size the required size
 */
void * lv_mem_buf_get(uint32_t size)
{
    if(size == 0) return NULL;

    MEM_TRACE("begin, getting %d bytes", size);

    /*Try to find a free buffer with suitable size*/
    int8_t i_guess = -1;
    for(uint8_t i = 0; i < LV_MEM_BUF_MAX_NUM; i++) {
        if(LV_GC_ROOT(lv_mem_buf[i]).used == 0 && LV_GC_ROOT(lv_mem_buf[i]).size >= size) {
            if(LV_GC_ROOT(lv_mem_buf[i]).size == size) {
                LV_GC_ROOT(lv_mem_buf[i]).used = 1;
                return LV_GC_ROOT(lv_mem_buf[i]).p;
            }
            else if(i_guess < 0) {
                i_guess = i;
            }
            /*If size of `i` is closer to `size` prefer it*/
            else if(LV_GC_ROOT(lv_mem_buf[i]).size < LV_GC_ROOT(lv_mem_buf[i_guess]).size) {
                i_guess = i;
            }
        }
    }

    if(i_guess >= 0) {
        LV_GC_ROOT(lv_mem_buf[i_guess]).used = 1;
        MEM_TRACE("returning already allocated buffer (buffer id: %d, address: %p)", i_guess,
                  LV_GC_ROOT(lv_mem_buf[i_guess]).p);
        return LV_GC_ROOT(lv_mem_buf[i_guess]).p;
    }

    /*Reallocate a free buffer*/
    for(uint8_t i = 0; i < LV_MEM_BUF_MAX_NUM; i++) {
        if(LV_GC_ROOT(lv_mem_buf[i]).used == 0) {
            /*if this fails you probably need to increase your LV_MEM_SIZE/heap size*/
            void * buf = lv_mem_realloc(LV_GC_ROOT(lv_mem_buf[i]).p, size);
            LV_ASSERT_MSG(buf != NULL, "Out of memory, can't allocate a new buffer (increase your LV_MEM_SIZE/heap size)");
            if(buf == NULL) return NULL;

            LV_GC_ROOT(lv_mem_buf[i]).used = 1;
            LV_GC_ROOT(lv_mem_buf[i]).size = size;
            LV_GC_ROOT(lv_mem_buf[i]).p    = buf;
            MEM_TRACE("allocated (buffer id: %d, address: %p)", i, LV_GC_ROOT(lv_mem_buf[i]).p);
            return LV_GC_ROOT(lv_mem_buf[i]).p;
        }
    }

    LV_LOG_ERROR("no more buffers. (increase LV_MEM_BUF_MAX_NUM)");
    LV_ASSERT_MSG(false, "No more buffers. Increase LV_MEM_BUF_MAX_NUM.");
    return NULL;
}

/**
 * Release a memory buffer
 * @param p buffer to release
 */
void lv_mem_buf_release(void * p)
{
    MEM_TRACE("begin (address: %p)", p);

    for(uint8_t i = 0; i < LV_MEM_BUF_MAX_NUM; i++) {
        if(LV_GC_ROOT(lv_mem_buf[i]).p == p) {
            LV_GC_ROOT(lv_mem_buf[i]).used = 0;
            return;
        }
    }

    LV_LOG_ERROR("p is not a known buffer");
}

/**
 * Free all memory buffers
 */
void lv_mem_buf_free_all(void)
{
    for(uint8_t i = 0; i < LV_MEM_BUF_MAX_NUM; i++) {
        if(LV_GC_ROOT(lv_mem_buf[i]).p) {
            lv_mem_free(LV_GC_ROOT(lv_mem_buf[i]).p);
            LV_GC_ROOT(lv_mem_buf[i]).p = NULL;
            LV_GC_ROOT(lv_mem_buf[i]).used = 0;
            LV_GC_ROOT(lv_mem_buf[i]).size = 0;
        }
    }
}

#if LV_MEMCPY_MEMSET_STD == 0
/**
 * Same as `memcpy` but optimized for 4 byte operation.
 * @param dst pointer to the destination buffer
 * @param src pointer to the source buffer
 * @param len number of byte to copy
 */
void * LV_ATTRIBUTE_FAST_MEM lv_memcpy(void * dst, const void * src, size_t len)
{
    uint8_t * d8 = dst;
    const uint8_t * s8 = src;

    lv_uintptr_t d_align = (lv_uintptr_t)d8 & ALIGN_MASK;
    lv_uintptr_t s_align = (lv_uintptr_t)s8 & ALIGN_MASK;

    /*Byte copy for unaligned memories*/
    if(s_align != d_align) {
        while(len > 32) {
            REPEAT8(COPY8);
            REPEAT8(COPY8);
            REPEAT8(COPY8);
            REPEAT8(COPY8);
            len -= 32;
        }
        while(len) {
            COPY8
            len--;
        }
        return dst;
    }

    /*Make the memories aligned*/
    if(d_align) {
        d_align = ALIGN_MASK + 1 - d_align;
        while(d_align && len) {
            COPY8;
            d_align--;
            len--;
        }
    }

    uint32_t * d32 = (uint32_t *)d8;
    const uint32_t * s32 = (uint32_t *)s8;
    while(len > 32) {
        REPEAT8(COPY32)
        len -= 32;
    }

    while(len > 4) {
        COPY32;
        len -= 4;
    }

    d8 = (uint8_t *)d32;
    s8 = (const uint8_t *)s32;
    while(len) {
        COPY8
        len--;
    }

    return dst;
}

/**
 * Same as `memset` but optimized for 4 byte operation.
 * @param dst pointer to the destination buffer
 * @param v value to set [0..255]
 * @param len number of byte to set
 */
void LV_ATTRIBUTE_FAST_MEM lv_memset(void * dst, uint8_t v, size_t len)
{

    uint8_t * d8 = (uint8_t *)dst;

    uintptr_t d_align = (lv_uintptr_t) d8 & ALIGN_MASK;

    /*Make the address aligned*/
    if(d_align) {
        d_align = ALIGN_MASK + 1 - d_align;
        while(d_align && len) {
            SET8(v);
            len--;
            d_align--;
        }
    }

    uint32_t v32 = (uint32_t)v + ((uint32_t)v << 8) + ((uint32_t)v << 16) + ((uint32_t)v << 24);

    uint32_t * d32 = (uint32_t *)d8;

    while(len > 32) {
        REPEAT8(SET32(v32));
        len -= 32;
    }

    while(len > 4) {
        SET32(v32);
        len -= 4;
    }

    d8 = (uint8_t *)d32;
    while(len) {
        SET8(v);
        len--;
    }
}

/**
 * Same as `memset(dst, 0x00, len)` but optimized for 4 byte operation.
 * @param dst pointer to the destination buffer
 * @param len number of byte to set
 */
void LV_ATTRIBUTE_FAST_MEM lv_memset_00(void * dst, size_t len)
{
    uint8_t * d8 = (uint8_t *)dst;
    uintptr_t d_align = (lv_uintptr_t) d8 & ALIGN_MASK;

    /*Make the address aligned*/
    if(d_align) {
        d_align = ALIGN_MASK + 1 - d_align;
        while(d_align && len) {
            SET8(0);
            len--;
            d_align--;
        }
    }

    uint32_t * d32 = (uint32_t *)d8;
    while(len > 32) {
        REPEAT8(SET32(0));
        len -= 32;
    }

    while(len > 4) {
        SET32(0);
        len -= 4;
    }

    d8 = (uint8_t *)d32;
    while(len) {
        SET8(0);
        len--;
    }
}

/**
 * Same as `memset(dst, 0xFF, len)` but optimized for 4 byte operation.
 * @param dst pointer to the destination buffer
 * @param len number of byte to set
 */
void LV_ATTRIBUTE_FAST_MEM lv_memset_ff(void * dst, size_t len)
{
    uint8_t * d8 = (uint8_t *)dst;
    uintptr_t d_align = (lv_uintptr_t) d8 & ALIGN_MASK;

    /*Make the address aligned*/
    if(d_align) {
        d_align = ALIGN_MASK + 1 - d_align;
        while(d_align && len) {
            SET8(0xFF);
            len--;
            d_align--;
        }
    }

    uint32_t * d32 = (uint32_t *)d8;
    while(len > 32) {
        REPEAT8(SET32(0xFFFFFFFF));
        len -= 32;
    }

    while(len > 4) {
        SET32(0xFFFFFFFF);
        len -= 4;
    }

    d8 = (uint8_t *)d32;
    while(len) {
        SET8(0xFF);
        len--;
    }
}

#endif /*LV_MEMCPY_MEMSET_STD*/

/**********************
 *   STATIC FUNCTIONS
 **********************/

#if LV_MEM_CUSTOM == 0
static void lv_mem_walker(void * ptr, size_t size, int used, void * user)
{
    LV_UNUSED(ptr);

    lv_mem_monitor_t * mon_p = user;
    if(used) {
        mon_p->used_cnt++;
    }
    else {
        mon_p->free_cnt++;
        mon_p->free_size += size;
        if(size > mon_p->free_biggest_size)
            mon_p->free_biggest_size = size;
    }
}
#endif

/*=============================================================================
 * 新增：内存泄漏追踪功能实现（按调用地址分组统计 + 泄漏详情记录）
 *===========================================================================*/

#if LV_MEM_LEAK_TRACK_ENABLE

/**
 * @brief 获取调用者返回地址
 * @note 使用杰理SDK的rets方式获取上级调用函数地址
 * @return 调用者返回地址
 */
static uint32_t lv_mem_get_caller_address(void)
{
    uint32_t rets;
    __asm__ volatile("%0 = rets" : "=r"(rets));
    return rets;
}

/**
 * @brief 根据调用地址查找或创建槽位
 * @param caller_addr 调用者地址
 * @return 槽位指针，失败返回NULL
 */
static mem_track_slot_t* lv_mem_find_or_create_slot(uint32_t caller_addr)
{
    //第一步：查找是否已存在该调用地址的槽位
    for(int i = 0; i < MEM_TRACK_MAX_SLOTS; i++) {
        if(mem_track_table[i].is_active && mem_track_table[i].caller_addr == caller_addr) {
            return &mem_track_table[i];
        }
    }

    //第二步：未找到，寻找空闲槽位创建新的追踪项
    for(int i = 0; i < MEM_TRACK_MAX_SLOTS; i++) {
        if(!mem_track_table[i].is_active) {
            //清零并初始化新槽位
            lv_memset(&mem_track_table[i], 0, sizeof(mem_track_slot_t));
            mem_track_table[i].is_active = 1;
            mem_track_table[i].caller_addr = caller_addr;
            return &mem_track_table[i];
        }
    }

    //槽位已满
    slot_overflow_count++;
    return NULL;
}

/**
 * @brief 记录内存分配
 * @param size 分配的大小
 * @param caller 调用者地址
 */
static void lv_mem_track_alloc(uint32_t size, uint32_t caller)
{
    mem_track_slot_t* slot = lv_mem_find_or_create_slot(caller);
    if(slot) {
        slot->alloc_count++;
        slot->total_bytes += size;
    }
}

/**
 * @brief 记录内存释放
 * @param caller 调用者地址
 */
static void lv_mem_track_free(uint32_t caller)
{
    mem_track_slot_t* slot = lv_mem_find_or_create_slot(caller);
    if(slot) {
        slot->free_count++;
    }
}

/**
 * @brief 添加泄漏详情记录
 * @param ptr 分配的内存指针
 * @param size 分配的大小
 * @param caller 调用者地址
 */
static void lv_mem_add_leak_detail(void *ptr, uint32_t size, uint32_t caller)
{
    //查找空闲槽位
    for(int i = 0; i < LEAK_DETAIL_MAX_RECORDS; i++) {
        if(!leak_detail_table[i].is_active) {
            leak_detail_table[i].ptr = ptr;
            leak_detail_table[i].caller_addr = caller;
            leak_detail_table[i].size = size;
            leak_detail_table[i].is_active = 1;
            return;
        }
    }
    //槽位已满，覆盖最旧的记录（循环覆盖）
    static int detail_index = 0;
    leak_detail_table[detail_index].ptr = ptr;
    leak_detail_table[detail_index].caller_addr = caller;
    leak_detail_table[detail_index].size = size;
    leak_detail_table[detail_index].is_active = 1;
    detail_index = (detail_index + 1) % LEAK_DETAIL_MAX_RECORDS;
}

/**
 * @brief 移除泄漏详情记录（内存已释放）
 * @param ptr 要移除的内存指针
 */
static void lv_mem_remove_leak_detail(void *ptr)
{
    for(int i = 0; i < LEAK_DETAIL_MAX_RECORDS; i++) {
        if(leak_detail_table[i].is_active && leak_detail_table[i].ptr == ptr) {
            leak_detail_table[i].is_active = 0;
            return;
        }
    }
}

/**
 * @brief 打印内存泄漏检测报告（公共API）
 */
void lv_mem_leak_report(void)
{
    printf("\n");
    printf("=================================================================================\n");
    printf("                      LVGL 内存泄漏检测报告\n");
    printf("=================================================================================\n");
    printf("累计分配: %u 次, 累计释放: %u 次\n",
           (unsigned int)total_alloc_count, (unsigned int)total_free_count);
    if(slot_overflow_count > 0) {
        printf("[警告] 追踪槽位溢出: %u 次\n", (unsigned int)slot_overflow_count);
    }
    printf("---------------------------------------------------------------------------------\n");
    printf("%-14s %-12s %-12s %-12s %-14s\n", "调用地址", "未释放次数", "分配次数", "释放次数", "泄漏字节数");
    printf("---------------------------------------------------------------------------------\n");

    uint32_t total_leak_count = 0;
    uint32_t total_leak_bytes = 0;

    //按泄漏字节数降序排序（简单冒泡排序）
    int sorted_indices[MEM_TRACK_MAX_SLOTS];
    int sorted_count = 0;

    for(int i = 0; i < MEM_TRACK_MAX_SLOTS; i++) {
        if(mem_track_table[i].is_active) {
            sorted_indices[sorted_count++] = i;
        }
    }

    //冒泡排序
    for(int i = 0; i < sorted_count - 1; i++) {
        for(int j = 0; j < sorted_count - i - 1; j++) {
            int idx1 = sorted_indices[j];
            int idx2 = sorted_indices[j + 1];
            if(mem_track_table[idx1].leaked_bytes < mem_track_table[idx2].leaked_bytes) {
                int temp = sorted_indices[j];
                sorted_indices[j] = sorted_indices[j + 1];
                sorted_indices[j + 1] = temp;
            }
        }
    }

    //先计算泄漏统计
    for(int i = 0; i < sorted_count; i++) {
        mem_track_slot_t* slot = &mem_track_table[sorted_indices[i]];
        int32_t leak_count = (int32_t)slot->alloc_count - (int32_t)slot->free_count;

        if(leak_count > 0) {
            uint32_t avg_bytes = (slot->alloc_count > 0) ?
                (slot->total_bytes / slot->alloc_count) : 0;
            uint32_t leaked_bytes = avg_bytes * leak_count;
            slot->leaked_bytes = leaked_bytes;
        }
    }

    //打印泄漏详情
    for(int i = 0; i < sorted_count; i++) {
        mem_track_slot_t* slot = &mem_track_table[sorted_indices[i]];
        int32_t leak_count = (int32_t)slot->alloc_count - (int32_t)slot->free_count;

        if(leak_count > 0) {
            printf("0x%08x      %-12u %-12u %-12u %-14u\n",
                   (unsigned int)slot->caller_addr,
                   (unsigned int)leak_count,
                   (unsigned int)slot->alloc_count,
                   (unsigned int)slot->free_count,
                   (unsigned int)slot->leaked_bytes);

            total_leak_count += leak_count;
            total_leak_bytes += slot->leaked_bytes;
        }
    }

    printf("---------------------------------------------------------------------------------\n");
    if(total_leak_count > 0) {
        printf("[警告] 检测到内存泄漏！总计: %u 次未释放, 约 %u 字节 (%.2f KB)\n",
               (unsigned int)total_leak_count,
               (unsigned int)total_leak_bytes,
               total_leak_bytes / 1024.0);
        printf("\n提示：通过.map文件或反汇编文件搜索上述调用地址，可定位到具体函数\n");
    } else {
        printf("[正常] 未检测到内存泄漏（所有分配均已正确释放）\n");
    }

    //打印泄漏详情样本
    printf("---------------------------------------------------------------------------------\n");
    printf("未释放内存详情样本（最近 %u 个分配）:\n", LEAK_DETAIL_MAX_RECORDS);
    uint32_t detail_leak_count = 0;
    uint32_t detail_leak_bytes = 0;

    for(int i = 0; i < LEAK_DETAIL_MAX_RECORDS; i++) {
        if(leak_detail_table[i].is_active) {
            printf("  [ptr=0x%08x, size=%6u, caller=0x%08x]\n",
                   (uint32_t)(uintptr_t)leak_detail_table[i].ptr,
                   (unsigned int)leak_detail_table[i].size,
                   (unsigned int)leak_detail_table[i].caller_addr);
            detail_leak_count++;
            detail_leak_bytes += leak_detail_table[i].size;
        }
    }

    if(detail_leak_count > 0) {
        printf("  样本统计: %u 次未释放, %u 字节\n",
               (unsigned int)detail_leak_count, (unsigned int)detail_leak_bytes);
    } else {
        printf("  (无未释放记录或已全部释放)\n");
    }

    printf("=================================================================================\n");
    printf("\n");
}

/**
 * @brief 清空追踪表，重新开始统计（公共API）
 */
void lv_mem_track_clear(void)
{
    lv_memset(mem_track_table, 0, sizeof(mem_track_table));
    lv_memset(leak_detail_table, 0, sizeof(leak_detail_table));
    total_alloc_count = 0;
    total_free_count = 0;
    slot_overflow_count = 0;
    printf("[MEM_TRACK] 追踪表已清空，重新开始统计\n");
}

/**
 * @brief 打印追踪表详情（调试用）
 */
void lv_mem_track_dump_detail(void)
{
    printf("\n");
    printf("=================================================================================\n");
    printf("                    追踪表详细信息（全部槽位）\n");
    printf("=================================================================================\n");
    printf("%-14s %-12s %-12s %-12s %-14s %-10s\n",
           "调用地址", "分配次数", "释放次数", "未释放次数", "总分配字节", "平均大小");
    printf("---------------------------------------------------------------------------------\n");

    for(int i = 0; i < MEM_TRACK_MAX_SLOTS; i++) {
        if(mem_track_table[i].is_active) {
            int32_t leak_count = (int32_t)mem_track_table[i].alloc_count -
                                 (int32_t)mem_track_table[i].free_count;
            uint32_t avg_bytes = (mem_track_table[i].alloc_count > 0) ?
                (mem_track_table[i].total_bytes / mem_track_table[i].alloc_count) : 0;

            printf("0x%08x      %-12u %-12u %-12d %-14u %-10u\n",
                   (unsigned int)mem_track_table[i].caller_addr,
                   (unsigned int)mem_track_table[i].alloc_count,
                   (unsigned int)mem_track_table[i].free_count,
                   (int)leak_count,
                   (unsigned int)mem_track_table[i].total_bytes,
                   (unsigned int)avg_bytes);
        }
    }
    printf("=================================================================================\n");
    printf("\n");
}

#endif /* LV_MEM_LEAK_TRACK_ENABLE */
