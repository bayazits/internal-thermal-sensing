#include "ring_buffer.h"

void RB_Init(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

void RB_Push(RingBuffer *rb, uint8_t data)
{
    uint16_t next = (rb->head + 1) % RB_SIZE;

    if (next != rb->tail) // buffer full check
    {
        rb->buffer[rb->head] = data;
        rb->head = next;
    }
}

bool RB_Pop(RingBuffer *rb, uint8_t *data)
{
    if (rb->head == rb->tail)
        return false;

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % RB_SIZE;
    return true;
}

bool RB_Available(RingBuffer *rb)
{
    return (rb->head != rb->tail);
}