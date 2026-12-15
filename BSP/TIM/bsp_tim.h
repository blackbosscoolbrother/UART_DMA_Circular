#ifndef __BSP_TIM_H
#define __BSP_TIM_H

#include "stm32f4xx_hal.h"

HAL_StatusTypeDef bsp_tim2_init(uint16_t psc, uint32_t arr);

HAL_StatusTypeDef bsp_tim2_start(void);

HAL_StatusTypeDef bsp_tim2_stop(void);

HAL_StatusTypeDef bsp_tim2_pwm_init(uint32_t ccr);

HAL_StatusTypeDef bsp_tim2_pwm_start(void);

HAL_StatusTypeDef bsp_tim5_ic_init(void);

HAL_StatusTypeDef bsp_tim5_ic_start(void);

#endif
