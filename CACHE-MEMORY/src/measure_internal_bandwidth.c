#include <stdio.h>
#include <stdlib.h>
#include "timer.h"
#include "measure_internal_bandwidth.h"

double measure_internal_bandwidth(size_t block_size, int  repetitions)
{
    int *array = malloc(block_size * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return -1.0;
    }

    for (size_t i = 0; i < block_size; i++) {
        array[i] = (int)i;
    }

    volatile long long warmup = 0;

    // Optional: warmup pass (not timed)
    for (size_t i = 0; i < block_size; i++) {
        warmup += array[i];
    }

    double start = get_time_in_seconds();

    for (size_t r = 0; r < repetitions; r++) {
        for (size_t i = 0; i < block_size; i++) {
            warmup += array[i];
        }
    }

    double end = get_time_in_seconds();

    free(array);

    double time = end - start;
    if (time <= 0.0) {
        fprintf(stderr, "Measured time too small or invalid\n");
        return -1.0;
    }

    double total_data = (double)block_size * sizeof(int) * (double)repetitions;
    
    double bandwidth = total_data / time;  // bytes per second
     printf("Block Size: %zu bytes, Repetitions: %d, Time: %.6f s, Bandwidth: %.2f MB/s\n",
           block_size * sizeof(int),   // convert ints → bytes
           repetitions,
           time,
           bandwidth / (1024.0 * 1024.0));   // convert B/s → MB/s
    return bandwidth;
}
