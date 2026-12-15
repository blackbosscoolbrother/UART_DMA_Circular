#include "bsp_uart.h"
#include "ring_buffer.h"

#define UART_RX_RING_BUF_SIZE  512U

#define UART_RX_DMA_BUF_SIZE  64U

static uint8_t uart_rx_storage[UART_RX_RING_BUF_SIZE];

static RingBuffer_t uart_rx_rb;



volatile uint32_t uart_rx_drop_bytes = 0;

static uint16_t old_pos = 0;

volatile uint16_t uart_rx_new_len = 0;

volatile uint32_t uart_rx_total_bytes = 0;

UART_HandleTypeDef huart1 = {0};
DMA_HandleTypeDef hdma_usart1_rx = {0};


static uint8_t uart_rx_dma_buffer[UART_RX_DMA_BUF_SIZE] = {0};


HAL_StatusTypeDef bsp_uart_init(uint32_t baudrate)
{
    huart1.Instance = USART1;

    huart1.Init.BaudRate = baudrate;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;

    return HAL_UART_Init(&huart1);
}

HAL_StatusTypeDef bsp_uart_rx_dma_init(void)
{
    /* 1. Enable DMA2 clock */
    __HAL_RCC_DMA2_CLK_ENABLE();

    /* 2. Select DMA hardware resources */
    hdma_usart1_rx.Instance = DMA2_Stream2;
    hdma_usart1_rx.Init.Channel = DMA_CHANNEL_4;

    /* 3. Configure data transfer */
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;

    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;

    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;

    /* 4. Configure operating mode */
    hdma_usart1_rx.Init.Mode = DMA_CIRCULAR;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_HIGH;
    hdma_usart1_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;

    /* 5. Initialize DMA */
    if (HAL_DMA_Init(&hdma_usart1_rx) != HAL_OK)
{
    return HAL_ERROR;
}

__HAL_LINKDMA(&huart1, hdmarx, hdma_usart1_rx);

/* USART1 interrupt */
HAL_NVIC_SetPriority(USART1_IRQn, 5, 0);
HAL_NVIC_EnableIRQ(USART1_IRQn);

/* DMA2 Stream2 interrupt */
HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 5, 0);
HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);

return HAL_OK;
}

void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    GPIO_InitTypeDef gpio = {0};

    if (huart->Instance == USART1)
    {
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_USART1_CLK_ENABLE();

        gpio.Pin = GPIO_PIN_9 | GPIO_PIN_10;
        gpio.Mode = GPIO_MODE_AF_PP;
        gpio.Pull = GPIO_PULLUP;
        gpio.Speed = GPIO_SPEED_FREQ_HIGH;
        gpio.Alternate = GPIO_AF7_USART1;

        HAL_GPIO_Init(GPIOA, &gpio);
    }
}

HAL_StatusTypeDef bsp_uart_rx_start(void)
{
    if (ring_buffer_init(&uart_rx_rb,
                         uart_rx_storage,
                         UART_RX_RING_BUF_SIZE) != 1U)
    {
        return HAL_ERROR;
    }

    old_pos = 0U;

    return HAL_UARTEx_ReceiveToIdle_DMA(
        &huart1,
        uart_rx_dma_buffer,
        UART_RX_DMA_BUF_SIZE);
}

void HAL_UARTEx_RxEventCallback(
    UART_HandleTypeDef *huart,
    uint16_t Size)
{
    
    uint16_t pos;
    (void)Size;
    
	/* 1. 判断 UART 来源 */
	if (huart->Instance != USART1)
{
    return;
}

/* 2. 计算新增数据数量 */
 pos = UART_RX_DMA_BUF_SIZE - __HAL_DMA_GET_COUNTER(huart->hdmarx);
if (pos == UART_RX_DMA_BUF_SIZE)
{
    pos = 0;
}

if (pos > old_pos)
{
     uart_rx_new_len = pos - old_pos;/* 情况1：正常递增 */
}
else if (pos < old_pos)
{
    uart_rx_new_len = UART_RX_DMA_BUF_SIZE - old_pos + pos;/* 情况2：发生回绕 */
}
else
{
    uart_rx_new_len = 0;/* 情况3：位置相同, 无新增数据 */
}

/* 3. 统一判断容量 */
if (ring_buffer_free(&uart_rx_rb) >= uart_rx_new_len) /* 空间充足 */
{
    if (pos > old_pos)
    {
        for(uint16_t i = old_pos; i < pos; i++)  
				{
					ring_buffer_write_byte(&uart_rx_rb,uart_rx_dma_buffer[i]);
				}
    }
    else if (pos < old_pos)
    {
        for(uint16_t i = old_pos; i < UART_RX_DMA_BUF_SIZE; i++)  
				{
					ring_buffer_write_byte(&uart_rx_rb,uart_rx_dma_buffer[i]);
				}
				for(uint16_t i = 0; i < pos; i++)  
				{
					ring_buffer_write_byte(&uart_rx_rb,uart_rx_dma_buffer[i]);
				}/* 之前写好的两个回绕复制循环 */
    }
}
else
{
    /* 累计丢弃数量 */
	uart_rx_drop_bytes +=  uart_rx_new_len;
}

/* 4. 统一更新状态 */
uart_rx_total_bytes += uart_rx_new_len;
old_pos = pos;
	
}


uint16_t bsp_uart_rx_available(void)
{
    return ring_buffer_used(&uart_rx_rb);
}

uint8_t bsp_uart_read_byte(uint8_t *data)
{
    return ring_buffer_read_byte(&uart_rx_rb,data);
}



