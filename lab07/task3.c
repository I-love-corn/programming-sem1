#include <stdio.h>
#include <stdint.h>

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

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    size_t count = (size_t)size / sizeof(Server);

    size_t index = 0;
    if (scanf("%zu", &index) != 1 || index >= count) {
        fclose(file);
        return 1;
    }

    long offset = (long)(index * sizeof(Server));
    fseek(file, offset, SEEK_SET);

    Server rec;
    fread(&rec, sizeof(Server), 1, file);
    printf("%u %s %.2f %u %u\n", rec.rack, rec.ip, rec.cpu_load, rec.ram_gb, rec.online);

    scanf("%hu %15s %f %u %hhu", &rec.rack, rec.ip, &rec.cpu_load, &rec.ram_gb, &rec.online);

    fseek(file, offset, SEEK_SET);
    if (fwrite(&rec, sizeof(Server), 1, file) != 1) {
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}
