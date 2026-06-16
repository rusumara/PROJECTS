#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "timer.h"
#include "measure_latency.h"


double measure_internal_latency(size_t block_size, int repetitions)
{
    void **array = malloc(block_size * sizeof(void *));
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return -1.0;
    }

    //  Create an index array for randomization
    size_t *indices = malloc(block_size * sizeof(size_t));
    if (!indices) {
        fprintf(stderr, "Memory allocation failed\n");
        free(array);
        return -1.0;
    }

    // Fill indices 0..block_size-1
    for (size_t i = 0; i < block_size; i++) {
        indices[i] = i;
    }

    //  Shuffle indices (Fisher–Yates) to create a random permutation
    for (size_t i = block_size - 1; i > 0; i--) {
        size_t j = (size_t)rand() % (i + 1);
        size_t tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
    }

    //  Build a random linked ring in array:
    //    array[k] points to another element of array, forming a cycle
    for (size_t i = 0; i < block_size - 1; i++) {
        array[indices[i]] = &array[indices[i + 1]];
    }
    array[indices[block_size - 1]] = &array[indices[0]]; // close the ring

    //  p = array[0] (conceptually)
    void **p = &array[indices[0]];

    // Prevent compiler from optimizing away the loop
    volatile void *sink;

    //  Start timing
    double start = get_time_in_seconds();

    //  Dependent pointer chasing: p = *p, repeated
    for (int i = 0; i < repetitions; i++) {
        p = (void **)*p;   // follow pointer (random access in the ring)
    }

    //  End timing
    double end = get_time_in_seconds();
    sink = p; // use p so it isn't optimized away

    double total_time = end - start;
    if (total_time <= 0.0) {
        fprintf(stderr, "Measured time too small or invalid\n");
        free(indices);
        free(array);
        return -1.0;
    }

    // Average latency per access in nanoseconds
    double latency_ns = (total_time / repetitions) * 1e9;

    printf("Block Size: %zu pointers, Repetitions: %d\n",
           block_size, repetitions);
    printf("Total Time: %.6f seconds, Average Latency: %.2f ns/access\n",
           total_time, latency_ns);

    free(indices);
    free(array);

    return latency_ns;
}
