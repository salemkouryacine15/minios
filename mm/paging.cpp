#include "paging.h"
#include "../drivers/vga.h"

static uint32_t page_directory[1024]    __attribute__((aligned(4096)));
static uint32_t first_page_table[1024]  __attribute__((aligned(4096)));

void paging_init(void) {
    for (int i = 0; i < 1024; i++)
        first_page_table[i] = (i * PAGE_SIZE) | PAGE_PRESENT | PAGE_WRITABLE;

    page_directory[0] = ((uint32_t)first_page_table) | PAGE_PRESENT | PAGE_WRITABLE;
    for (int i = 1; i < 1024; i++)
        page_directory[i] = 0;

    uint32_t pd = (uint32_t)page_directory;
    asm volatile(
        "mov %0, %%eax\n\t"
        "mov %%eax, %%cr3\n\t"
        "mov %%cr0, %%eax\n\t"
        "or $0x80000000, %%eax\n\t"
        "mov %%eax, %%cr0\n\t"
        : : "r"(pd) : "%eax"
    );
    terminal_writestring("[Paging] MMU enabled. Identity mapped first 4MB.\n");
}
