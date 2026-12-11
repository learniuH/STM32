#include "ring_buffer.h"

#define BUFFER_OK   (0)
#define BUFFER_OVER (1)

void RingBufferInit(ring_buffer_p ring, char *buf, uint16_t len)
{
    ring->buf     = buf;
    ring->r_index = 0;
    ring->w_index = 0;
    ring->flag    = BUFFER_OK;
}

/** @return 0|写入成功  -1|缓冲区已满 
 *  @note   如果缓冲区已满,则将最旧的数据清除
 */
void RingBufferWrite(ring_buffer_p ring, char *c)
{
    if (BUFFER_OVER == ring->flag)
        ring->r_index++;    /* 清除旧数据 */

    ring->buf[ring->w_index++] = c;
    ring->w_index %= ring->buf_len;
    
    if (ring->w_index == ring->r_index)
        ring->flag = BUFFER_OVER;
    else 
        ring->flag = BUFFER_OK;
}

/** @return 返回实际读取的字节数 */
int RingBufferRead(ring_buffer_p ring, char *src, int len)
{
    uint16_t data_len;
    if (ring->r_index > ring->w_index)
        data_len = ring->buf_len - ring->r_index + ring->w_index;
    else
        data_len = ring->w_index - ring->r_index;

    if (data_len > len)
        data_len = len;
    
    for (int i = 0; i < data_len; i++)
    {
        src[i] = ring->buf[ring->r_index++];
        ring->r_index %= ring->buf_len;
    }
    return data_len;
}

/** @brief 清空缓冲区 */
void RingBufferFlush(ring_buffer_p ring)
{
    ring->r_index = ring->w_index;
}