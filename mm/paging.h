#ifndef PAGING_H
#define PAGING_H

#include "../kernel/math.h"

#define PAGE_PRESENT  0x1
#define PAGE_WRITABLE 0x2
#define PAGE_SIZE     4096

void paging_init(void);

#endif
