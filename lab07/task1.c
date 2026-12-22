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
    Server servers[5] = {
        {"10.0.1.10", 94.5f, 128, 1, 1},
        {"10.0.1.11", 42.0f, 64, 1, 1},
        {"10.0.2.20", 97.2f, 256, 2, 1},
        {"10.0.3.30", 12.0f, 32, 3, 0},
        {"10.0.4.40", 91.0f, 192, 4, 1}
    };

    printf("sizeof(Server) = %zu\n", sizeof(Server));

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    size_t written = fwrite(servers, sizeof(Server), 5, file);
    if (written != 5) {
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}
