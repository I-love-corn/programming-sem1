#ifndef LAB08_CONFIG_H
#define LAB08_CONFIG_H

#define DB_FILENAME "servers.bin"
#define MAX_RECORDS 128
#define CPU_LOAD_DEFAULT 90.0f
#define CPU_LOAD_STRICT 75.0f

#ifdef STRICT_MODE
#define CPU_LOAD_LIMIT CPU_LOAD_STRICT
#else
#define CPU_LOAD_LIMIT CPU_LOAD_DEFAULT
#endif

#ifdef DEBUG
#include <stdio.h>
#define LOG_DEBUG(...)                                                \
    do {                                                              \
        fprintf(stderr, "[DEBUG %s:%d] ", __FILE__, __LINE__);       \
        fprintf(stderr, __VA_ARGS__);                                 \
        fputc('\n', stderr);                                          \
    } while (0)
#else
#define LOG_DEBUG(...) ((void)0)
#endif

#endif
