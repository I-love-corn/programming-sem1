#include <stdio.h>

#define LIMIT_VAL 90.0f
#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))
#define IS_OVERLOADED_BAD(cpu) cpu > LIMIT_VAL
#define IS_OVERLOADED(cpu) ((cpu) > LIMIT_VAL)

static inline int square_i(int x) {
    return x * x;
}

static inline int is_overloaded_i(float cpu) {
    return cpu > LIMIT_VAL;
}

static int next_value(void) {
    static int counter = 0;
    return ++counter;
}

static float next_cpu(void) {
    static float cpu = 80.0f;
    cpu += 15.0f;
    return cpu;
}

int main(void) {
    printf("SQUARE_BAD(2 + 3) = %d\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3) = %d\n", SQUARE(2 + 3));
    printf("SQUARE(next_value()) = %d\n", SQUARE(next_value()));
    printf("square_i(next_value()) = %d\n", square_i(next_value()));
    printf("IS_OVERLOADED_BAD(next_cpu()) = %d\n", IS_OVERLOADED_BAD(next_cpu()));
    printf("IS_OVERLOADED(next_cpu()) = %d\n", IS_OVERLOADED(next_cpu()));
    printf("is_overloaded_i(next_cpu()) = %d\n", is_overloaded_i(next_cpu()));
    return 0;
}
