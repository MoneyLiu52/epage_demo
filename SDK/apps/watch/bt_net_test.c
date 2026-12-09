#include "asm/includes.h"
#include "asm/wdt.h"
#include "asm/debug.h"
#include "asm/efuse.h"
#include "system/task.h"
// #include "timer.h"
#include "asm/power_interface.h"
#include "app_config.h"
#include "sock_api/sock_api.h"

#if 0

#define TCP_SERVER_IP      "45.79.112.203"
#define TCP_SERVER_PORT    4242

void tcpecho_client_example(void)
{
    int sock;
    struct sockaddr_in server_addr;
    int ret;
    char send_data[] = "lwIP 2.1.3 TCP Test OK!!\r\n";
    char recv_buf[128];

    // ========== 1. 创建Socket ==========
    sock = lwip_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Socket 创建失败\r\n");
        return;
    }

    // ========== 2. 设置服务器地址 ==========
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(TCP_SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(TCP_SERVER_IP);

    // ========== 3. 连接公网 TCP 服务器 ==========
    ret = lwip_connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        printf("TCP 连接服务器失败\r\n");
        lwip_close(sock);
        return;
    }
    printf("✅ lwIP 2.1.3 TCP 连接公网成功！\r\n");

    // ========== 4. 发送数据 ==========
    ret = lwip_send(sock, send_data, strlen(send_data), 0);
    if (ret > 0) {
        printf("已发送: %s\r\n", send_data);
    }

    // ========== 5. 接收服务器返回数据 ==========
    ret = lwip_recv(sock, recv_buf, sizeof(recv_buf)-1, 0);
    if (ret > 0) {
        recv_buf[ret] = '\0';
        printf("📡 收到回声: %s\r\n", recv_buf);
    }

    // ========== 6. 关闭连接 ==========
    lwip_close(sock);
    printf("🔌 连接关闭\r\n");
}

#if 1
#include "websocket_api.h"
#include "os/os_compat.h"
#ifdef WEBSOCKET_MEMHEAP_DEBUG
#include "mem_leak_test.h"
#endif


/* void websockets_sleep(ms) */
/* { */
/*     os_time_dly(ms/10); */
/* } */

/**** websoket "ws://"  websokets "wss://"  *****/
#define OBJ_URL 	"wss://ws.postman-echo.com/raw"//"wss://echo.websocket.org"
// #define OBJ_URL 	"ws://123.207.136.134:9010/ajaxchattest" //远程服务器测试
// #define OBJ_URL 	"ws://121.40.165.18:8800"
// #define OBJ_URL     "wss://spark-api.xf-yun.com/v3.1/chat"//"ws://www.example.com/socketserver"
// #define OBJ_URL 	"wss://localhost:8888"                  //本地服务器测试


extern int task_kill(const char *name);
//extern void websockets_sleep(int ms);

static void websockets_callback(u8 *buf, u32 len, u8 type)
{
    printf("wbs recv msg : %s\n", buf);

}

/*******************************************************************************
*   Websocket Client api
*******************************************************************************/
static void websockets_client_reg(struct websocket_struct *websockets_info, char mode)
{
    memset(websockets_info, 0, sizeof(struct websocket_struct));
    websockets_info->_init           = websockets_client_socket_init;
    websockets_info->_exit           = websockets_client_socket_exit;
    websockets_info->_handshack      = webcockets_client_socket_handshack;
    websockets_info->_send           = websockets_client_socket_send;
    websockets_info->_recv_thread    = websockets_client_socket_recv_thread;
    websockets_info->_heart_thread   = websockets_client_socket_heart_thread;
    websockets_info->_recv_cb        = websockets_callback;
    websockets_info->_recv           = NULL;

    websockets_info->websocket_mode  = mode;

#if 0
    //应用层指定申请接收内存大小（申请即可，不用释放，内部会释放），默认不使用
    websockets_info->recv_buf_size	 = 30 * 1024;
    websockets_info->recv_buf		 = malloc(websockets_info->recv_buf_size);
#endif
}

