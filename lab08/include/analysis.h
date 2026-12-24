#ifndef LAB08_ANALYSIS_H
#define LAB08_ANALYSIS_H

#include "server.h"
#include <stddef.h>

void analysis_filter_overloaded(const Server *items, size_t count);
void analysis_online_stats(const Server *items, size_t count);

#endif
