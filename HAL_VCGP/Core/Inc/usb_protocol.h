/**
 ******************************************************************************
 * @file    usb_protocol.h
 * @brief   USB CDC 协议解析模块（FIFO + 状态机）
 ******************************************************************************
 */

#ifndef __USB_PROTOCOL_H__
#define __USB_PROTOCOL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"

/* ============================================================
 * 协议定义
 * ============================================================ */

/*
    Byte1 : HEAD1     0xAA
    Byte2 : HEAD2     0x55
    Byte3 : LEN       固定9
    Byte4 : CMD
    Byte5 : DEV_TYPE
    Byte6 : DEV_IDX
    Byte7 : DATA_H
    Byte8 : DATA_L
    Byte9 : CRC
*/

#define USB_PROTO_HEAD1           (0xAA)
#define USB_PROTO_HEAD2           (0x55)

#define USB_PROTO_FRAME_LEN       (0x9)

/* CMD */
#define USB_CMD_WRITE             (0x00)
#define USB_CMD_READ              (0x01)

/* DEV TYPE */
#define USB_DEV_DIN               (0x01)
#define USB_DEV_KEY               (0x02)
#define USB_DEV_AIN               (0x03)

/* ============================================================
 * FIFO定义
 * ============================================================ */

#define USB_PROTO_FIFO_SIZE       (512)

/* ============================================================
 * 协议结构体
 * ============================================================ */

typedef struct
{
    uint8_t head1;
    uint8_t head2;

    uint8_t len;

    uint8_t cmd;
    uint8_t dev_type;
    uint8_t dev_idx;

    uint8_t data_h;
    uint8_t data_l;

    uint8_t crc;

} usb_proto_frame_t;

/* ============================================================
 * 对外接口
 * ============================================================ */

/**
 * @brief       协议初始化
 */
void usb_protocol_init(void);

/**
 * @brief       USB中断中写入数据
 *
 * @param[in]   buf     USB接收数据
 * @param[in]   len     数据长度
 */
void usb_protocol_fifo_write(uint8_t *buf, uint16_t len);

/**
 * @brief       协议轮询（主循环调用）
 */
void usb_protocol_poll(void);

#ifdef __cplusplus
}
#endif

#endif
