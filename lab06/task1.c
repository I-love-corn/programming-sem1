#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t n = 0;
    printf("Enter array size N: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        fprintf(stderr, "Error: invalid array size N.\n");
        return 1;
    }

    int *arr = (int *)calloc(n, sizeof(*arr));
    if (arr == NULL) {
        fprintf(stderr, "Error: memory allocation failed (out of RAM).\n");
        return 1;
    }

    printf("Enter %zu integer elements:\n", n);
    for (size_t i = 0; i < n; ++i) {
        printf("arr[%zu] = ", i);
        if (scanf("%d", &arr[i]) != 1) {
            fprintf(stderr, "Error: invalid input at index %zu.\n", i);
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    int first = arr[0];
    size_t divisible_count = 0;

    if (first == 0) {
        printf("Warning: first element is 0, division check is skipped to avoid division by zero.\n");
    } else {
        for (size_t i = 0; i < n; ++i) {
            if (arr[i] % first == 0) {
                divisible_count++;
            }
        }
    }

    printf("First element: %d\n", first);
    printf("Elements divisible by first element without remainder: %zu\n", divisible_count);

    free(arr);
    arr = NULL;

    return 0;
}