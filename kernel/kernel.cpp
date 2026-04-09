#include "../drivers/vga.h"
#include "../drivers/idt.h"
#include "../drivers/pic.h"
#include "../drivers/timer.h"
#include "../mm/memory.h"
#include "../mm/pmm.h"
#include "../mm/paging.h"

extern "C" void irq0_handler();
extern "C" void irq1_handler();

extern "C" void kernel_main(MultibootInfo* mboot) {
    terminal_init();
    terminal_setcolor(vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK));
    terminal_writestring("=== MiniOS Kernel ===\n\n");
    terminal_setcolor(vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK));

    terminal_writestring("[IDT] Initialising...\n");
    idt_init();
    idt_set_gate(0x20, (uint32_t)irq0_handler, 0x08, IDT_INTERRUPT_GATE);
    idt_set_gate(0x21, (uint32_t)irq1_handler, 0x08, IDT_INTERRUPT_GATE);
    terminal_writestring("[IDT] Done.\n");

    terminal_writestring("[PIC] Remapping...\n");
    pic_init();
    pic_unmask_irq(0);
    pic_unmask_irq(1);
    pic_unmask_irq(2);
    terminal_writestring("[PIC] Done.\n");

    terminal_writestring("[PIT] Setting timer to 50Hz...\n");
    timer_init(50);
    terminal_writestring("[PIT] Done.\n");

    terminal_writestring("[PMM] Initialising...\n");
    pmm_init(mboot);
    pmm_print_info();

    void* p1 = pmm_alloc_page();
    void* p2 = pmm_alloc_page();
    void* p3 = pmm_alloc_page();
    terminal_writestring("[PMM] Alloc: ");
    terminal_writehex((uint32_t)p1); terminal_putchar(' ');
    terminal_writehex((uint32_t)p2); terminal_putchar(' ');
    terminal_writehex((uint32_t)p3); terminal_putchar('\n');
    pmm_free_page(p2);
    void* p4 = pmm_alloc_page();
    terminal_writestring("[PMM] After free+realloc p2: ");
    terminal_writehex((uint32_t)p4);
    terminal_writestring(" (should match p2)\n");

    terminal_writestring("[Paging] Enabling MMU...\n");
    paging_init();

    terminal_setcolor(vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK));
    terminal_writestring("\n[Kernel] Ready. Enabling interrupts.\n");
    terminal_setcolor(vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK));

    asm volatile("sti");

    while (1) asm volatile("hlt");
}
