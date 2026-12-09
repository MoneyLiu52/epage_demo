
#include "system/includes.h"
#include "source_node.h"
#include "app_config.h"
#include "reference_time.h"
#include "ai_rx_player.h"
#include "generic/circular_buf.h"
/* #include "rcsp_translator.h" */


#if  TCFG_AI_RX_NODE_ENABLE

struct ai_rx_file_handle {
    void *file;
    void *bt_addr;
    u8 start;
    u8 source;
    u8 reference;
    struct stream_node *node;
    u32 play_latency; //us
    struct ai_rx_player_param param;
    const struct stream_file_ops *file_ops;
    u16 wake_timer; //新增：20ms限速定时器
};

extern const int OPUS_SRINDEX; //选择opus解码文件的帧大小，0代表一帧40字节，1代表一帧80字节，2代表一帧160字节

//新增：流式播放模式，cbuf + length-prefix framing
struct ai_rx_stream {
    cbuffer_t cbuf;
    u8 *buf;
    u32 buf_size;
    volatile u16 pending_frame_size; //状态机：0=等header, >0=等data
    volatile u8 eos;                  //流结束标志
    volatile u8 drained;              //新增：eos 且 cbuf 已被 source 读空
};
static struct ai_rx_stream *g_rx_stream = NULL;
static struct stream_node *g_rx_stream_node = NULL;

//新增：流式播放 API
int ai_rx_stream_init(u32 buf_size)
{
    if (g_rx_stream) {
        return -1;
    }
    //新增：struct也从PSRAM分配，节省SRAM
    g_rx_stream = malloc_psram(sizeof(struct ai_rx_stream));
    if (!g_rx_stream) {
        return -2;
    }
    memset(g_rx_stream, 0, sizeof(struct ai_rx_stream));
    g_rx_stream->buf = malloc_psram(buf_size);
    if (!g_rx_stream->buf) {
        free_psram(g_rx_stream);
        g_rx_stream = NULL;
        return -3;
    }
    g_rx_stream->buf_size = buf_size;
    g_rx_stream->pending_frame_size = 0;
    g_rx_stream->eos = 0;
    g_rx_stream->drained = 0;
    cbuf_init(&g_rx_stream->cbuf, g_rx_stream->buf, buf_size);
    return 0;
}

//新增：cbuf 是否已排干（eos 且数据被 source 读空），供 playback_task 决定何时关 player
bool ai_rx_stream_is_drained(void)
{
    if (!g_rx_stream) {
        return 0;
    }
    return g_rx_stream->drained;
}

int ai_rx_stream_write(const u8 *data, u16 len)
{
    if (!g_rx_stream) {
        return -1;
    }
    u16 header = len;
    if (!cbuf_is_write_able(&g_rx_stream->cbuf, 2 + len)) {
        return -2; //cbuf满
    }
    cbuf_write(&g_rx_stream->cbuf, &header, 2);
    cbuf_write(&g_rx_stream->cbuf, (void *)data, len);
    //数据驱动唤醒：只在 NO_DATA 状态时唤醒，避免竞态
    if (g_rx_stream_node && (g_rx_stream_node->state & NODE_STA_SOURCE_NO_DATA)) {
        jlstream_wakeup_thread(NULL, g_rx_stream_node, NULL);
    }
    return 0;
}

void ai_rx_stream_signal_eos(void)
{
    if (!g_rx_stream) {
        return;
    }
    g_rx_stream->eos = 1;
    if (g_rx_stream_node && (g_rx_stream_node->state & NODE_STA_SOURCE_NO_DATA)) {
        jlstream_wakeup_thread(NULL, g_rx_stream_node, NULL);
    }
}

void ai_rx_stream_deinit(void)
{
    if (!g_rx_stream) {
        return;
    }
    g_rx_stream_node = NULL;
    if (g_rx_stream->buf) {
        free_psram(g_rx_stream->buf);
    }
    free_psram(g_rx_stream);
    g_rx_stream = NULL;
}

//新增：RAM buffer播放，voice assistant 和 loopback demo 共用
struct opus_ram_buf {
    u8 *buf;
    u32 size;
    u32 offset;
};
static struct opus_ram_buf *g_opus_ram_buf = NULL;
void ai_rx_set_ram_buf(struct opus_ram_buf *buf)
{
    g_opus_ram_buf = buf;
}

static int ai_fseek(void *_hdl, u32 fpos)
{
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)_hdl;

    if (!hdl->file) {
        return -1;
    }
    return hdl->file_ops->seek(hdl->file, fpos, SEEK_SET);
}

static int ai_fread(void *_hdl, u8 *data, int size)
{
    u32 rets_addr;
    __asm__ volatile("%0 = rets ;" : "=r"(rets_addr));
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)_hdl;

    if (!hdl->file) {
        return 0;
    }
    return hdl->file_ops->read(hdl->file, data, size);
}
static int ai_ioc_get_fmt(struct ai_rx_file_handle *hdl, struct stream_fmt *fmt)
{
    return hdl->file_ops->get_fmt(hdl->file, fmt);
}


