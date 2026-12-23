
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    char ip[16];
    float cpu_load;
    uint32_t ram_gb;
    uint16_t rack;
    uint8_t online;
} Server;

int main(void) {
    FILE *file = fopen("database.bin", "rb+");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    long size = ftell(file);
    if (size <= 0 || size % (long)sizeof(Server) != 0) {
        printf("Invalid or empty database file.\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)(size / sizeof(Server));

    size_t index;
    printf("Enter record index (0-%zu): ", count - 1);

    if (scanf("%zu", &index) != 1 || index >= count) {
        printf("Invalid index.\n");
        fclose(file);
        return 1;
    }

    long offset = (long)(index * sizeof(Server));

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    Server rec;

    if (fread(&rec, sizeof(Server), 1, file) != 1) {
        perror("fread");
        fclose(file);
        return 1;
    }

    printf("Current record:\n");
    printf("Rack: %" PRIu16 "\n", rec.rack);
    printf("IP: %s\n", rec.ip);
    printf("CPU: %.2f\n", rec.cpu_load);
    printf("RAM: %" PRIu32 "\n", rec.ram_gb);
    printf("Online: %" PRIu8 "\n", rec.online);

    printf("\nEnter new values (rack IP CPU RAM online):\n");

    if (scanf("%" SCNu16 " %15s %f %" SCNu32 " %" SCNu8,
              &rec.rack, rec.ip, &rec.cpu_load,
              &rec.ram_gb, &rec.online) != 5 ||
        !isfinite(rec.cpu_load)) {
        printf("Invalid input.\n");
        fclose(file);
        return 1;
    }

    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    if (fwrite(&rec, sizeof(Server), 1, file) != 1) {
        perror("fwrite");
        fclose(file);
        return 1;
    }

    if (fflush(file) != 0) {
        perror("fflush");
        fclose(file);
        return 1;
    }

    printf("Record updated successfully.\n");

    if (fclose(file) != 0) {
        perror("fclose");
        return 1;
    }

    return 0;
}
