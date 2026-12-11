#include <stdio.h>
#include <stdlib.h>

static void free_pascal_triangle(unsigned long long **triangle, size_t rows) {
    if (triangle == NULL) {
        return;
    }
    for (size_t i = 0; i < rows; ++i) {
        free(triangle[i]);
        triangle[i] = NULL;
    }
    free(triangle);
}

int main(void) {
    size_t rows = 0;
    printf("Enter number of rows for Pascal's triangle: ");
    if (scanf("%zu", &rows) != 1 || rows == 0) {
        fprintf(stderr, "Error: invalid number of rows.\n");
        return 1;
    }

    unsigned long long **triangle = (unsigned long long **)malloc(rows * sizeof(*triangle));
    if (triangle == NULL) {
        fprintf(stderr, "Error: failed to allocate row pointers.\n");
        return 1;
    }

    for (size_t i = 0; i < rows; ++i) {
        triangle[i] = NULL;
    }

    for (size_t i = 0; i < rows; ++i) {
        size_t cols = i + 1;
        triangle[i] = (unsigned long long *)malloc(cols * sizeof(*triangle[i]));
        if (triangle[i] == NULL) {
            fprintf(stderr, "Error: failed to allocate row %zu.\n", i);
            free_pascal_triangle(triangle, rows);
            triangle = NULL;
            return 1;
        }

        triangle[i][0] = 1ULL;
        triangle[i][cols - 1] = 1ULL;

        for (size_t j = 1; j < cols - 1; ++j) {
            triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
        }
    }

    printf("\nPascal's triangle (%zu rows):\n", rows);
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j <= i; ++j) {
            printf("%llu", triangle[i][j]);
            if (j < i) {
                printf(" ");
            }
        }
        printf("\n");
    }


    free_pascal_triangle(triangle, rows);
    triangle = NULL;

    return 0;
}