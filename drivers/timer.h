#ifndef TIMER_H
#define TIMER_H

#include "../kernel/math.h"

#define PIT_CHANNEL0 0x40
#define PIT_COMMAND  0x43
#define PIT_BASE_HZ  1193180

void timer_init(uint32_t frequency);
uint32_t timer_get_ticks(void);
extern "C" void timer_callback(void);
extern "C" void keyboard_callback(void);

#endif
