#include <stdlib.h>
 #include <stdio.h> 
 #include "measure_copy.h" 
 #include "timer.h"

void measure_copy(size_t block_size, int repetitions) {
    char *src = malloc(block_size);
    char *dst = malloc(block_size);
    if (!src || !dst) {
        fprintf(stderr, "Memory allocation failed\n");
        free(src);
        free(dst);
        return;
    }
    for (size_t i = 0; i < block_size; i++) {
        src[i] = (char)i;
    }

    double start = get_time_in_seconds();
    for (int r = 0; r < repetitions; r++) {
        memcpy(dst, src, block_size);
    }
    double end = get_time_in_seconds();

    double time = end - start;
    double total_data = (double)block_size * repetitions;
    double bandwidth_MBps = total_data / time / (1024.0 * 1024.0);

    printf("Block Size: %zu bytes, Repetitions: %d, Time: %.6f s, Bandwidth: %.2f MB/s\n",
           block_size, repetitions, time, bandwidth_MBps);

    free(src);
    free(dst);
}