static int websockets_client_init(struct websocket_struct *websockets_info, u8 *url, const char *origin_str, const char *user_agent_str)
{
    websockets_info->ip_or_url = url;
    websockets_info->origin_str = origin_str;
    websockets_info->user_agent_str = user_agent_str;
    websockets_info->recv_time_out = 1000;

    //应用层和库的版本检测，结构体不一样则返回出错
    int err = websockets_struct_check(sizeof(struct websocket_struct));
    if (err == FALSE) {
        return err;
    }
    return websockets_info->_init(websockets_info);
}

static int websockets_client_handshack(struct websocket_struct *websockets_info)
{
    return websockets_info->_handshack(websockets_info);
}

static int websockets_client_send(struct websocket_struct *websockets_info, u8 *buf, int len, char type)
{
    //SSL加密时一次发送数据不能超过16K，用户需要自己分包
    return websockets_info->_send(websockets_info, buf, len, type);
}

static void websockets_client_exit(struct websocket_struct *websockets_info)
{
    websockets_info->_exit(websockets_info);
}

static void task_kill_callback(char *buf)
{
    printf("[msg]>>>>>>>>>>>*buf=%s", buf);
    /* printf("[msg]>>>>>>>>>>>*buf=%x", *buf); */
    printf("\n [ERROR] %s -[yuyu] %d\n", __FUNCTION__, __LINE__);
    task_kill(buf);
    /* close_flag=1; */
    /* wait_download_kill=0; */
    /* download_kill_flag=1; */
}
/*******************************************************************************
*   Websocket Client.c
*   Just one example for test
*******************************************************************************/
static void websockets_client_main_thread(void *priv)
{
    int err;
    char mode = WEBSOCKET_MODE;
#ifdef WIN32
    void *heart_thread_hdl = NULL;
    void *recv_thread_hdl = NULL;
#endif
    u8 url[256] = OBJ_URL;
    const char *input_str = "Test websocket jieli\r\n";
    const char *origin_str = "https://www.websocket.org";
    extern struct netif *netif_default;printf("-------------------%s %d", __func__, __LINE__);
    while (!netif_default || netif_default->ip_addr.addr == 0 || netif_default->ip_addr.addr == 0x100A8C0) {
        os_time_dly(100);
        printf("ip addr is any, delay...");
    }
    printf("test ip addr");
    // 打印ip_addr_t
    printf("ip addr is %x, %s\n", netif_default->ip_addr.addr, ip4addr_ntoa(&(netif_default->ip_addr)));
    printf(" . ----------------- Client Websocket ------------------\r\n");

#ifdef WIN32
    printf(" . Please input the mode for websocket : 1 . websocket , 2 . websockets (ssl)\r\n");
    scanf("%d", &mode);
    if (mode == 2) {
        mode = WEBSOCKETS_MODE;
        printf(" . Please input the URL , for example: wss://localhost:8888\r\n");
    } else {
        mode = WEBSOCKETS_MODE;
        printf(" . Please input the URL , for example: ws://localhost:8888\r\n");
    }

    scanf("%d", &url);
#endif

    /* 0 . malloc buffer */
    struct websocket_struct *websockets_info = malloc(sizeof(struct websocket_struct));
    if (!websockets_info) {
        r_printf("malloc websockets_info error!!!\r\n");
        return;
    }
    printf("111111111111111111111\n");
    /* 1 . register */
    websockets_client_reg(websockets_info, mode);
    printf("222222222222222222\n");
    /* 2 . init */
    err = websockets_client_init(websockets_info, url, origin_str, NULL);
    if (FALSE == err) {
        printf("  . ! Cilent websocket init error !!!\r\n");
        goto exit_ws;
    }
    printf("333333333333333333\n");
    /* 3 . hanshack */
    err = websockets_client_handshack(websockets_info);
    if (FALSE == err) {
        r_printf("  . ! Handshake error !!!\r\n");
        goto exit_ws;
    }
    g_printf(" . Handshake success \r\n");

    /* 4 . CreateThread */
#ifdef WIN32
    heart_thread_hdl = CreateThread(NULL, 0, websockets_info->_heart_thread, websockets_info, 0, &websockets_info->ping_thread_id);
    recv_thread_hdl = CreateThread(NULL, 0, websockets_info->_recv_thread,  websockets_info, 0, &websockets_info->ping_thread_id);
#else
    /* thread_fork("websocket_client_heart", 19, 512, 0, */
    /* &websockets_info->ping_thread_id, */
    /* websockets_info->_heart_thread, */
    /* websockets_info); */
    /* thread_fork("websocket_client_recv", 18, 512, 0, */
    /* &websockets_info->recv_thread_id, */
    /* websockets_info->_recv_thread, */
    /* websockets_info); */
    /* int err=0; */
    err = os_task_create(websockets_info->_heart_thread,
                         websockets_info,
                         19,
                         512,
                         0,
                         "websocket_client_heart");
    if (err == 0) {
        websockets_info->ping_thread_id = 1;
    } else {

        websockets_info->ping_thread_id = 0;
    }
    err = os_task_create(websockets_info->_recv_thread,
                         websockets_info,
                         18,
                         512,
                         0,
                         "websocket_client_recv");
    if (err == 0) {
        websockets_info->recv_thread_id = 1;
    } else {

        websockets_info->recv_thread_id = 0;
    }
#endif
    /* websockets_sleep(1000); */
    g_printf("succ ,to send data>>>>>>>>>>>>>>>>>>>\n");
    /* 5 . recv or send data */
    while (1) {
        err = websockets_client_send(websockets_info, (u8 *)input_str, strlen(input_str), WCT_TXTDATA);
        if (FALSE == err) {
            printf("  . ! send err !!!\r\n");
            goto exit_ws;
        }
        printf("  . Send massage : %s \r\n", input_str);
        /* websockets_sleep(3000); */
#ifdef WIN32
        printf(" . Please input the send massage\r\n");
        memset(input_str, 0, sizeof(input_str));
        scanf("%s", input_str);
#endif
        os_time_dly(300);
    }

exit_ws:
    /* 6 . exit */
#ifdef WIN32
    if (heart_thread_hdl) {
        TerminateThread(heart_thread_hdl, 0);
    }
    if (recv_thread_hdl) {
        TerminateThread(recv_thread_hdl, 0);
    }
#else
    if (websockets_info->ping_thread_id) {

        websockets_info->ping_kill_flag = 1;
        /* thread_kill(&websockets_info->ping_thread_id, KILL_REQ); */
    }
    if (websockets_info->ping_thread_id) {

        websockets_info->recv_kill_flag = 1;
        /* thread_kill(&websockets_info->recv_thread_id, KILL_REQ); */
    }
#endif
    while (websockets_info->recv_kill_flag || websockets_info->ping_kill_flag) {
        os_time_dly(10);
    }
    websockets_client_exit(websockets_info);
    free(websockets_info);
    printf("\n [ERROR] %s -[yuyu] %d\n", __FUNCTION__, __LINE__);
    int msg[5];
    msg[0] = task_kill_callback;
    msg[1] = 1;
    msg[2] = (int)os_current_task();
    /* msg[3]=(int)websockets_info; */
    err = os_taskq_post_type("app_core", Q_CALLBACK, 3, msg);


    os_time_dly(-1);
}
#if 1
void websocket_client_thread_create(void)
{
    r_printf("%s>>>>>>>>>>>>>>>>>>>>\n",__func__);
    /* thread_fork("websockets_client_main", 15, 512 * 3, 0, 0, websockets_client_main_thread, NULL); */
    os_task_create(websockets_client_main_thread,
                   NULL,
                   15,
                   512 * 13,
                   0,
                   "websockets_client_main");

}
#endif


