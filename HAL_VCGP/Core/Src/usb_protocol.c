/**
 ******************************************************************************
 * @file    usb_protocol.c
 * @brief   USB CDC 协议解析模块（FIFO + 状态机）
 ******************************************************************************
 */

#include "usb_protocol.h"
#include "vgpio.h"

#include "string.h"

/* ============================================================
 * 协议状态机
 * ============================================================ */

typedef enum
{
    USB_PARSE_HEAD1 = 0,
    USB_PARSE_HEAD2,
    USB_PARSE_LEN,
    USB_PARSE_PAYLOAD,

} usb_parse_state_t;

/* ============================================================
 * FIFO
 * ============================================================ */

typedef struct
{
    uint8_t buf[USB_PROTO_FIFO_SIZE];

    volatile uint16_t write;

    volatile uint16_t read;

} usb_fifo_t;

/* ============================================================
 * 私有变量
 * ============================================================ */

static usb_fifo_t usb_fifo;

static usb_parse_state_t parse_state;

static uint8_t frame_buf[USB_PROTO_FRAME_LEN];

static uint8_t frame_index;

/* ============================================================
 * FIFO函数
 * ============================================================ */

/**
 * @brief       FIFO当前数据长度
 */
static uint16_t fifo_length(void)
{
    if (usb_fifo.write >= usb_fifo.read)
    {
        return (usb_fifo.write - usb_fifo.read);
    }

    return (USB_PROTO_FIFO_SIZE -
           usb_fifo.read +
           usb_fifo.write);
}

/**
 * @brief       FIFO写入
 */
static void fifo_write_byte(uint8_t data)
{
    uint16_t next;

    next = (usb_fifo.write + 1) % USB_PROTO_FIFO_SIZE;

    /*
        FIFO满
    */
    if (next == usb_fifo.read)
    {
        return;
    }

    usb_fifo.buf[usb_fifo.write] = data;

    usb_fifo.write = next;
}

/**
 * @brief       FIFO读取
 */
static uint8_t fifo_read_byte(uint8_t *data)
{
    if (usb_fifo.read == usb_fifo.write)
    {
        return 0;
    }

    *data = usb_fifo.buf[usb_fifo.read];

    usb_fifo.read =
        (usb_fifo.read + 1) % USB_PROTO_FIFO_SIZE;

    return 1;
}

/* ============================================================
 * CRC
 * ============================================================ */

static uint8_t usb_protocol_crc(uint8_t *buf,
                                uint8_t len)
{
    uint16_t sum = 0;

    for (uint8_t i = 0; i < len; i++)
    {
        sum += buf[i];
    }

    return (uint8_t)(sum & 0xFF);
}

/* ============================================================
 * 协议执行
 * ============================================================ */

static void usb_protocol_execute(usb_proto_frame_t *frame)
{
    uint16_t value;

    value =
        ((uint16_t)frame->data_h << 8) |
         frame->data_l;

    switch (frame->cmd)
    {
        /*******************************************************
         * WRITE
         *******************************************************/
        case USB_CMD_WRITE:
        {
            switch (frame->dev_type)
            {
                case USB_DEV_DIN:
                {
                    vitual_DIN_set(
                        frame->dev_idx,
                        (uint8_t)value);

                    break;
                }

                case USB_DEV_KEY:
                {
                    vitual_KEY_set(
                        frame->dev_idx,
                        (uint8_t)value);

                    break;
                }

                case USB_DEV_AIN:
                {
                    vitual_AIN_set(
                        frame->dev_idx,
                        value);

                    break;
                }

                default:
                    break;
            }

            break;
        }

        /*******************************************************
         * READ
         *******************************************************/
        case USB_CMD_READ:
        {
            /*
                后续扩展:
                USB返回寄存器值
            */
            break;
        }

        default:
            break;
    }
}

/* ============================================================
 * 完整包处理
 * ============================================================ */

static void usb_protocol_process_frame(uint8_t *buf)
{
    usb_proto_frame_t frame;

    uint8_t crc;

    /*
        CRC:
        前8字节累加低8位
    */
    crc = usb_protocol_crc(buf, USB_PROTO_FRAME_LEN - 1);

    if (crc != buf[USB_PROTO_FRAME_LEN - 1])
    {
        return;
    }

    memcpy(&frame, buf, sizeof(frame));

    usb_protocol_execute(&frame);
}

/* ============================================================
 * 状态机
 * ============================================================ */

static void usb_protocol_parse_byte(uint8_t byte)
{
    switch (parse_state)
    {
        /*******************************************************
         * HEAD1
         *******************************************************/
        case USB_PARSE_HEAD1:
        {
            if (byte == USB_PROTO_HEAD1)
            {
                frame_buf[0] = byte;

                parse_state = USB_PARSE_HEAD2;
            }

            break;
        }

        /*******************************************************
         * HEAD2
         *******************************************************/
        case USB_PARSE_HEAD2:
        {
            if (byte == USB_PROTO_HEAD2)
            {
                frame_buf[1] = byte;

                parse_state = USB_PARSE_LEN;
            }
            else
            {
                parse_state = USB_PARSE_HEAD1;
            }

            break;
        }

        /*******************************************************
         * LEN
         *******************************************************/
        case USB_PARSE_LEN:
        {
            /*
                当前固定9字节
            */
            if (byte != USB_PROTO_FRAME_LEN)
            {
                parse_state = USB_PARSE_HEAD1;
                break;
            }

            frame_buf[2] = byte;

            frame_index = 3;

            parse_state = USB_PARSE_PAYLOAD;

            break;
        }

        /*******************************************************
         * PAYLOAD
         *******************************************************/
        case USB_PARSE_PAYLOAD:
        {
            frame_buf[frame_index++] = byte;

            if (frame_index >= USB_PROTO_FRAME_LEN)
            {
                usb_protocol_process_frame(frame_buf);

                parse_state = USB_PARSE_HEAD1;

                frame_index = 0;
            }

            break;
        }

        default:
        {
            parse_state = USB_PARSE_HEAD1;
            break;
        }
    }
}

/* ============================================================
 * 对外接口
 * ============================================================ */

void usb_protocol_init(void)
{
    memset(&usb_fifo, 0, sizeof(usb_fifo));

    memset(frame_buf, 0, sizeof(frame_buf));

    parse_state = USB_PARSE_HEAD1;

    frame_index = 0;
}

/**
 * @brief       USB中断回调写FIFO
 */
void usb_protocol_fifo_write(uint8_t *buf,
                             uint16_t len)
{
    for (uint16_t i = 0; i < len; i++)
    {
        fifo_write_byte(buf[i]);
    }
}

/**
 * @brief       主循环协议轮询
 */
void usb_protocol_poll(void)
{
    uint8_t byte;

    while (fifo_length() > 0)
    {
        if (fifo_read_byte(&byte))
        {
            usb_protocol_parse_byte(byte);
        }
    }
}
