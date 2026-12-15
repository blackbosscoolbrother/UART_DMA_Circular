#include "ring_buffer.h"
#include <stddef.h>

 
uint8_t ring_buffer_init(RingBuffer_t *rb,
                         uint8_t *buffer,
                         uint16_t size)
{
    if (rb == NULL || buffer == NULL || size < 2U)
    {
        return 0U;
    }

    rb->buffer = buffer;
    rb->size = size;

    rb->head = 0U;
    rb->tail = 0U;

    return 1U;
	
}

uint16_t ring_buffer_used(const RingBuffer_t *rb)
{
    return(rb->size + rb->head - rb->tail) % rb->size;
}

uint16_t ring_buffer_free(const RingBuffer_t *rb)
{
	   return rb->size - 1U - ring_buffer_used(rb);
}

uint8_t ring_buffer_write_byte(RingBuffer_t *rb,
                               uint8_t data)
{
    if(ring_buffer_free(rb) > 0)			
		{
			rb->buffer[rb->head] = data;
			rb->head = (rb->head + 1U) % rb->size;
			return 1U;
		}
		else
		{
			return 0U;
		}
}

uint8_t ring_buffer_read_byte(RingBuffer_t *rb,
                              uint8_t *data)
{
	  if(ring_buffer_used(rb) > 0)			
		{
			*data = rb->buffer[rb->tail]; 
			rb->tail = (rb->tail + 1U) % rb->size;
			return 1U;
		}
		else
		{
			return 0U;
		}
}
