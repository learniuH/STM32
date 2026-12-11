#ifndef __RING_BUFFER_H__
#define __RING_BUFFER_H__

#include <stdint.h>

typedef struct 
{
    uint8_t        flag;
    uint16_t    r_index;
    uint16_t    w_index;
    uint16_t    buf_len;    /* 缓冲区长度 */
    char           *buf;    /* 缓冲区 */
    
} ring_buffer_t, *ring_buffer_p;

void RingBufferInit(ring_buffer_p ring, char *buf, uint16_t len);
void RingBufferWrite(ring_buffer_p ring, char *c);
int RingBufferRead(ring_buffer_p ring, char *src, int len);
void RingBufferFlush(ring_buffer_p ring);

#endif  /* __RING_BUFFER_H__ */