#endif

#if 0
/*
简单websocket实现
*/
/**
 * @file lwip_http_ws_test.c
 * @brief lwIP 2.1.3 下先后测试 HTTP GET 和 WebSocket 客户端
 *
 * 依赖：lwIP 已初始化，网络接口已 up，sys_check_timeouts() 在主循环定期调用。
 * 测试流程：
 *   1. 连接 httpbin.org:80 发送 GET /get，打印响应。
 *   2. 等待 HTTP 完成后，连接 echo.websocket.org:80 进行 WebSocket 握手，发送 "Hello lwIP!"，并打印回显。
 */
/* 若 lwip 未定义 TCP_WRITE_FLAG_COPY，则手动定义 */
#ifndef TCP_WRITE_FLAG_COPY
#define TCP_WRITE_FLAG_COPY 1
#endif
/* ---------------------------- HTTP 测试部分 ---------------------------- */
typedef enum {
    HTTP_STATE_IDLE,
    HTTP_STATE_CONNECTING,
    HTTP_STATE_SENDING,
    HTTP_STATE_RECEIVING,
    HTTP_STATE_CLOSED
} http_state_t;

static struct {
    struct tcp_pcb *pcb;
    http_state_t state;
    char response[1024];
    u16_t recv_len;
} http_ctx;

