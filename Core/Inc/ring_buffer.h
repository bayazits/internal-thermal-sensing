#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>

#define RB_SIZE 64

typedef struct {
    uint8_t buffer[RB_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} RingBuffer;

void RB_Init(RingBuffer *rb);
void RB_Push(RingBuffer *rb, uint8_t data);
bool RB_Pop(RingBuffer *rb, uint8_t *data);
bool RB_Available(RingBuffer *rb);

#endif