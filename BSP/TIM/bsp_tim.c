#include "bsp_tim.h"

static TIM_HandleTypeDef htim2;

static TIM_HandleTypeDef htim5;

HAL_StatusTypeDef bsp_tim2_init(uint16_t psc, uint32_t arr)
{
    TIM_ClockConfigTypeDef clock_config = {0};
    TIM_MasterConfigTypeDef master_config = {0};

    /* 1. 使能 TIM2 外设时钟 */
    __HAL_RCC_TIM2_CLK_ENABLE();

    /* 2. 配置 TIM2 时基单元 */
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = psc;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = arr;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* 3. 选择内部时钟源 */
    clock_config.ClockSource = TIM_CLOCKSOURCE_INTERNAL;

    if (HAL_TIM_ConfigClockSource(&htim2, &clock_config) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* 4. 配置 TRGO 硬件触发 */
    master_config.MasterOutputTrigger = TIM_TRGO_UPDATE;
    master_config.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;

    if (HAL_TIMEx_MasterConfigSynchronization(&htim2,
                                              &master_config) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* 5. 清除初始化过程中可能产生的更新标志 */
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    return HAL_OK;
}

/* 启动 TIM2 */
HAL_StatusTypeDef bsp_tim2_start(void)
{
    return HAL_TIM_Base_Start(&htim2);
}

/* 停止 TIM2 */
HAL_StatusTypeDef bsp_tim2_stop(void)
{
    return HAL_TIM_Base_Stop(&htim2);
}

HAL_StatusTypeDef bsp_tim2_pwm_init(uint32_t ccr)
{
    GPIO_InitTypeDef gpio_init = {0};
    TIM_OC_InitTypeDef pwm_config = {0};

    /* 1. 使能 GPIOA 时钟 */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* 2. PA5 配置为 TIM2_CH1 */
    gpio_init.Pin = GPIO_PIN_5;
    gpio_init.Mode = GPIO_MODE_AF_PP;
    gpio_init.Pull = GPIO_NOPULL;
    gpio_init.Speed = GPIO_SPEED_FREQ_MEDIUM;
    gpio_init.Alternate = GPIO_AF1_TIM2;

    HAL_GPIO_Init(GPIOA, &gpio_init);

    /* 3. 配置 PWM 输出比较通道 */
    pwm_config.OCMode = TIM_OCMODE_PWM1;
    pwm_config.Pulse = ccr;
    pwm_config.OCPolarity = TIM_OCPOLARITY_HIGH;
    pwm_config.OCFastMode = TIM_OCFAST_DISABLE;

    if (HAL_TIM_PWM_ConfigChannel(&htim2,
                                  &pwm_config,
                                  TIM_CHANNEL_1) != HAL_OK)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

/* 启动 PWM 输出 */
HAL_StatusTypeDef bsp_tim2_pwm_start(void)
{
    return HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
}

HAL_StatusTypeDef bsp_tim5_ic_init(void)
{
    GPIO_InitTypeDef gpio_init = {0};
    TIM_IC_InitTypeDef ic_config = {0};
    TIM_SlaveConfigTypeDef slave_config = {0};

    /* 1. Enable peripheral clocks */
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_TIM5_CLK_ENABLE();

    /* 2. PH10: TIM5_CH1 */
    gpio_init.Pin = GPIO_PIN_10;
    gpio_init.Mode = GPIO_MODE_AF_PP;
    gpio_init.Pull = GPIO_PULLDOWN;
    gpio_init.Speed = GPIO_SPEED_FREQ_MEDIUM;
    gpio_init.Alternate = GPIO_AF2_TIM5;

    HAL_GPIO_Init(GPIOH, &gpio_init);

    /* 3. Configure timer base */
    htim5.Instance = TIM5;
    htim5.Init.Prescaler = 0;
    htim5.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim5.Init.Period = 0xFFFFFFFFU;
    htim5.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim5.Init.AutoReloadPreload =
        TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_IC_Init(&htim5) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* 4. CH1: rising edge, period */
    ic_config.ICPolarity = TIM_ICPOLARITY_RISING;
    ic_config.ICSelection = TIM_ICSELECTION_DIRECTTI;
    ic_config.ICPrescaler = TIM_ICPSC_DIV1;
    ic_config.ICFilter = 0;

    if (HAL_TIM_IC_ConfigChannel(&htim5,
                                 &ic_config,
                                 TIM_CHANNEL_1) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* 5. CH2: falling edge, pulse width */
    ic_config.ICPolarity = TIM_ICPOLARITY_FALLING;
    ic_config.ICSelection = TIM_ICSELECTION_INDIRECTTI;

    if (HAL_TIM_IC_ConfigChannel(&htim5,
                                 &ic_config,
                                 TIM_CHANNEL_2) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* 6. Reset CNT on TI1 rising edge */
    slave_config.SlaveMode = TIM_SLAVEMODE_RESET;
    slave_config.InputTrigger = TIM_TS_TI1FP1;
    slave_config.TriggerPolarity =
        TIM_TRIGGERPOLARITY_RISING;
    slave_config.TriggerFilter = 0;

    if (HAL_TIM_SlaveConfigSynchronization(
            &htim5, &slave_config) != HAL_OK)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef bsp_tim5_ic_start(void)
{
    if (HAL_TIM_IC_Start(&htim5,
                         TIM_CHANNEL_2) != HAL_OK)
    {
        return HAL_ERROR;
    }

    return HAL_TIM_IC_Start(&htim5, TIM_CHANNEL_1);
}
