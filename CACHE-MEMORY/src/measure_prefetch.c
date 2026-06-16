#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "timer.h"


void measure_prefetch(size_t block_size,
                                  int repetitions,
                                  const size_t *stride_list,
                                  size_t num_strides)
{
    // Allocate array of ints
    int *array = malloc(block_size * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Initialize array with some data
    for (size_t i = 0; i < block_size; i++) {
        array[i] = (int)i;
    }

    printf("Prefetch Sensitivity Test\n");
    printf("Block size: %zu ints (%zu bytes), Repetitions: %d\n\n",
           block_size, block_size * sizeof(int), repetitions);

    for (size_t s = 0; s < num_strides; s++) {
        size_t stride = stride_list[s];

        if (stride == 0 || stride >= block_size) {
            printf("Stride %zu: skipped (invalid)\n", stride);
            continue;
        }

        volatile long long sum = 0;  // prevent optimization

        double start = get_time_in_seconds();

        for (int r = 0; r < repetitions; r++) {
            for (size_t i = 0; i < block_size; i += stride) {
                sum += array[i];  // memory access
            }
        }

        double end = get_time_in_seconds();
        double total_time = end - start;

        if (total_time <= 0.0) {
            printf("Stride %zu: measured time too small or invalid\n", stride);
            continue;
        }

        // Number of accesses: (block_size / stride) per repetition
        double accesses_per_rep = (double)(block_size / stride);
        double total_accesses   = accesses_per_rep * repetitions;

        double avg_time_per_access = total_time / total_accesses;   // seconds/access
        double avg_ns_per_access   = avg_time_per_access * 1e9;    // ns/access

        // Bandwidth: bytes / second
        double total_bytes = total_accesses * sizeof(int);
        double bandwidth_Bps  = total_bytes / total_time;
        double bandwidth_MBps = bandwidth_Bps / (1024.0 * 1024.0);

        printf("Stride: %6zu, Accesses: %10.0f, Time: %.6f s, "
               "Avg Latency: %.2f ns/access, Bandwidth: %.2f MB/s\n",
               stride, total_accesses, total_time,
               avg_ns_per_access, bandwidth_MBps);
    }

    free(array);
}