static void ai_ioc_set_file(struct ai_rx_file_handle *hdl, struct stream_file_info *info)
{
    hdl->file = info->file;
    hdl->file_ops = info->ops;
}


extern u32 bt_audio_conn_clock_time(void *addr);

//新增：帧就绪标志，定时器每20ms置1，get_frame消费后清0
static volatile u8 g_ram_frame_ready = 0;

//新增：定时唤醒回调，限速每20ms产一帧
static void opus_ram_wake_jlstream(void *_hdl)
{
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)_hdl;
    //新增：hdl->start 为 0 说明已停止，不能再唤醒，否则会导致 audio_common_power 引用泄漏
    if (hdl && hdl->start && hdl->node && (hdl->node->state & NODE_STA_SOURCE_NO_DATA)) {
        g_ram_frame_ready = 1;
        jlstream_wakeup_thread(NULL, hdl->node, NULL);
    }
}

unsigned char test_data[40] = {
	0x4B, 0x41, 0x1E, 0x0B, 0xE4, 0xC1, 0x22, 0x23, 0x61, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

static enum stream_node_state ai_rx_get_frame(void *file, struct stream_frame **pframe)
{
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)file;
    struct stream_frame *frame;
    u8 fram_len = 0;

    switch (OPUS_SRINDEX) {
    case  FRAME_LEN_40:
        fram_len = 40;
        break;
    case  FRAME_LEN_80:
        fram_len = 80;
        break;
    case  FRAME_LEN_160:
        fram_len = 160;
        break;
    default:
        break;
    }

    frame = jlstream_get_frame(hdl->node->oport, fram_len);
    if (frame == NULL) {
        *pframe = NULL;
        return NODE_STA_RUN;
    }

    //新增：流式播放模式，从cbuf读取length-prefix帧
    if (g_rx_stream) {
        if (g_rx_stream->pending_frame_size == 0) {
            //读帧头（2字节）
            if (cbuf_get_data_len(&g_rx_stream->cbuf) < 2) {
                //数据不足，等待唤醒；若 eos 且无数据则流结束
                jlstream_free_frame(frame);
                *pframe = NULL;
                if (g_rx_stream->eos && cbuf_get_data_len(&g_rx_stream->cbuf) == 0) {
                    //新增：标记已排干，playback_task 据此关 player
                    g_rx_stream->drained = 1;
                    return NODE_STA_RUN | NODE_STA_SOURCE_NO_DATA;
                }
                return NODE_STA_RUN | NODE_STA_SOURCE_NO_DATA;
            }
            u16 hdr;
            cbuf_read(&g_rx_stream->cbuf, &hdr, 2);
            g_rx_stream->pending_frame_size = hdr;
        }

        //等待帧数据到齐
        if (cbuf_get_data_len(&g_rx_stream->cbuf) < g_rx_stream->pending_frame_size) {
            jlstream_free_frame(frame);
            *pframe = NULL;
            return NODE_STA_RUN | NODE_STA_SOURCE_NO_DATA;
        }

        u16 flen = g_rx_stream->pending_frame_size;
        if (flen > fram_len) {
            flen = fram_len; //clamp到帧缓冲区大小
        }
        cbuf_read(&g_rx_stream->cbuf, frame->data, flen);
        g_rx_stream->pending_frame_size = 0;
        frame->len = flen;
        *pframe = frame;
        return NODE_STA_RUN;
    }

    if (g_opus_ram_buf && g_opus_ram_buf->buf) {
        //新增：限速检查，定时器未触发时不产帧，返回NO_DATA让框架等待唤醒
        if (!g_ram_frame_ready) {
            jlstream_free_frame(frame);
            *pframe = NULL;
            return NODE_STA_RUN | NODE_STA_SOURCE_NO_DATA;
        }
        g_ram_frame_ready = 0;

        if (g_opus_ram_buf->offset + fram_len <= g_opus_ram_buf->size) {
            memcpy(frame->data, g_opus_ram_buf->buf + g_opus_ram_buf->offset, fram_len);
            g_opus_ram_buf->offset += fram_len;
            frame->len = fram_len;
            *pframe = frame;
            return NODE_STA_RUN;
        } else {
            //新增：RAM数据全部读完，通知框架流结束
            jlstream_free_frame(frame);
            *pframe = NULL;
            return NODE_STA_RUN | NODE_STA_SOURCE_NO_DATA;
        }
    } else
    if (hdl->file) {
        int rlen = fread(frame->data, fram_len, 1, hdl->file);
        frame->len = rlen;
        *pframe = frame;
        return NODE_STA_RUN;
    } else {
        jlstream_free_frame(frame);
        *pframe = NULL;
        return NODE_STA_RUN | NODE_STA_SOURCE_NO_DATA;
    }

}

