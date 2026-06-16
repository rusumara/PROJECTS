#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "timer.h"

double measure_tlb(size_t num_pages, size_t page_size, int repetitions)
{
    size_t total_bytes = num_pages * page_size;

    // Allocate contiguous memory
    char *region = (char *)malloc(total_bytes);
    if (!region) {
        fprintf(stderr, "Memory allocation of %zu bytes failed\n", total_bytes);
        return -1.0;
    }

    // Index array for shuffling page order
    size_t *indices = (size_t *)malloc(num_pages * sizeof(size_t));
    if (!indices) {
        fprintf(stderr, "Index allocation failed\n");
        free(region);
        return -1.0;
    }

    for (size_t i = 0; i < num_pages; i++) {
        indices[i] = i;
    }

    //  Fisher–Yates shuffle of page indices
    for (size_t i = num_pages - 1; i > 0; i--) {
        size_t j = (size_t)rand() % (i + 1);
        size_t tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
    }

    //  Build a random pointer ring:
    //    At the start of each page, store a pointer to the next page.
    for (size_t k = 0; k < num_pages - 1; k++) {
        void **this_page = (void **)(region + indices[k] * page_size);
        void **next_page = (void **)(region + indices[k + 1] * page_size);
        *this_page = next_page;
    }
    // Last page points back to the first
    {
        void **last_page  = (void **)(region + indices[num_pages - 1] * page_size);
        void **first_page = (void **)(region + indices[0] * page_size);
        *last_page = first_page;
    }

    // Initial pointer: p = array[0]-style
    void **p = (void **)(region + indices[0] * page_size);
    volatile void *sink;

    // Optional warmup: walk some steps to bring pages into memory
    for (int i = 0; i < 1000 && i < repetitions; i++) {
        p = (void **)*p;
    }

    // Reset p after warmup
    p = (void **)(region + indices[0] * page_size);

    // Measure dependent pointer chasing
    double start = get_time_in_seconds();

    for (int i = 0; i < repetitions; i++) {
        p = (void **)*p;   // p = *p; dependent access
    }

    double end = get_time_in_seconds();
    sink = p; // prevent optimization

    double total_time = end - start;
    if (total_time <= 0.0) {
        fprintf(stderr, "Measured time too small or invalid\n");
        free(indices);
        free(region);
        return -1.0;
    }

    double avg_time_per_access = total_time / repetitions; // seconds/access
    double avg_latency_ns      = avg_time_per_access * 1e9;

    printf("TLB Latency Test:\n");
    printf("  Pages: %zu, Page size: %zu bytes, Total: %zu MB\n",
           num_pages, page_size, total_bytes / (1024 * 1024));
    printf("  Repetitions: %d\n", repetitions);
    printf("  Total time: %.6f s, Avg latency: %.2f ns/access\n",
           total_time, avg_latency_ns);

    free(indices);
    free(region);

    return avg_latency_ns;
}