static void http_close(void)
{
    if (http_ctx.pcb) {
        tcp_arg(http_ctx.pcb, NULL);
        tcp_recv(http_ctx.pcb, NULL);
        tcp_err(http_ctx.pcb, NULL);
        tcp_close(http_ctx.pcb);
        http_ctx.pcb = NULL;
    }
    http_ctx.state = HTTP_STATE_CLOSED;
}

static void http_err(void *arg, err_t err)
{
    printf("[HTTP] Error: %d\n", err);
    http_close();
}

static err_t http_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
    if (err != ERR_OK || p == NULL) {
        /* 连接关闭或出错 */
        printf("[HTTP] Connection closed\n");
        http_close();
        if (p) pbuf_free(p);
        return ERR_OK;
    }

    /* 将数据拷贝到 response 缓冲区 */
    u16_t copy_len = p->tot_len;
    if (http_ctx.recv_len + copy_len < sizeof(http_ctx.response)) {
        pbuf_copy_partial(p, http_ctx.response + http_ctx.recv_len, copy_len, 0);
        http_ctx.recv_len += copy_len;
        http_ctx.response[http_ctx.recv_len] = '\0';
    } else {
        printf("[HTTP] Response truncated\n");
    }

    tcp_recved(tpcb, p->tot_len);
    pbuf_free(p);
    return ERR_OK;
}

static err_t http_sent(void *arg, struct tcp_pcb *tpcb, u16_t len)
{
    /* 发送完成，进入接收状态 */
    http_ctx.state = HTTP_STATE_RECEIVING;
    return ERR_OK;
}

static err_t http_connected(void *arg, struct tcp_pcb *tpcb, err_t err)
{
    if (err != ERR_OK) {
        printf("[HTTP] Connect failed: %d\n", err);
        http_close();
        return err;
    }

    /* 构造 HTTP GET 请求 */
    const char *request =
        "GET /get HTTP/1.1\r\n"
        "Host: httpbin.org\r\n"
        "Connection: close\r\n"
        "User-Agent: lwIP-http-test\r\n"
        "\r\n";
    u16_t req_len = strlen(request);

    err = tcp_write(tpcb, request, req_len, TCP_WRITE_FLAG_COPY);
    if (err != ERR_OK) {
        printf("[HTTP] tcp_write failed: %d\n", err);
        http_close();
        return err;
    }
    err = tcp_output(tpcb);
    if (err != ERR_OK) {
        printf("[HTTP] tcp_output failed: %d\n", err);
        http_close();
        return err;
    }

    http_ctx.state = HTTP_STATE_SENDING;
    return ERR_OK;
}

/**
 * @brief 启动 HTTP GET 测试
 * @param server_ip  HTTP 服务器 IP (例如 httpbin.org 的 IP)
 * @param port       端口 (通常 80)
 */
void http_test_start(const ip_addr_t *server_ip, u16_t port)
{
    if (http_ctx.state != HTTP_STATE_IDLE && http_ctx.state != HTTP_STATE_CLOSED) {
        printf("[HTTP] Test already running\n");
        return;
    }

    /* 重置上下文 */
    http_ctx.pcb = tcp_new();
    if (!http_ctx.pcb) {
        printf("[HTTP] tcp_new failed\n");
        return;
    }
    http_ctx.state = HTTP_STATE_CONNECTING;
    http_ctx.recv_len = 0;
    memset(http_ctx.response, 0, sizeof(http_ctx.response));

    tcp_arg(http_ctx.pcb, &http_ctx);
    tcp_recv(http_ctx.pcb, http_recv);
    tcp_sent(http_ctx.pcb, http_sent);
    tcp_err(http_ctx.pcb, http_err);
    tcp_connect(http_ctx.pcb, server_ip, port, http_connected);
}

