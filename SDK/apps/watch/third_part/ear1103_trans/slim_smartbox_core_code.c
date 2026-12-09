// #include "le_rcsp_adv_module.h"
#include "btstack/le/att.h"
// #include "ear_aes.h"
#include "smartbox_user_app.h"
#include "ble_user.h"
#include "screen_ear_interface.h"


#if (SBOX_CORE_DEBUG==1)
#define log_info          printf
#define log_info_hexdump  put_buf
#else
#define log_info(...) 
#define log_info_hexdump(...)
#endif

/*----------------协议格式--------------------*/
#define CUSTOM_BLE_PROTOCOL_HEADER1     0x5a
#define CUSTOM_BLE_PROTOCOL_HEADER2     0xa5
#define CUSTOM_BLE_PROTOCOL_HEADER      0 // 2Byte
#define CUSTOM_BLE_PROTOCOL_LENGTH      2 // 1Byte
#define CUSTOM_BLE_PROTOCOL_CMD         3 // 1Byte
#define CUSTOM_BLE_PROTOCOL_VALUE       4 // nByte
/*----------------协议格式--------------------*/


#define SEND_BUF_MAX_LEN        256
// static u8 user_key[16]={1,2,3,4,5,6,7,8,9,0,'a','d','c','u','z','i'};

// static u8 sbox_aes_receive_data[16];
static u8 send_buf[SEND_BUF_MAX_LEN];
static u8 sbox_aes_data[SEND_BUF_MAX_LEN];


static u8 user_key[4]={0x1f,0x2e,0x3d,0x4c};
// void enhanced_xor_crypt(const uint8_t *key,uint8_t *data, uint16_t input_len,uint8_t *output) {
//     for (size_t i = 0; i < input_len; i++) {
//         // 核心安全操作：异或+高低4位互换
//         uint8_t tmp = data[i] ^ key[i % 4];
//         output[i] = (tmp << 4) | (tmp >> 4);  // 单指令完成高低4位互换
//     }
// }

// 核心安全操作：异或+高低4位互换
static void enhanced_xor_encrypt(const uint8_t *key,uint8_t *data, uint16_t input_len,uint8_t *output) {
    uint8_t val;
    for (size_t i = 0; i < input_len; i++) {
        val = data[i];
        val = (val << 4) | (val >> 4);
        output[i] = val ^ key[i % 4];
    }
}

static void enhanced_xor_decrypt(const uint8_t *key,uint8_t *data, uint16_t input_len,uint8_t *output) {
    uint8_t val;
    for (size_t i = 0; i < input_len; i++) {
        val = data[i];
        val = val ^ key[i % 4];
        output[i] = (val << 4) | (val >> 4);//完成高低4位互换
    }
}


// bool sbox_ble_aes128_ecb_decrypt(uint8_t *key, uint8_t *input, uint16_t input_len, uint8_t *output)
// {
//     uint16_t length;
//     mbedtls_aes_context aes_ctx;
//     //
//     if (input_len % 16) {
//         return false;
//     }

//     length = input_len;

//     mbedtls_aes_init(&aes_ctx);

//     mbedtls_aes_setkey_dec(&aes_ctx, key, 128);

//     while (length > 0) {
//         mbedtls_aes_crypt_ecb(&aes_ctx, MBEDTLS_AES_DECRYPT, input, output);
//         input  += 16;
//         output += 16;
//         length -= 16;
//     }

//     mbedtls_aes_free(&aes_ctx);
//     return true;
// }
// bool sbox_ble_aes128_ecb_encrypt(uint8_t *key, uint8_t *input, uint16_t input_len, uint8_t *output)
// {
//     uint16_t length;
//     mbedtls_aes_context aes_ctx;
//     //
//     if (input_len % 16) {
//         return false;
//     }

//     length = input_len;

//     mbedtls_aes_init(&aes_ctx);

//     mbedtls_aes_setkey_enc(&aes_ctx, key, 128);

//     while (length > 0) {
//         mbedtls_aes_crypt_ecb(&aes_ctx, MBEDTLS_AES_ENCRYPT, input, output);
//         input  += 16;
//         output += 16;
//         length -= 16;
//     }

//     mbedtls_aes_free(&aes_ctx);

