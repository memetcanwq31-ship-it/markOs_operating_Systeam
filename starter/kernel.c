#include <stddef.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

static volatile unsigned short *video = (volatile unsigned short *)VGA_MEMORY;
static int cursor_x = 0;
static int cursor_y = 0;

static void put_char(int x, int y, char c, unsigned char color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) {
        return;
    }
    video[y * VGA_WIDTH + x] = (unsigned short)((unsigned char)c | ((unsigned short)color << 8));
}

static void clear_screen(void) {
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            put_char(x, y, ' ', 0x0F);
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

static void print_string(const char *text) {
    while (*text) {
        if (*text == '\n') {
            cursor_x = 0;
            cursor_y++;
        } else {
            if (cursor_x >= VGA_WIDTH) {
                cursor_x = 0;
                cursor_y++;
            }
            if (cursor_y >= VGA_HEIGHT) {
                cursor_y = 0;
            }
            put_char(cursor_x, cursor_y, *text, 0x0A);
            cursor_x++;
        }
        text++;
    }
}

void kmain(void) {
    clear_screen();
    print_string("========================================\n");
    print_string("MarkOS 2026.0.1\n");
    print_string("Live kernel bootstrap\n");
    print_string("Linux-free, Open Source, C + Assembly\n");
    print_string("Boot complete.\n");
    print_string("========================================\n");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
