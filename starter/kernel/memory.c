#include "memory.h"

#define MEMORY_START 0x00200000u
#define MEMORY_SIZE 0x00800000u
#define MEMORY_PAGE_COUNT (MEMORY_SIZE / MARKOS_PAGE_SIZE)

static uint8_t page_bitmap[MEMORY_PAGE_COUNT / 8u];
static uint32_t free_page_count;

static void bitmap_set(uint32_t page, uint32_t used) {
    uint32_t byte = page / 8u;
    uint32_t bit = page % 8u;
    if (used) {
        page_bitmap[byte] |= (uint8_t)(1u << bit);
    } else {
        page_bitmap[byte] &= (uint8_t)~(1u << bit);
    }
}

static uint32_t bitmap_is_used(uint32_t page) {
    uint32_t byte = page / 8u;
    uint32_t bit = page % 8u;
    return (page_bitmap[byte] & (uint8_t)(1u << bit)) != 0;
}

void memory_init(void) {
    for (uint32_t i = 0; i < sizeof(page_bitmap); i++) {
        page_bitmap[i] = 0;
    }
    free_page_count = MEMORY_PAGE_COUNT;
}

void *memory_alloc_page(void) {
    if (free_page_count == 0) {
        return (void *)0;
    }

    for (uint32_t page = 0; page < MEMORY_PAGE_COUNT; page++) {
        if (!bitmap_is_used(page)) {
            bitmap_set(page, 1);
            free_page_count--;
            return (void *)(MEMORY_START + page * MARKOS_PAGE_SIZE);
        }
    }
    return (void *)0;
}

void memory_free_page(void *address) {
    uint32_t value = (uint32_t)address;
    if (value < MEMORY_START || value >= MEMORY_START + MEMORY_SIZE) {
        return;
    }
    uint32_t page = (value - MEMORY_START) / MARKOS_PAGE_SIZE;
    if (bitmap_is_used(page)) {
        bitmap_set(page, 0);
        free_page_count++;
    }
}

uint32_t memory_total_pages(void) {
    return MEMORY_PAGE_COUNT;
}

uint32_t memory_free_pages(void) {
    return free_page_count;
}
