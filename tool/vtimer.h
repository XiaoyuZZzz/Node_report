#ifndef VTIME_H__
#define VTIME_H__

#include "stm32f1xx_hal.h"

struct vtimer
{
    uint32_t time_start;
    uint32_t time_out;
};

void vtimer_set(struct vtimer *p_timer, unsigned int timeout);
uint8_t vtimer_expire(struct vtimer *p_timer);
void vtimer_update(struct vtimer *p_timer);

#endif