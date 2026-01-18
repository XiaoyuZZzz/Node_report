#include "vtimer.h"

#define TIME_MAX 0xFFFFFFFFul

/**
 * @brief:  设置定时器
 */
void vtimer_set(struct vtimer *p_timer, unsigned int timeout)
{
    p_timer->time_start = HAL_GetTick();
    p_timer->time_out = timeout;
}

/**
 * @breif:  定时器是否到期
 */
uint8_t vtimer_expire(struct vtimer *p_timer)
{
    if (HAL_GetTick() < p_timer->time_start)
    {
        return (HAL_GetTick() + (TIME_MAX - p_timer->time_start) >= p_timer->time_out);
    }
    else
    {
        return (HAL_GetTick() - p_timer->time_start) >= p_timer->time_out;
    }
}

void vtimer_update(struct vtimer *p_timer)
{
    p_timer->time_start = HAL_GetTick();
}