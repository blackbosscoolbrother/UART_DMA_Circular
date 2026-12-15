 #ifndef __RING_BUFFER_H
#define __RING_BUFFER_H

#include <stdint.h>

typedef struct
{
    uint8_t *buffer;

    uint16_t size;

    volatile uint16_t head;
    volatile uint16_t tail;

} RingBuffer_t;


/* Initialization */
uint8_t ring_buffer_init(RingBuffer_t *rb,
                         uint8_t *buffer,
                         uint16_t size);

/* Capacity management */
uint16_t ring_buffer_used(const RingBuffer_t *rb);

uint16_t ring_buffer_free(const RingBuffer_t *rb);

/* Data operations */
uint8_t ring_buffer_write_byte(RingBuffer_t *rb,
                               uint8_t data);

uint8_t ring_buffer_read_byte(RingBuffer_t *rb,
                              uint8_t *data);

#endif
