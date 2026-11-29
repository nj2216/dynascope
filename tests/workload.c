#include <pthread.h>
#include <stdint.h>
#include <stdio.h>

static volatile uint64_t sink;

static void *worker(void *arg) {
    uint64_t seed = (uint64_t)(uintptr_t)arg + 1;
    uint64_t local_sum = 0;
    for (uint64_t i = 1; i < 100000; ++i) {
        seed = (seed * 33u) ^ (i + (seed >> 3));
        local_sum += (seed & 7u);
    }
    return (void *)(uintptr_t)local_sum;
}

int main(void) {
    pthread_t a, b;
    void *result_a = NULL, *result_b = NULL;
    int local[32] = {0};

    for (int i = 0; i < 32; ++i)
        local[i] = i * 3;

    if (pthread_create(&a, NULL, worker, (void *)(uintptr_t)1) != 0)
        return 1;
    if (pthread_create(&b, NULL, worker, (void *)(uintptr_t)2) != 0)
        return 1;

    for (int i = 0; i < 32; ++i)
        sink += (uint64_t)local[i];

    pthread_join(a, &result_a);
    pthread_join(b, &result_b);
    sink += (uint64_t)(uintptr_t)result_a;
    sink += (uint64_t)(uintptr_t)result_b;

    printf("workload complete: %llu\n", (unsigned long long)sink);
    return 0;
}
