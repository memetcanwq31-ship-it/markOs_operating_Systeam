#ifndef MARKOS_MEMORY_H
#define MARKOS_MEMORY_H

#include <stdint.h>

#define MARKOS_PAGE_SIZE 4096u

void memory_init(void);
void *memory_alloc_page(void);
void memory_free_page(void *address);
uint32_t memory_total_pages(void);
uint32_t memory_free_pages(void);

#endif
