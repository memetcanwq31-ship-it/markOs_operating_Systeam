#include <stdint.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000
#define PIC1_COMMAND 0x20
#define PIC1_DATA 0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA 0xA1
#define KBD_DATA_PORT 0x60
#define KBD_STATUS_PORT 0x64
#define IDT_ENTRIES 256

static volatile uint16_t *video = (volatile uint16_t *)VGA_MEMORY;
static int cursor_x = 0;
static int cursor_y = 0;
static char shell_buffer[128];
static int shell_len = 0;

extern void gdt_flush(uint32_t ptr);
extern void load_idt(uint32_t ptr);
extern void irq0(void);
extern void irq1(void);
extern void irq2(void);
extern void irq3(void);
extern void irq4(void);
extern void irq5(void);
extern void irq6(void);
extern void irq7(void);
extern void irq8(void);
extern void irq9(void);
extern void irq10(void);
extern void irq11(void);
extern void irq12(void);
extern void irq13(void);
extern void irq14(void);
extern void irq15(void);

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

struct idt_entry {
    uint16_t base_lo;
    uint16_t sel;
    uint8_t always0;
    uint8_t flags;
    uint16_t base_hi;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct gdt_entry gdt_entries[3];
static struct gdt_ptr gdt_pointer;
static struct idt_entry idt_entries[IDT_ENTRIES];
static struct idt_ptr idt_pointer;

static void outb(uint16_t port, uint8_t value) {
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static void put_char(int x, int y, char c, uint8_t color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) {
        return;
    }
    video[y * VGA_WIDTH + x] = (uint16_t)((uint8_t)c | ((uint16_t)color << 8));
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
            if (cursor_y >= VGA_HEIGHT) {
                cursor_y = 0;
            }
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

static void set_gdt_entry(struct gdt_entry *entry, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity) {
    entry->limit_low = (uint16_t)(limit & 0xFFFF);
    entry->base_low = (uint16_t)(base & 0xFFFF);
    entry->base_middle = (uint8_t)((base >> 16) & 0xFF);
    entry->access = access;
    entry->granularity = (uint8_t)((limit >> 16) & 0x0F);
    entry->granularity |= granularity & 0xF0;
    entry->base_high = (uint8_t)((base >> 24) & 0xFF);
}

static void gdt_init(void) {
    set_gdt_entry(&gdt_entries[0], 0, 0, 0, 0);
    set_gdt_entry(&gdt_entries[1], 0, 0xFFFFFFFF, 0x9A, 0xCF);
    set_gdt_entry(&gdt_entries[2], 0, 0xFFFFFFFF, 0x92, 0xCF);

    gdt_pointer.limit = (uint16_t)(sizeof(gdt_entries) - 1);
    gdt_pointer.base = (uint32_t)&gdt_entries;

    gdt_flush((uint32_t)&gdt_pointer);
}

static void set_idt_gate(struct idt_entry *idt, uint8_t num, uint32_t base, uint8_t flags) {
    idt[num].base_lo = base & 0xFFFF;
    idt[num].sel = 0x08;
    idt[num].always0 = 0;
    idt[num].flags = flags;
    idt[num].base_hi = (base >> 16) & 0xFFFF;
}

static void idt_init(void) {
    for (int i = 0; i < IDT_ENTRIES; i++) {
        idt_entries[i].base_lo = 0;
        idt_entries[i].sel = 0;
        idt_entries[i].always0 = 0;
        idt_entries[i].flags = 0;
        idt_entries[i].base_hi = 0;
    }

    set_idt_gate(idt_entries, 0x20, (uint32_t)irq0, 0x8E);
    set_idt_gate(idt_entries, 0x21, (uint32_t)irq1, 0x8E);
    set_idt_gate(idt_entries, 0x22, (uint32_t)irq2, 0x8E);
    set_idt_gate(idt_entries, 0x23, (uint32_t)irq3, 0x8E);
    set_idt_gate(idt_entries, 0x24, (uint32_t)irq4, 0x8E);
    set_idt_gate(idt_entries, 0x25, (uint32_t)irq5, 0x8E);
    set_idt_gate(idt_entries, 0x26, (uint32_t)irq6, 0x8E);
    set_idt_gate(idt_entries, 0x27, (uint32_t)irq7, 0x8E);
    set_idt_gate(idt_entries, 0x28, (uint32_t)irq8, 0x8E);
    set_idt_gate(idt_entries, 0x29, (uint32_t)irq9, 0x8E);
    set_idt_gate(idt_entries, 0x2A, (uint32_t)irq10, 0x8E);
    set_idt_gate(idt_entries, 0x2B, (uint32_t)irq11, 0x8E);
    set_idt_gate(idt_entries, 0x2C, (uint32_t)irq12, 0x8E);
    set_idt_gate(idt_entries, 0x2D, (uint32_t)irq13, 0x8E);
    set_idt_gate(idt_entries, 0x2E, (uint32_t)irq14, 0x8E);
    set_idt_gate(idt_entries, 0x2F, (uint32_t)irq15, 0x8E);

    idt_pointer.limit = sizeof(struct idt_entry) * IDT_ENTRIES - 1;
    idt_pointer.base = (uint32_t)idt_entries;
    load_idt((uint32_t)&idt_pointer);
}

static void pic_remap(void) {
    outb(PIC1_COMMAND, 0x11);
    outb(PIC2_COMMAND, 0x11);
    outb(PIC1_DATA, 0x20);
    outb(PIC2_DATA, 0x28);
    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);
    outb(PIC1_DATA, 0x01);
    outb(PIC2_DATA, 0x01);
    outb(PIC1_DATA, 0x00);
    outb(PIC2_DATA, 0x00);
}

static void keyboard_init(void) {
    outb(0x21, 0xFD);
    outb(0xA1, 0xFF);
}

static void shell_clear(void) {
    clear_screen();
    print_string("MarkOS shell ready\n");
}

static int strcmp(const char *a, const char *b) {
    while (*a && *b && *a == *b) {
        a++;
        b++;
    }
    return *a - *b;
}

static int strncmp(const char *a, const char *b, int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) return a[i] - b[i];
        if (a[i] == '\0') return 0;
    }
    return 0;
}

