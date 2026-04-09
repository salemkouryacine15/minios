#include "timer.h"
#include "vga.h"
#include "pic.h"
#include "io.h"

static uint32_t tick_count = 0;

void timer_init(uint32_t frequency) {
    uint32_t divisor = PIT_BASE_HZ / frequency;
    outb(PIT_COMMAND, 0x36);
    outb(PIT_CHANNEL0, (uint8_t)(divisor & 0xFF));
    outb(PIT_CHANNEL0, (uint8_t)((divisor >> 8) & 0xFF));
}

uint32_t timer_get_ticks(void) { return tick_count; }

extern "C" void timer_callback(void) {
    tick_count++;
    if (tick_count % 500 == 0) {
        terminal_writestring("[Timer] Tick ");
        terminal_writedec(tick_count / 50);
        terminal_writestring("s\n");
    }
    pic_send_eoi(0);
}

extern "C" void keyboard_callback(void) {
    pic_send_eoi(1);
}
