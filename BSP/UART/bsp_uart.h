#ifndef BSP_UART_H
#define BSP_UART_H

#include "stm32f4xx_hal.h"

extern UART_HandleTypeDef huart1;

HAL_StatusTypeDef bsp_uart_init(uint32_t baudrate);

extern DMA_HandleTypeDef hdma_usart1_rx;

HAL_StatusTypeDef bsp_uart_rx_dma_init(void);

HAL_StatusTypeDef bsp_uart_rx_start(void);

uint16_t bsp_uart_rx_available(void);

uint8_t bsp_uart_read_byte(uint8_t *data);

#endif