static void shell_exec(char *cmd) {
    if (cmd[0] == '\0') return;

    if (strcmp(cmd, "help") == 0) {
        print_string("Commands: help | info | clear | echo | ls | reboot\n");
    } else if (strcmp(cmd, "info") == 0) {
        print_string("MarkOS 2026.0.3\nLinux-free Open Source OS\n");
    } else if (strcmp(cmd, "clear") == 0) {
        shell_clear();
    } else if (strcmp(cmd, "ls") == 0) {
        print_string("boot  kernel  tools  pkg  docs  shell\n");
    } else if (strcmp(cmd, "reboot") == 0) {
        print_string("Reboot requested\n");
    } else if (strncmp(cmd, "echo ", 5) == 0) {
        print_string(cmd + 5);
        print_string("\n");
    } else {
        print_string("Unknown command: ");
        print_string(cmd);
        print_string("\n");
    }
}

static void shell_prompt(void) {
    print_string("markos> ");
}

static void process_input(void) {
    if (shell_len == 0) return;
    shell_buffer[shell_len] = '\0';
    shell_exec(shell_buffer);
    shell_len = 0;
    shell_prompt();
}

static unsigned char keyboard_map[128] = {
    0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', '\t',
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0, 'a', 's',
    'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\', 'z', 'x', 'c', 'v',
    'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0
};

static void keyboard_handler(uint8_t scan_code) {
    if (scan_code == 0x1C) {
        process_input();
        return;
    }

    if (scan_code & 0x80) {
        return;
    }

    if (scan_code >= 128) {
        return;
    }

    char ch = (char)keyboard_map[scan_code];
    if (ch == '\b') {
        if (shell_len > 0) {
            shell_len--;
            print_string("\b ");
        }
        return;
    }

    if (ch == '\n' || ch == '\r') {
        process_input();
        return;
    }

    if (ch != 0) {
        if (shell_len >= (int)(sizeof(shell_buffer) - 1)) {
            return;
        }
        shell_buffer[shell_len++] = ch;
        put_char(cursor_x, cursor_y, ch, 0x0A);
        cursor_x++;
    }
}

void irq_handler(uint32_t irq) {
    if (irq == 0x21) {
        uint8_t scan = inb(KBD_DATA_PORT);
        keyboard_handler(scan);
    }

    if (irq >= 8) {
        outb(PIC2_COMMAND, 0x20);
    }
    outb(PIC1_COMMAND, 0x20);
}

void kmain(void) {
    clear_screen();
    print_string("========================================\n");
    print_string("   MarkOS 2026.0.3\n");
    print_string("   Linux-free, Open Source OS\n");
    print_string("========================================\n\n");

    gdt_init();
    idt_init();
    pic_remap();
    keyboard_init();
    __asm__ volatile("sti");

    print_string("[OK] GDT initialized\n");
    print_string("[OK] IDT initialized\n");
    print_string("[OK] PIC remapped\n");
    print_string("[OK] Keyboard ready\n\n");

    shell_clear();
    shell_prompt();

    for (;;) {
        __asm__ volatile("hlt");
    }
}
