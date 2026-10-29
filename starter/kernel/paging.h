#ifndef MARKOS_PAGING_H
#define MARKOS_PAGING_H

#include <stdint.h>

#define PAGE_SIZE 4096u
#define PAGE_TABLE_ENTRIES 1024u
#define PAGE_DIRECTORY_ENTRIES 1024u

struct page_directory {
    uint32_t entries[PAGE_DIRECTORY_ENTRIES];
};

struct page_table {
    uint32_t entries[PAGE_TABLE_ENTRIES];
};

void paging_init(void);
void *paging_alloc_page(void);
void paging_free_page(void *addr);
void paging_map_page(uint32_t virtual_addr, uint32_t physical_addr, uint32_t flags);
void paging_enable(void);

#endif
