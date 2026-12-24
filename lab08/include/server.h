#ifndef LAB08_SERVER_H
#define LAB08_SERVER_H

#include "config.h"
#include <stddef.h>

typedef struct {
    int id;
    int ram_gb;
    float cpu_load;
    unsigned char online;
} Server;

#define IS_OVERLOADED(cpu) ((cpu) > CPU_LOAD_LIMIT)

static inline int is_overloaded_inline(float cpu) {
    return cpu > CPU_LOAD_LIMIT;
}

int server_input(Server *s);
void server_print_row(const Server *s, size_t index);
void server_print_table(const Server *items, size_t count);

#endif