/**
 * @brief 检查 HTTP 测试是否完成（供外部轮询，或内部自动处理）
 * @return 1 表示完成，0 表示仍在进行
 */
int http_test_is_done(void)
{
    return (http_ctx.state == HTTP_STATE_CLOSED) ? 1 : 0;
}

/**
 * @brief 打印 HTTP 收到的响应（应在测试完成后调用）
 */
void http_test_print_response(void)
{
    if (http_ctx.state == HTTP_STATE_CLOSED && http_ctx.recv_len > 0) {
        printf("\n========== HTTP Response ==========\n%s\n====================================\n",
               http_ctx.response);
    } else {
        printf("[HTTP] No response or test not completed\n");
    }
}

/* ---------------------------- WebSocket 测试部分 ---------------------------- */
#define WS_OPCODE_CONTINUATION 0x00
#define WS_OPCODE_TEXT         0x81
#define WS_OPCODE_CLOSE        0x88

typedef enum {
    WS_STATE_IDLE,
    WS_STATE_CONNECTING,
    WS_STATE_HANDSHAKE_SEND,
    WS_STATE_HANDSHAKE_RECV,
    WS_STATE_ESTABLISHED,
    WS_STATE_CLOSED
} ws_state_t;

static struct {
    struct tcp_pcb *pcb;
    ws_state_t state;
    char handshake_buf[512];
    u16_t handshake_len;
} ws_ctx;

static void ws_close(void)
{
    if (ws_ctx.pcb) {
        tcp_arg(ws_ctx.pcb, NULL);
        tcp_recv(ws_ctx.pcb, NULL);
        tcp_err(ws_ctx.pcb, NULL);
        tcp_close(ws_ctx.pcb);
        ws_ctx.pcb = NULL;
    }
    ws_ctx.state = WS_STATE_CLOSED;
}

static void ws_err(void *arg, err_t err)
{
    printf("[WebSocket] Error: %d\n", err);
    ws_close();
}

/* 生成定长的 WebSocket Key (Base64 编码的 16 字节随机数，这里用固定测试串) */
static void ws_gen_key(char *dst, size_t dst_len)
{
    /* "dGhlIHNhbXBsZSBub25jZQ==" 是 "the sample nonce" 的 base64 */
    const char *fixed_key = "dGhlIHNhbXBsZSBub25jZQ==";
    snprintf(dst, dst_len, "%s", fixed_key);
}

/* 发送 WebSocket 握手请求 */
static void ws_send_handshake(const char *host, const char *path, const char *origin)
{
    char key[32] = {0};
    ws_gen_key(key, sizeof(key));
    char req[512];
    int len = snprintf(req, sizeof(req),
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Key: %s\r\n"
        "Sec-WebSocket-Version: 13\r\n"
        "Origin: %s\r\n"
        "\r\n", path, host, key, origin);
    tcp_write(ws_ctx.pcb, req, len, TCP_WRITE_FLAG_COPY);
    tcp_output(ws_ctx.pcb);
}

/* 发送 WebSocket 文本帧（带掩码） */
static err_t ws_send_text(const char *payload, u16_t len)
{
    if (ws_ctx.state != WS_STATE_ESTABLISHED) return ERR_CONN;

    uint8_t header[14];
    int header_len = 2;
    header[0] = WS_OPCODE_TEXT;   // FIN=1, opcode=0x1
    header[1] = 0x80;             // MASK=1

    if (len <= 125) {
        header[1] |= (uint8_t)len;
    } else if (len <= 65535) {
        header[1] |= 126;
        header[2] = (len >> 8) & 0xFF;
        header[3] = len & 0xFF;
        header_len = 4;
    } else {
        return ERR_VAL;
    }

    /* 掩码 key（实际应该随机，这里固定用于测试） */
    uint8_t mask[4] = {0x12, 0x34, 0x56, 0x78};
    memcpy(&header[header_len], mask, 4);
    header_len += 4;

    err_t err = tcp_write(ws_ctx.pcb, header, header_len, TCP_WRITE_FLAG_COPY);
    if (err != ERR_OK) return err;

    /* 对 payload 异或掩码 */
    uint8_t *masked = (uint8_t*)malloc(len);
    if (!masked) return ERR_MEM;
    for (u16_t i = 0; i < len; i++) {
        masked[i] = payload[i] ^ mask[i % 4];
    }
    err = tcp_write(ws_ctx.pcb, masked, len, TCP_WRITE_FLAG_COPY);
    free(masked);
    if (err == ERR_OK) err = tcp_output(ws_ctx.pcb);
    return err;
}

