#include "stm32f4xx_hal.h"
#include "bsp_clock.h"
#include "bsp_uart.h"
#include "bsp_tim.h"


int main(void)
{
     uint8_t data;
    HAL_Init();

    if (bsp_clock_init() != HAL_OK)
    {
        while (1)
        {
        }
    }


    if (bsp_uart_init(115200) != HAL_OK)
    {
        while (1)
        {
        }
    }

    if (bsp_uart_rx_dma_init() != HAL_OK)
    {
        while (1)
        {
        }
    }
    if (bsp_uart_rx_start() != HAL_OK)
    {
        while (1)
        {
        }
    }   

    if (bsp_tim2_init(0, 899) != HAL_OK)
    {
        while (1)
        {
        }
    }
    if (bsp_tim2_pwm_init(270) != HAL_OK)
    {
        while (1)
        {
        }
    }
     if (bsp_tim2_pwm_start() != HAL_OK)
    {
        while (1)
        {
        }
    }
    if (bsp_tim5_ic_init() != HAL_OK)
    {
        while (1)
        {
        }
    }
    if (bsp_tim2_pwm_start() != HAL_OK)
    {
        while (1)
        {
        }
    }

 while (1)
{
    if (bsp_uart_read_byte(&data) == 1U)
    {
        /* 后续在此处理接收到的数据 */
    }
}
}
