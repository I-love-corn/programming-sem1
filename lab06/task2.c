#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const size_t initial_capacity = 5;
    const size_t step_capacity = 5;

    size_t capacity = initial_capacity;
    size_t count = 0;

    double *buf = (double *)malloc(capacity * sizeof(*buf));
    if (buf == NULL) {
        fprintf(stderr, "Error: initial memory allocation failed (out of RAM).\n");
        return 1;
    }

    printf("Enter double numbers (enter a negative number to stop):\n");

    while (1) {
        double value = 0.0;
        printf("Value #%zu: ", count + 1);
        if (scanf("%lf", &value) != 1) {
            fprintf(stderr, "Error: invalid numeric input.\n");
            free(buf);
            buf = NULL;
            return 1;
        }

        if (value < 0.0) {
            break;
        }

        if (count == capacity) {
            size_t new_capacity = capacity + step_capacity;
            double *tmp = (double *)realloc(buf, new_capacity * sizeof(*tmp));
            if (tmp == NULL) {
                fprintf(stderr, "Error: realloc failed (out of RAM). Freeing existing buffer.\n");
                free(buf);
                buf = NULL;
                return 1;
            }
            buf = tmp;
            capacity = new_capacity;
        }

        buf[count] = value;
        count++;
    }

    printf("\nFinal count of stored elements: %zu (allocated capacity: %zu)\n", count, capacity);
    printf("Stored elements:\n");
    for (size_t i = 0; i < count; ++i) {
        printf("buf[%zu] = %.4f\n", i, buf[i]);
    }

    free(buf);
    buf = NULL;

    return 0;
}