static err_t ws_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
    if (err != ERR_OK || p == NULL) {
        printf("[WebSocket] Connection closed\n");
        ws_close();
        if (p) pbuf_free(p);
        return ERR_OK;
    }

    tcp_recved(tpcb, p->tot_len);

    if (ws_ctx.state == WS_STATE_HANDSHAKE_RECV) {
        /* 累积握手响应直到找到空行 */
        u16_t copy = p->tot_len;
        if (ws_ctx.handshake_len + copy < sizeof(ws_ctx.handshake_buf)) {
            pbuf_copy_partial(p, ws_ctx.handshake_buf + ws_ctx.handshake_len, copy, 0);
            ws_ctx.handshake_len += copy;
            ws_ctx.handshake_buf[ws_ctx.handshake_len] = '\0';
        }
        if (strstr(ws_ctx.handshake_buf, "\r\n\r\n")) {
            if (strstr(ws_ctx.handshake_buf, "101 Switching Protocols")) {
                printf("[WebSocket] Handshake OK\n");
                ws_ctx.state = WS_STATE_ESTABLISHED;
                /* 发送一条测试消息 */
                ws_send_text("Hello lwIP!", 10);
            } else {
                printf("[WebSocket] Handshake failed\n");
                ws_close();
            }
        }
        pbuf_free(p);
        return ERR_OK;
    }

    if (ws_ctx.state == WS_STATE_ESTABLISHED) {
        /* 极简解析：仅处理单个文本帧，无分片，无掩码（服务器到客户端不应掩码） */
        uint8_t *data = (uint8_t*)p->payload;
        if (p->len < 2) {
            pbuf_free(p);
            return ERR_OK;
        }
        uint8_t opcode = data[0] & 0x0F;
        uint64_t payload_len = data[1] & 0x7F;
        uint16_t header_len = 2;
        if (payload_len == 126) {
            if (p->len < 4) goto out;
            payload_len = (data[2] << 8) | data[3];
            header_len = 4;
        } else if (payload_len == 127) {
            /* 不支持超大 payload */
            goto out;
        }
        /* 服务器发送的帧没有掩码，所以 header_len 不变 */
        if (p->tot_len >= header_len + payload_len && opcode == WS_OPCODE_TEXT) {
            uint8_t *payload_start = data + header_len;
            printf("[WebSocket] Received: %.*s\n", (int)payload_len, payload_start);
        } else if (opcode == WS_OPCODE_CLOSE) {
            printf("[WebSocket] Close frame received\n");
            ws_close();
        }
    }
out:
    pbuf_free(p);
    return ERR_OK;
}

static err_t ws_connected(void *arg, struct tcp_pcb *tpcb, err_t err)
{
    if (err != ERR_OK) {
        printf("[WebSocket] Connect failed: %d\n", err);
        ws_close();
        return err;
    }

    ws_ctx.state = WS_STATE_HANDSHAKE_SEND;
    ws_send_handshake("echo.websocket.org", "/", "http://www.websocket.org");
    ws_ctx.state = WS_STATE_HANDSHAKE_RECV;
    ws_ctx.handshake_len = 0;
    memset(ws_ctx.handshake_buf, 0, sizeof(ws_ctx.handshake_buf));
    return ERR_OK;
}

/**
 * @brief 启动 WebSocket 客户端测试
 * @param server_ip  WebSocket 服务器 IP (例如 echo.websocket.org 的 IP)
 * @param port       端口 (ws 为 80，wss 为 443 但需要 TLS，此处仅支持 ws)
 */
