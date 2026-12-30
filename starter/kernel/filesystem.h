#ifndef MARKOS_FILESYSTEM_H
#define MARKOS_FILESYSTEM_H

#include <stdint.h>

#define MARKOS_FS_MAX_FILES 64
#define MARKOS_FS_NAME_LEN 24

struct fs_file {
    char name[MARKOS_FS_NAME_LEN];
    uint32_t size;
    uint32_t start_sector;
    uint8_t used;
};

struct fs_table {
    struct fs_file files[MARKOS_FS_MAX_FILES];
    int count;
};

void fs_init(void);
int fs_create_file(const char *name, uint32_t size, uint32_t start_sector);
int fs_open_file(const char *name);
int fs_read_file(const char *name, char *buffer, uint32_t max_size);
int fs_write_file(const char *name, const char *buffer, uint32_t size);

#endif
