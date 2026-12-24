#include "analysis.h"
#include <stdio.h>

static int is_online(const Server *s) {
    return s && s->online != 0;
}

void analysis_filter_overloaded(const Server *items, size_t count) {
    size_t found = 0;
    printf("Overloaded servers:\n");
    for (size_t i = 0; i < count; ++i) {
        if (is_overloaded_inline(items[i].cpu_load)) {
            server_print_row(&items[i], i);
            ++found;
        }
    }
    if (found == 0) {
        printf("No overloaded servers.\n");
    }
}

void analysis_online_stats(const Server *items, size_t count) {
    size_t online_count = 0;
    long long total_ram = 0;
    for (size_t i = 0; i < count; ++i) {
        if (is_online(&items[i])) {
            ++online_count;
            total_ram += items[i].ram_gb;
        }
    }
    printf("Online servers: %zu, total RAM: %lld GB\n", online_count, total_ram);
}
