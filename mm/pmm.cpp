#include "pmm.h"
#include "../drivers/vga.h"

extern uint32_t kernel_end;

static uint8_t*  bitmap      = (uint8_t*)0;
static uint32_t  total_pages = 0;
static uint32_t  used_pages  = 0;

static inline void bitmap_set(uint32_t bit)   { bitmap[bit/8] |=  (1<<(bit%8)); }
static inline void bitmap_clear(uint32_t bit)  { bitmap[bit/8] &= ~(1<<(bit%8)); }
static inline bool bitmap_test(uint32_t bit)   { return (bitmap[bit/8] & (1<<(bit%8))) != 0; }

void pmm_init(MultibootInfo* mboot) {
    uint32_t total_memory = (mboot->mem_upper + 1024) * 1024;
    total_pages = total_memory / PAGE_SIZE;

    bitmap = (uint8_t*)((uint32_t)&kernel_end);
    uint32_t bitmap_size = total_pages / 8 + 1;

    // Mark everything used
    for (uint32_t i = 0; i < bitmap_size; i++) bitmap[i] = 0xFF;
    used_pages = total_pages;

    // Free usable regions from memory map
    if (mboot->flags & (1 << 6)) {
        MultibootMmapEntry* entry = (MultibootMmapEntry*)mboot->mmap_addr;
        uint32_t map_end = mboot->mmap_addr + mboot->mmap_length;
        while ((uint32_t)entry < map_end) {
            if (entry->type == MEMORY_TYPE_USABLE) {
                uint32_t start = (uint32_t)(entry->base_addr / PAGE_SIZE);
                uint32_t count = (uint32_t)(entry->length   / PAGE_SIZE);
                for (uint32_t i = 0; i < count; i++) {
                    if (start + i < total_pages) {
                        bitmap_clear(start + i);
                        used_pages--;
                    }
                }
            }
            entry = (MultibootMmapEntry*)((uint32_t)entry + entry->size + 4);
        }
    }

    // Protect kernel (0x100000 to kernel_end)
    uint32_t ks = 0x100000 / PAGE_SIZE;
    uint32_t ke = ((uint32_t)&kernel_end) / PAGE_SIZE + 1;
    for (uint32_t i = ks; i <= ke; i++)
        if (!bitmap_test(i)) { bitmap_set(i); used_pages++; }

    // Protect bitmap itself
    uint32_t bs = (uint32_t)bitmap / PAGE_SIZE;
    uint32_t be = ((uint32_t)bitmap + bitmap_size) / PAGE_SIZE + 1;
    for (uint32_t i = bs; i <= be; i++)
        if (!bitmap_test(i)) { bitmap_set(i); used_pages++; }
}

void* pmm_alloc_page(void) {
    for (uint32_t i = 0; i < total_pages; i++) {
        if (!bitmap_test(i)) {
            bitmap_set(i);
            used_pages++;
            return (void*)(i * PAGE_SIZE);
        }
    }
    return (void*)0;
}

void pmm_free_page(void* address) {
    uint32_t idx = (uint32_t)address / PAGE_SIZE;
    if (idx < total_pages && bitmap_test(idx)) {
        bitmap_clear(idx);
        used_pages--;
    }
}

void pmm_print_info(void) {
    terminal_writestring("[PMM] Total pages: "); terminal_writedec(total_pages);
    terminal_writestring(" | Used: ");  terminal_writedec(used_pages);
    terminal_writestring(" | Free: ");  terminal_writedec(total_pages - used_pages);
    terminal_putchar('\n');
}
