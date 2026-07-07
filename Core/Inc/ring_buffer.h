/* Starts the include guard for RING_BUFFER_H. */
#ifndef RING_BUFFER_H
/* Defines the RING_BUFFER_H include-guard symbol. */
#define RING_BUFFER_H

/* Imports the declarations provided by <stdint.h>. */
#include <stdint.h>
/* Imports the declarations provided by <stdbool.h>. */
#include <stdbool.h>

/* Defines RING_BUFFER_SIZE as 128U for consistent use throughout the module. */
#define RING_BUFFER_SIZE 128U

/* Begins a structure that groups related data into one strongly typed object. */
typedef struct
{
    uint8_t buffer[RING_BUFFER_SIZE];  /* Declares buffer to store data required by the surrounding operation. */
    volatile uint16_t head;  /* Declares head to store data required by the surrounding operation. */
    volatile uint16_t tail;  /* Declares tail to store data required by the surrounding operation. */
} RingBuffer_t;  /* Closes the declaration and exposes it through the RingBuffer_t type name. */

/* Declares the RingBuffer_Init interface for callers of this module. */
void RingBuffer_Init(RingBuffer_t *rb);
/* Declares the RingBuffer_Push interface for callers of this module. */
bool RingBuffer_Push(RingBuffer_t *rb, uint8_t data);
/* Declares the RingBuffer_Pop interface for callers of this module. */
bool RingBuffer_Pop(RingBuffer_t *rb, uint8_t *data);
/* Declares the RingBuffer_IsEmpty interface for callers of this module. */
bool RingBuffer_IsEmpty(const RingBuffer_t *rb);
/* Declares the RingBuffer_IsFull interface for callers of this module. */
bool RingBuffer_IsFull(const RingBuffer_t *rb);
/* Declares the RingBuffer_Available interface for callers of this module. */
uint16_t RingBuffer_Available(const RingBuffer_t *rb);

/* Ends the current conditional-compilation or include-guard section. */
#endif
