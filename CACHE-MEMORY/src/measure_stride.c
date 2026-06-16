#include <stdlib.h>
#include <stdio.h>
#include "measure_stride.h"
#include "timer.h"

void measure_stride(size_t block_size, int repetitions, int stride) {
    int *array = malloc(block_size * sizeof(int)); //allocate an array
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    for (size_t i = 0; i < block_size; i++)
        array[i] = 1;   // initialize the array

    int sum = 0;

    double start = get_time_in_seconds();

    for (int r = 0; r < repetitions; r++) {
        for (size_t i = 0; i < block_size; i += stride) { // access with given stride
            sum += array[i];
        }
    }

    double end = get_time_in_seconds();
    double time = end - start;

    // approximate cycles if CPU ~3 GHz
    double accesses = (double)(block_size / stride) * repetitions; // total number of accesses
    double avg_cycles = time / accesses * 3.0e9; // average cycles per access

    printf("Block Size: %zu, Stride: %d, Repetitions: %d\n", block_size, stride, repetitions);
    printf("Total Time: %.6f sec, Avg Cycles per Access: %.2f\n",
           time, avg_cycles);

    free(array);
}
