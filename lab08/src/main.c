#include "config.h"
#include "server.h"
#include "storage.h"
#include "analysis.h"
#include <stdio.h>
#include <stdlib.h>

static void print_menu(void) {
    printf("\n1. Create db\n");
    printf("2. List db\n");
    printf("3. Filter overloaded\n");
    printf("4. Update record\n");
    printf("5. Online stats\n");
    printf("0. Exit\n");
    printf("Choice: ");
}

int main(void) {
    int choice = -1;
    while (choice != 0) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            break;
        }
        switch (choice) {
            case 1: {
                size_t n = 0;
                printf("Count (max %d): ", MAX_RECORDS);
                if (scanf("%zu", &n) != 1 || n > MAX_RECORDS) {
                    break;
                }
                Server *arr = calloc(n ? n : 1, sizeof(Server));
                if (!arr) {
                    break;
                }
                for (size_t i = 0; i < n; ++i) {
                    server_input(&arr[i]);
                }
                storage_save_all(DB_FILENAME, arr, n);
                free(arr);
                break;
            }
            case 2: {
                size_t count = 0;
                Server *arr = storage_load_all(DB_FILENAME, &count);
                if (!arr) {
                    printf("Load failed.\n");
                    break;
                }
                server_print_table(arr, count);
                free(arr);
                break;
            }
            case 3: {
                size_t count = 0;
                Server *arr = storage_load_all(DB_FILENAME, &count);
                if (!arr) {
                    printf("DB unavailable.\n");
                    break;
                }
                analysis_filter_overloaded(arr, count);
                free(arr);
                break;
            }
            case 4: {
                size_t idx = 0;
                Server updated;
                printf("Index: ");
                if (scanf("%zu", &idx) != 1) {
                    break;
                }
                if (server_input(&updated)) {
                    storage_update_at(DB_FILENAME, idx, &updated);
                }
                break;
            }
            case 5: {
                size_t count = 0;
                Server *arr = storage_load_all(DB_FILENAME, &count);
                if (!arr) {
                    printf("DB unavailable.\n");
                    break;
                }
                analysis_online_stats(arr, count);
                free(arr);
                break;
            }
            case 0:
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }
    printf("IO ops: %u, open errors: %u\n",
           g_io_ops, storage_error_count());
    return 0;
}
