/* Imports the declarations provided by "ring_buffer.h". */
#include "ring_buffer.h"
/* Imports the declarations provided by <stddef.h>. */
#include <stddef.h>

/* Begins the RingBuffer_Init function, whose parameters and return type are shown in its signature. */
void RingBuffer_Init(RingBuffer_t *rb)
{
    if (rb == NULL)  /* Checks rb == NULL before executing the guarded operation. */
    {
        return;  /* Returns control to the caller. */
    }

    rb->head = 0U;  /* Updates rb->head with 0U so later code observes the new value. */
    rb->tail = 0U;  /* Updates rb->tail with 0U so later code observes the new value. */
}

/* Begins the RingBuffer_IsEmpty function, whose parameters and return type are shown in its signature. */
bool RingBuffer_IsEmpty(const RingBuffer_t *rb)
{
    return (rb == NULL) || (rb->head == rb->tail);  /* Returns (rb == NULL) || (rb->head == rb->tail) to the caller. */
}

/* Begins the RingBuffer_IsFull function, whose parameters and return type are shown in its signature. */
bool RingBuffer_IsFull(const RingBuffer_t *rb)
{
    if (rb == NULL)  /* Checks rb == NULL before executing the guarded operation. */
    {
        return true;  /* Returns true to the caller. */
    }

    return (((rb->head + 1U) % RING_BUFFER_SIZE) == rb->tail);  /* Returns (((rb->head + 1U) % RING_BUFFER_SIZE) == rb->tail) to the caller. */
}

/* Begins the RingBuffer_Push function, whose parameters and return type are shown in its signature. */
bool RingBuffer_Push(RingBuffer_t *rb, uint8_t data)
{
    if ((rb == NULL) || RingBuffer_IsFull(rb))  /* Checks (rb == NULL) || RingBuffer_IsFull(rb) before executing the guarded operation. */
    {
        return false;  /* Returns false to the caller. */
    }

    rb->buffer[rb->head] = data;  /* Updates rb->buffer[rb->head] with data so later code observes the new value. */
    rb->head = (uint16_t)((rb->head + 1U) % RING_BUFFER_SIZE);  /* Updates rb->head with (uint16_t)((rb->head + 1U) % RING_BUFFER_SIZE) so later code observes the new value. */

    return true;  /* Returns true to the caller. */
}

/* Begins the RingBuffer_Pop function, whose parameters and return type are shown in its signature. */
bool RingBuffer_Pop(RingBuffer_t *rb, uint8_t *data)
{
    if ((rb == NULL) || (data == NULL) || RingBuffer_IsEmpty(rb))  /* Checks (rb == NULL) || (data == NULL) || RingBuffer_IsEmpty(rb) before executing the guarded operation. */
    {
        return false;  /* Returns false to the caller. */
    }

    *data = rb->buffer[rb->tail];  /* Copies the oldest queued byte into the caller's output variable. */
    rb->tail = (uint16_t)((rb->tail + 1U) % RING_BUFFER_SIZE);  /* Updates rb->tail with (uint16_t)((rb->tail + 1U) % RING_BUFFER_SIZE) so later code observes the new value. */

    return true;  /* Returns true to the caller. */
}

/* Begins the RingBuffer_Available function, whose parameters and return type are shown in its signature. */
uint16_t RingBuffer_Available(const RingBuffer_t *rb)
{
    if (rb == NULL)  /* Checks rb == NULL before executing the guarded operation. */
    {
        return 0U;  /* Returns 0U to the caller. */
    }

    if (rb->head >= rb->tail)  /* Checks rb->head >= rb->tail before executing the guarded operation. */
    {
        return (uint16_t)(rb->head - rb->tail);  /* Returns (uint16_t)(rb->head - rb->tail) to the caller. */
    }

    return (uint16_t)(RING_BUFFER_SIZE - rb->tail + rb->head);  /* Returns (uint16_t)(RING_BUFFER_SIZE - rb->tail + rb->head) to the caller. */
}
