#include "server.h"
#include "config.h"
#include <stdio.h>

static const char *status_label(unsigned char online) {
    return online ? "ONLINE" : "OFFLINE";
}

int server_input(Server *s) {
    if (!s) {
        return 0;
    }
    int online_flag = 1;
    printf("Server ID: ");
    if (scanf("%d", &s->id) != 1) {
        return 0;
    }
    printf("RAM (GB): ");
    if (scanf("%d", &s->ram_gb) != 1) {
        return 0;
    }
    printf("CPU load (%%): ");
    if (scanf("%f", &s->cpu_load) != 1) {
        return 0;
    }
    printf("Online (1/0): ");
    if (scanf("%d", &online_flag) != 1) {
        return 0;
    }
    s->online = (unsigned char)(online_flag != 0);
    return 1;
}

void server_print_row(const Server *s, size_t index) {
    if (!s) {
        return;
    }
    printf("%3zu | %5d | %6d GB | %7.2f%% | %s | %s\n",
           index,
           s->id,
           s->ram_gb,
           s->cpu_load,
           status_label(s->online),
           is_overloaded_inline(s->cpu_load) ? "OVERLOAD" : "OK");
}

void server_print_table(const Server *items, size_t count) {
    printf("  # |    ID |      RAM |      CPU | Status  | State\n");
    printf("----+-------+----------+----------+---------+---------\n");
    for (size_t i = 0; i < count; ++i) {
        server_print_row(&items[i], i);
    }
}
