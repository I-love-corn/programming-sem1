#ifndef LAB08_STORAGE_H
#define LAB08_STORAGE_H

#include "server.h"
#include <stddef.h>

extern unsigned g_io_ops;

int storage_save_all(const char *filename, const Server *items, size_t count);
Server *storage_load_all(const char *filename, size_t *out_count);
int storage_update_at(const char *filename, size_t index, const Server *item);
unsigned storage_error_count(void);

#endif