//     return true;
// }
int custom_app_send_ble_data(u16 handle, u8 *data, u16 len, u8 handle_type)
{
    printf("custom_app_send_ble_data %d\n",len);
    u8 tmp_lens = len;
    u8 local_offset=0;
    memset(sbox_aes_data,0,sizeof(sbox_aes_data));
    while((tmp_lens != 0) && (local_offset != len)){
        putchar('!');
        // sbox_ble_aes128_ecb_encrypt(user_key,data+local_offset,16,sbox_aes_data + local_offset);
        enhanced_xor_encrypt(user_key,data+local_offset,16,sbox_aes_data + local_offset);
        local_offset +=16;
        tmp_lens-=16;
    }
    log_info_hexdump(sbox_aes_data,local_offset);
    int ret = 0;
    extern int custom_client_write_without_respond_send_callback( u8 *data, u16 len);
    custom_client_write_without_respond_send_callback(sbox_aes_data, len);
    return ret;//client_operation_send(handle, sbox_aes_data, len, handle_type);
}

void custom_app_receive_ble_data(u8 *data, u16 len, u8 *output)
{
    printf("custom_app_receive_ble_data %d\n",len);
    u8 tmp_lens = len;
    u8 local_offset=0;
    while((tmp_lens != 0) && (local_offset != len)){
        // putchar('!');
        // sbox_ble_aes128_ecb_decrypt(user_key,data,len,output);
        // sbox_ble_aes128_ecb_decrypt(user_key,data+local_offset,16,output + local_offset);
        enhanced_xor_decrypt(user_key,data+local_offset,16,output + local_offset);
        local_offset +=16;
        tmp_lens-=16;
    }
    put_buf(output,strlen(output));
}

static int custom_client_write_without_respond_send(void *priv, u8 *data, u16 len)
{
    return custom_app_send_ble_data(NULL, data, len, NULL);
}

void custom_ble_client_write_no_respond(u8 cmd, u8 *data, u8 len)
{
    u8 ret = 0;
    u8 offset = 0;
    u8 debug_offset =0;
     if(data == NULL || (len > (SEND_BUF_MAX_LEN-4))){
        printf("DATA IS NULL OR LENS IS ERROR > MAX LEN");
        return ;
    }
    memset(send_buf,0,sizeof(send_buf));
    send_buf[0] = CUSTOM_BLE_PROTOCOL_HEADER1;offset++;
    send_buf[1] = CUSTOM_BLE_PROTOCOL_HEADER2;offset++;
    send_buf[2] = len+1;offset++;//len+1£¬cmdµÄ1Byte
    send_buf[3] = cmd;offset++;
    memcpy(send_buf+4, data, len);
    offset+=len;

    debug_offset = offset%16;        //data len加上4个处理字节为全包长度
    if (debug_offset){
        for(int i =0;i<(16-debug_offset);i++){
            send_buf[offset+i] = rand32()%16; //补齐16个字节
        }
        offset+=(16-debug_offset);
    } 
    // y_printf("custom_ble_client_write_no_respond ret:%x, send_buf:", ret);
    log_info_hexdump(send_buf, offset);
    ret = custom_client_write_without_respond_send(NULL, send_buf, offset);
}


 int ble_notify_recv_data_handler(uint8_t *buffer, uint16_t buffer_size)
{
    u8 buffers[SEND_BUF_MAX_LEN];
    memset(buffers,0,SEND_BUF_MAX_LEN);
    printf("ble_notify_recv_data_handler buffer:%d\n",buffer_size);
    if((buffer_size %16) == 0){
        put_buf(buffer, buffer_size);
        custom_app_receive_ble_data(buffer,buffer_size,buffers);
        // put_buf(buffers, buffer_size);
        u8 cmd = buffers[CUSTOM_BLE_PROTOCOL_CMD];
        u8 data_len = buffers[CUSTOM_BLE_PROTOCOL_LENGTH]-1; // 减掉cmd
        uint8_t *data = buffers+CUSTOM_BLE_PROTOCOL_VALUE;
        u32 ret = APP_BLE_NO_ERROR;
        printf("ble_notify_recv_data_handler buffer:%d %d\n",buffer_size,data_len);
        if ((buffers[CUSTOM_BLE_PROTOCOL_HEADER] != CUSTOM_BLE_PROTOCOL_HEADER1)|| (buffers[CUSTOM_BLE_PROTOCOL_HEADER+1] != CUSTOM_BLE_PROTOCOL_HEADER2)) {
            line_inf
            return -1;
        }
        extern void smartbox_app_receive_handle(u8 cmd, u8 * data, u8 len) ;
        smartbox_app_receive_handle(cmd, data, data_len);
    }
    
}


// void test_enhanced_xor_crypt(void)
// {
//     printf("test_enhanced_xor_crypt\n");
//     u8 buf[32] = {0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x20,\
//                     0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x20,\
//                     0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x20,0x59,0x57};
//     u8 buffers[SEND_BUF_MAX_LEN];
//     custom_app_receive_ble_data(buf,32,buffers);
//     custom_app_send_ble_data(0,buffers,32,0);
// }