#ifndef PMM_H
#define PMM_H

#include "../kernel/math.h"
#include "memory.h"

#define PAGE_SIZE 4096

void  pmm_init(MultibootInfo* mboot);
void* pmm_alloc_page(void);
void  pmm_free_page(void* address);
void  pmm_print_info(void);

#endif
