#include "ring_buffer.h"

static RingBuffer_t test_rb;
static uint8_t test_storage[8];

volatile uint8_t rb_test_output[10] = {0};

uint8_t ring_buffer_test(void)
{
    uint8_t data = 0;
    uint16_t i;

    /* 1. Initialize and check empty state */
    if (ring_buffer_init(&test_rb, test_storage, 8U) != 1U)
        return 2U;

    if (ring_buffer_used(&test_rb) != 0U ||
        ring_buffer_free(&test_rb) != 7U)
        return 3U;

    if (ring_buffer_read_byte(&test_rb, &data) != 0U)
        return 4U;

    /* 2. Write ABCDEFG */
    for (i = 0; i < 7U; i++)
    {
        if (ring_buffer_write_byte(&test_rb, 'A' + i) != 1U)
            return 5U;
    }

    /* 3. Check full state */
    if (ring_buffer_used(&test_rb) != 7U ||
        ring_buffer_free(&test_rb) != 0U ||
        ring_buffer_write_byte(&test_rb, 'H') != 0U)
        return 6U;

    /* 4. Read ABC */
    for (i = 0; i < 3U; i++)
    {
        if (ring_buffer_read_byte(&test_rb, &data) != 1U ||
            data != 'A' + i)
            return 7U;

        rb_test_output[i] = data;
    }

    /* 5. Write HIJ and verify wraparound */
    for (i = 0; i < 3U; i++)
    {
        if (ring_buffer_write_byte(&test_rb, 'H' + i) != 1U)
            return 8U;
    }

    if (test_rb.head != 2U ||
        test_rb.tail != 3U ||
        ring_buffer_used(&test_rb) != 7U)
        return 9U;

    /* 6. Read DEFGHIJ */
    for (i = 3U; i < 10U; i++)
    {
        if (ring_buffer_read_byte(&test_rb, &data) != 1U ||
            data != 'A' + i)
            return 10U;

        rb_test_output[i] = data;
    }

    /* 7. Check final empty state */
    if (test_rb.head != 2U ||
        test_rb.tail != 2U ||
        ring_buffer_used(&test_rb) != 0U ||
        ring_buffer_free(&test_rb) != 7U ||
        ring_buffer_read_byte(&test_rb, &data) != 0U)
        return 11U;

    return 1U;
}