void websocket_test_start(const ip_addr_t *server_ip, u16_t port)
{
    if (ws_ctx.state != WS_STATE_IDLE && ws_ctx.state != WS_STATE_CLOSED) {
        printf("[WebSocket] Test already running\n");
        return;
    }

    ws_ctx.pcb = tcp_new();
    if (!ws_ctx.pcb) {
        printf("[WebSocket] tcp_new failed\n");
        return;
    }
    ws_ctx.state = WS_STATE_CONNECTING;

    tcp_arg(ws_ctx.pcb, &ws_ctx);
    tcp_recv(ws_ctx.pcb, ws_recv);
    tcp_err(ws_ctx.pcb, ws_err);
    tcp_connect(ws_ctx.pcb, server_ip, port, ws_connected);
}

/**
 * @brief 检查 WebSocket 测试是否完成
 */
int websocket_test_is_done(void)
{
    return (ws_ctx.state == WS_STATE_CLOSED) ? 1 : 0;
}

/* ---------------------------- 统一测试入口 ---------------------------- */
/**
 * @brief 依次执行 HTTP 和 WebSocket 测试
 *        注意：由于 lwIP 异步特性，调用本函数后不会阻塞，测试结果通过回调打印。
 *        调用者需在主循环中定期调用 sys_check_timeouts()。
 */
void test_http_and_websocket(void* p)
{
    ip_addr_t http_ip;
    ip_addr_t ws_ip;

    /* 这里使用静态 IP 地址（实际应通过 DNS 解析，为了测试直接填入已知 IP） */
    /* httpbin.org 的 IP 可能会变，这里以 2024 年常用 IP 为例，请根据实际情况修改 */
    IP4_ADDR(&http_ip, 54, 175, 176, 106);   /* httpbin.org IP */
    IP4_ADDR(&ws_ip,   174, 129, 224, 123);  /* echo.websocket.org IP (2024年示例) */

    printf("\n=== Starting HTTP GET test ===\n");
    http_test_start(&http_ip, 80);

    /* 注意：实际产品中应等待 HTTP 完成后再启动 WebSocket，
       但为了简化示例，这里简单延时等待（需要配合主循环轮询完成状态）。
       以下采用忙等待方式等待 HTTP 完成（仅作演示，实际应使用状态机或定时器） */
    while (!http_test_is_done()) {
        /* 这里需要调用 lwIP 的定时处理函数，例如 sys_check_timeouts()，
           实际环境中应放在主循环中，此处为了示例延时等待 */
        /* 实际使用时请勿在此处阻塞，应靠主循环轮询完成标志 */
        /* 为演示方便，简单延时 (不适合裸机) */
        /* 更合理的方法：在应用层通过回调或全局标志触发下一步 */
    }
    http_test_print_response();

    printf("\n=== Starting WebSocket test ===\n");
    websocket_test_start(&ws_ip, 80);

    /* 同样等待 WebSocket 完成（实际应由回调通知） */
    while (!websocket_test_is_done()) {
        /* 同上，实际应放 main loop 中轮询 */
    }
    printf("\n=== WebSocket test finished ===\n");
}

/* 如果你需要手动控制顺序（例如在 main 中调用 http_test_start，然后在 http_test_is_done 为真时
   再调用 websocket_test_start），可以编写类似下面的调度函数，避免阻塞。
   这里提供一个建议的实现：通过一个全局步骤变量，在 main loop 中轮询。 */

static int test_step = 0;  /* 0: 未开始, 1: HTTP 进行中, 2: WebSocket 进行中, 3: 完成 */

void test_run_sequentially(void)
{
    static ip_addr_t http_ip, ws_ip;
    static int inited = 0;
    if (!inited) {
        IP4_ADDR(&http_ip, 54, 175, 176, 106);
        IP4_ADDR(&ws_ip,   174, 129, 224, 123);
        inited = 1;
    }

    switch (test_step) {
    case 0:
        printf("\n=== Starting HTTP GET test ===\n");
        http_test_start(&http_ip, 80);
        test_step = 1;
        break;
    case 1:
        if (http_test_is_done()) {
            http_test_print_response();
            printf("\n=== Starting WebSocket test ===\n");
            websocket_test_start(&ws_ip, 80);
            test_step = 2;
        }
        break;
    case 2:
        if (websocket_test_is_done()) {
            printf("\n=== WebSocket test finished ===\n");
            test_step = 3;
        }
        break;
    default:
        break;
    }
}
#endif

#endif