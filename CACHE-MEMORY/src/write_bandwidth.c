#include <stdlib.h>
#include <stdio.h>
#include "write_bandwidth.h"
#include "timer.h"



void measure_write_bandwidth(size_t data_size, int repetitions) {
    int *dst = (int *)malloc(data_size * sizeof(int)); //allocate destination array
    if(!dst) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    double start = get_time_in_seconds();
    for(int r=0;r<repetitions;r++) {
        for(size_t i =0 ; i<data_size ;i++) {
            dst[i] = i; //write to the array
        }
    
    }
    double end = get_time_in_seconds();
    double time = end - start;
    double total_data = (double)data_size * sizeof(int) * repetitions; // how many bytes were written
    double bandwidth = total_data / time / (1024.0 * 1024.0); // in MB/s
    printf("Data Size: %zu bytes, Repetitions: %d, Time: %.6f seconds, Write Bandwidth: %.2f MB/s\n",
           data_size * sizeof(int), repetitions, time, bandwidth);
    free((void*)dst);
}