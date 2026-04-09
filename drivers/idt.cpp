#include "idt.h"

static struct idt_entry idt[256];
static struct idt_ptr   idtp;

extern "C" void isr_default_handler();

void idt_set_gate(uint8_t num, uint32_t handler, uint16_t sel, uint8_t flags) {
    idt[num].offset_low  = handler & 0xFFFF;
    idt[num].selector    = sel;
    idt[num].zero        = 0;
    idt[num].type_attr   = flags;
    idt[num].offset_high = (handler >> 16) & 0xFFFF;
}

void idt_init(void) {
    for (int i = 0; i < 256; i++)
        idt_set_gate(i, (uint32_t)isr_default_handler, KERNEL_CS, IDT_INTERRUPT_GATE);
    idtp.limit = sizeof(idt) - 1;
    idtp.base  = (uint32_t)&idt;
    asm volatile("lidt %0" : : "m"(idtp));
}