static void *ai_rx_file_init(void *priv, struct stream_node *node)
{
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)zalloc(sizeof(struct ai_rx_file_handle));

    hdl->node = node;
    node->type |= NODE_TYPE_FLOW_CTRL;//NODE_TYPE_IRQ;
    g_rx_stream_node = node; //保存node指针用于流式唤醒
    return hdl;
}




static int ai_rx_file_set_bt_addr(struct ai_rx_file_handle *hdl, void *bt_addr)
{
    hdl->bt_addr = (void *)bt_addr;

    return 0;
}
static void ai_rx_tick_handler(void *priv, u8 source)
{
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)priv;

    if (hdl->start && (hdl->node->state & NODE_STA_SOURCE_NO_DATA)) {
        jlstream_wakeup_thread(NULL, hdl->node, NULL);
    }
}

static int ai_rx_file_get_fmt(struct ai_rx_file_handle *hdl, struct stream_fmt *fmt)
{
#if 0
    fmt->coding_type = AUDIO_CODING_OPUS;
    fmt->sample_rate = 16000;
    fmt->channel_mode = AUDIO_CH_MIX;
#else

    extern const int CONFIG_OGG_OPUS_DEC_SUPPORT;

#if TCFG_DEC_OGG_OPUS_ENABLE
    if (CONFIG_OGG_OPUS_DEC_SUPPORT) {
        fmt->sample_rate = 48000;
    }
    return hdl->file_ops->get_fmt(hdl->file, fmt);
#else
    fmt->coding_type = hdl->param.coding_type;
    fmt->sample_rate = hdl->param.sample_rate;
    fmt->channel_mode = hdl->param.channel_mode;
    fmt->frame_dms = hdl->param.frame_dms;
    fmt->bit_rate = hdl->param.bit_rate;
    printf("%s  0x%x, %d, %d, %d, %d\n", __FUNCTION__, fmt->coding_type, fmt->sample_rate, fmt->channel_mode, fmt->frame_dms, fmt->bit_rate);
#endif
#endif
    return 0;
}

static int ai_rx_file_start(struct ai_rx_file_handle *hdl)
{
    if (hdl->start) {
        return 0;
    }

    hdl->start = 1;
    //新增：RAM buffer模式注册20ms定时器限速
    if (g_opus_ram_buf && g_opus_ram_buf->buf) {
        g_ram_frame_ready = 1; //首帧立即可用
        hdl->wake_timer = sys_hi_timer_add((void *)hdl, opus_ram_wake_jlstream, 20);
    }
    return 0;
}

static int ai_rx_file_stop(struct ai_rx_file_handle *hdl)
{
    if (!hdl->start) {
        return 0;
    }
    //新增：先删定时器再置 start=0，防止回调在 start=0 后仍触发 wakeup 导致 power 引用泄漏
    if (hdl->wake_timer) {
        sys_hi_timer_del(hdl->wake_timer);
        hdl->wake_timer = 0;
    }
    g_ram_frame_ready = 0;

    hdl->start = 0;
    g_rx_stream_node = NULL;
    if (hdl->reference) {
        audio_reference_clock_exit(hdl->reference);
    }
    return 0;
}

static int ai_rx_file_ioctl(void *file, int cmd, int arg)
{
    int err = 0;
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)file;

    switch (cmd) {
    case NODE_IOC_SET_BTADDR:
        ai_rx_file_set_bt_addr(hdl, (void *)arg);
        break;
    case NODE_IOC_SET_FMT:
        memcpy(&hdl->param, (struct ai_rx_player_param *)arg, sizeof(struct ai_rx_player_param));
        break;
    case NODE_IOC_GET_FMT:
        ai_rx_file_get_fmt(hdl, (struct stream_fmt *)arg);
        break;
    case NODE_IOC_SET_FILE:
        ai_ioc_set_file(hdl, (struct stream_file_info *)arg);
        break;
    case NODE_IOC_START:
        ai_rx_file_start(hdl);
        break;
    case NODE_IOC_SET_PARAM:
        hdl->source = (u8)arg;
        break;
    case NODE_IOC_SUSPEND:
    case NODE_IOC_STOP:
        ai_rx_file_stop(hdl);
        break;
    }

    return 0;
}

static void ai_rx_file_release(void *file)
{
    struct ai_rx_file_handle *hdl = (struct ai_rx_file_handle *)file;

    g_rx_stream_node = NULL;
    free(hdl);
}

REGISTER_SOURCE_NODE_PLUG(AI_RX_file_plug) = {
    .uuid       = NODE_UUID_AI_RX,
    .init       = ai_rx_file_init,
#if TCFG_DEC_OGG_OPUS_ENABLE
    .read       = ai_fread,
    .seek       = ai_fseek,
#else
    .get_frame  = ai_rx_get_frame,
#endif
    .ioctl      = ai_rx_file_ioctl,
    .release    = ai_rx_file_release,
};


#endif /*TCFG_AI_RX_NODE_ENABLE*/
