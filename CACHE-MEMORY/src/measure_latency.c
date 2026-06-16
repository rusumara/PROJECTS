#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "timer.h"
#include "measure_latency.h"

double measure_latency(size_t block_size, int repetitions) {
    // Allocate array of pointers
    void **array = malloc(block_size * sizeof(void *));
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return -1.0;
    }

    size_t *indices = malloc(block_size * sizeof(size_t));
    if (!indices) {
        fprintf(stderr, "Memory allocation failed\n");
        free(array);
        return -1.0;
    }

    // init indices
    for (size_t i = 0; i < block_size; i++) {
        indices[i] = i;
    }

    // Fisher–Yates shuffle
    for (size_t i = block_size - 1; i > 0; i--) {
        size_t j = (size_t)rand() % (i + 1);
        size_t tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
    }

    // Build a random ring in array
    for (size_t i = 0; i < block_size - 1; i++) {
        array[indices[i]] = &array[indices[i + 1]];
    }
    array[indices[block_size - 1]] = &array[indices[0]];

    void **p = &array[indices[0]];
    volatile void *sink;

    // Optional warmup
    for (int i = 0; i < 1000 && i < repetitions; i++) {
        p = (void **)*p;
    }

    p = &array[indices[0]];

    double start = get_time_in_seconds();

    for (int i = 0; i < repetitions; i++) {
        p = (void **)*p;   // dependent pointer chase
    }

    double end = get_time_in_seconds();
    sink = p; // prevent optimization

    double total_time = end - start;
    if (total_time <= 0.0) {
        fprintf(stderr, "Measured time too small or invalid\n");
        free(indices);
        free(array);
        return -1.0;
    }

    double latency_ns = (total_time / repetitions) * 1e9;

    printf("Block Size: %zu pointers, Repetitions: %d\n",
           block_size, repetitions);
    printf("Total Time: %.9f seconds, Average Latency: %.2f ns\n",
           total_time, latency_ns);

    free(indices);
    free(array);

    return latency_ns;
}
