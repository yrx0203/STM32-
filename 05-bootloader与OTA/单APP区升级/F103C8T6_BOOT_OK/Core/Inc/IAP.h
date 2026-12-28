#ifndef _IAP_H
#define _IAP_H
#include "stdint.h"
void IAP_COMMAND_handler(uint8_t *pbuff, uint16_t len);
#define IAP_FRAME_HEAD        0xA5u
#define IAP_FRAME_TAIL        0xAAu
#define IAP_FRAME_FIXED_LEN   8u      /* 上下行统一 8 字节定长      */
#define IAP_FRAME_MIN_LEN     4u      /* 兜底用: 头+CMD+LEN+尾      */
#define IAP_MAX_DATA_LEN      4u      /* 上行 DATA 上限             */
#define IAP_ACK_LEN_FIELD     1u      /* 下行 LEN 固定 = 1 (只有 ACK) */
#define IAP_ACK_DATA_PADDING  3u      /* 下行 DATA 区 0x00 填充 3 字节 */

/* 功能码 */
#define IAP_CMD_BEGIN         0x40u
#define IAP_CMD_WRITE         0x41u
#define IAP_CMD_END           0x42u
#define IAP_CMD_CRC           0x43u

/* 应答码 (调试阶段只用 OK) */
#define IAP_ACK_OK            0x06u
#define IAP_ACK_HEAD_ERROR    0x09u
#define IAP_ACK_SUM_ERROR     0x0Bu
#define IAP_ACK_WRITE_ERROR   0x15u
#define IAP_ACK_ERASE_ERROR   0x16u
#endif