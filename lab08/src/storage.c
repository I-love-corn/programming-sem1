#include "storage.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>

unsigned g_io_ops = 0;
static unsigned s_error_count = 0;

static FILE *open_with_log(const char *filename, const char *mode) {
    FILE *fp = fopen(filename, mode);
    ++g_io_ops;
    if (!fp) {
        ++s_error_count;
        LOG_DEBUG("open failed '%s' (%s), errors=%u",
                  filename, mode, s_error_count);
    }
    return fp;
}

int storage_save_all(const char *filename, const Server *items, size_t count) {
    if (!filename || (!items && count > 0)) {
        return 0;
    }
    FILE *fp = open_with_log(filename, "wb");
    if (!fp) {
        return 0;
    }
    size_t written = fwrite(items, sizeof(Server), count, fp);
    ++g_io_ops;
    fclose(fp);
    LOG_DEBUG("saved %zu/%zu records to '%s'", written, count, filename);
    return written == count;
}

Server *storage_load_all(const char *filename, size_t *out_count) {
    if (out_count) {
        *out_count = 0;
    }
    if (!filename || !out_count) {
        return NULL;
    }
    FILE *fp = open_with_log(filename, "rb");
    if (!fp) {
        return NULL;
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }
    long size = ftell(fp);
    rewind(fp);
    if (size <= 0 || (size % (long)sizeof(Server)) != 0) {
        fclose(fp);
        return NULL;
    }
    size_t count = (size_t)size / sizeof(Server);
    Server *buf = malloc((size_t)size);
    if (!buf) {
        fclose(fp);
        return NULL;
    }
    size_t read_n = fread(buf, sizeof(Server), count, fp);
    ++g_io_ops;
    fclose(fp);
    LOG_DEBUG("loaded %zu/%zu records from '%s'", read_n, count, filename);
    if (read_n != count) {
        free(buf);
        return NULL;
    }
    *out_count = count;
    return buf;
}

int storage_update_at(const char *filename, size_t index, const Server *item) {
    if (!filename || !item) {
        return 0;
    }
    FILE *fp = open_with_log(filename, "rb+");
    if (!fp) {
        return 0;
    }
    long offset = (long)(index * sizeof(Server));
    if (fseek(fp, offset, SEEK_SET) != 0) {
        fclose(fp);
        return 0;
    }
    size_t written = fwrite(item, sizeof(Server), 1, fp);
    ++g_io_ops;
    fclose(fp);
    LOG_DEBUG("updated index %zu at offset %ld (written=%zu)", index, offset, written);
    return written == 1;
}

unsigned storage_error_count(void) {
    return s_error_count;
}
