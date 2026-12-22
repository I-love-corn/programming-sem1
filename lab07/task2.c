#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    char ip[16];
    float cpu_load;
    uint32_t ram_gb;
    uint16_t rack;
    uint8_t online;
} Server;

int main(void) {
    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return 1;
    }

    long size = ftell(file);
    if (size < 0 || (size_t)size % sizeof(Server) != 0) {
        fclose(file);
        return 1;
    }

    size_t count = (size_t)size / sizeof(Server);
    Server *arr = malloc(count * sizeof(Server));
    if (arr == NULL) {
        fclose(file);
        return 1;
    }

    rewind(file);
    size_t read_count = fread(arr, sizeof(Server), count, file);
    if (read_count != count) {
        free(arr);
        arr = NULL;
        fclose(file);
        return 1;
    }

    uint64_t ram_sum = 0;
    printf("%-6s %-16s %-10s %-8s %-8s\n", "Rack", "IP", "CPU", "RAM", "Online");
    for (size_t i = 0; i < count; ++i) {
        printf("%-6u %-16s %-10.2f %-8u %-8u\n",
               arr[i].rack, arr[i].ip, arr[i].cpu_load, arr[i].ram_gb, arr[i].online);
        ram_sum += arr[i].ram_gb;
    }

    printf("\nCPU > 90%%:\n");
    for (size_t i = 0; i < count; ++i) {
        if (arr[i].cpu_load > 90.0f) {
            printf("Rack %u %s %.2f%%\n", arr[i].rack, arr[i].ip, arr[i].cpu_load);
        }
    }

    double avg_ram = count > 0 ? (double)ram_sum / (double)count : 0.0;
    printf("AVG RAM: %.2f\n", avg_ram);

    free(arr);
    arr = NULL;
    fclose(file);
    return 0;
}
