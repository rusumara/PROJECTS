#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "timer.h"
#include "write_bandwidth.h"
#include "measure_latency.h"
#include "measure_stride.h"
#include "measure_copy.h"
#include "measure_matrix_mul.h"
#include "measure_internal_bandwidth.h"
#include "measure_internal_latency.h"
#include "measure_prefetch.h"
#include "measure_tlb.h"

void run_bandwidth_menu(void) {
    printf("\n=== BANDWIDTH TESTS ===\n");
    printf("Write Bandwidth Tests:\n");

    printf("\n[1] Measure L1 bandwidth\n");
    measure_write_bandwidth(2048, 50000);              // 16 KB

    printf("\n[2] Measure L2 bandwidth\n");
    measure_write_bandwidth(32768, 20000);             // 256 KB

    printf("\n[3] Measure L3 bandwidth\n");
    measure_write_bandwidth(2097152, 2000);            // 16 MB

    printf("\n[4] Measure DRAM bandwidth\n");
    measure_write_bandwidth(33554432, 200);            // 256 MB

    printf("\n[5] Measure Virtual Memory bandwidth\n");
    measure_write_bandwidth(134217728, 20);            // 1 GB


    printf("\nInternal Bandwidth Tests:\n");
    printf("\n[1] Measure L1 internal bandwidth\n");
    measure_internal_bandwidth(2048, 50000);           // 16 KB

    printf("\n[2] Measure L2 internal bandwidth\n");
    measure_internal_bandwidth(32768, 20000);          // 256 KB

    printf("\n[3] Measure L3 internal bandwidth\n");
    measure_internal_bandwidth(2097152, 2000);         // 16 MB

    printf("\n[4] Measure DRAM internal bandwidth\n");
    measure_internal_bandwidth(33554432, 200);         // 256 MB

    printf("\n[5] Measure Virtual Memory internal bandwidth\n");
    measure_internal_bandwidth(134217728, 20);         // 1 GB
}

void run_latency_menu(void) {
    printf("\n=== LATENCY TESTS ===\n");
    printf("Latency Tests:\n");

    printf("\n[1] Measure L1 latency\n");
    measure_latency(2048, 10000000);                   // 16 KB, 10M reps

    printf("\n[2] Measure L2 latency\n");
    measure_latency(32768, 10000000);                  // 256 KB, 10M reps

    printf("\n[3] Measure L3 latency\n");
    measure_latency(2097152, 5000000);                 // 16 MB, 5M reps

    printf("\n[4] Measure DRAM latency\n");
    measure_latency(268435456, 500000);                // 256 MB, 2M reps

    printf("\n[5] Measure Virtual Memory latency\n");
    measure_latency(536870912, 200000);                // 1 GB, 500K reps


    printf("\nInternal Latency Tests:\n");
    printf("\n[1] Measure L1 internal latency\n");
    measure_internal_latency(2048, 10000000);          // 16 KB, 10M reps

    printf("\n[2] Measure L2 internal latency\n");
    measure_internal_latency(32768, 10000000);         // 256 KB, 10M reps

    printf("\n[3] Measure L3 internal latency\n");
    measure_internal_latency(2097152, 5000000);        // 16 MB, 5M reps

    printf("\n[4] Measure DRAM internal latency\n");
    measure_internal_latency(268435456, 500000);       // 256 MB, 2M reps

    printf("\n[5] Measure Virtual Memory internal latency\n");
    measure_internal_latency(536870912, 200000);       // 1 GB, 500K reps
}

void run_stride_menu(void) {
    printf("\n=== STRIDE TEST ===\n");
    
    // Test various strides on moderately-sized array to see cache line effects
    size_t array_size = 1048576;  // 4 MB array (1M ints)
    
    printf("\nTesting stride effects on 4 MB array:\n");
    printf("(Each test scaled for reasonable execution time)\n\n");
    
    printf("[1] Stride = 1 (sequential access)\n");
    measure_stride(array_size, 1000, 1);
    
    printf("\n[2] Stride = 2\n");
    measure_stride(array_size, 2000, 2);
    
    printf("\n[3] Stride = 4\n");
    measure_stride(array_size, 4000, 4);
    
    printf("\n[4] Stride = 8\n");
    measure_stride(array_size, 8000, 8);
    
    printf("\n[5] Stride = 16 (one cache line on most CPUs)\n");
    measure_stride(array_size, 10000, 16);
    
    printf("\n[6] Stride = 32\n");
    measure_stride(array_size, 20000, 32);
    
    printf("\n[7] Stride = 64\n");
    measure_stride(array_size, 30000, 64);
    
    printf("\n[8] Stride = 128\n");
    measure_stride(array_size, 50000, 128);
    
    printf("\n[9] Stride = 256\n");
    measure_stride(array_size, 80000, 256);
    
    printf("\n[10] Stride = 512\n");
    measure_stride(array_size, 100000, 512);
    
    printf("\n[11] Stride = 1024\n");
    measure_stride(array_size, 100000, 1024);
    
    printf("\n[12] Stride = 4096 (one page)\n");
    measure_stride(array_size, 100000, 4096);
}

void run_copy_menu(void) {
    printf("\n=== COPY TEST ===\n");
    
    printf("\n[1] Measure L1 copy\n");
    measure_copy(8 * 1024, 500000);                    // 8 KB

    printf("\n[2] Measure L2 copy\n");
    measure_copy(128 * 1024, 100000);                  // 128 KB

    printf("\n[3] Measure L3 copy\n");
    measure_copy(8UL * 1024 * 1024, 10000);            // 8 MB

    printf("\n[4] Measure DRAM copy\n");
    measure_copy(128UL * 1024 * 1024, 1000);           // 128 MB

    printf("\n[5] Measure Virtual Memory copy\n");
    measure_copy(1024UL * 1024 * 1024, 50);            // 1 GB
}

void run_matrix_menu(void) {
    printf("\n=== MATRIX MULTIPLICATION TEST ===\n");

    int N = 512, Bsize = 64;
    size_t elems = (size_t)N * N;

    double *A = malloc(elems * sizeof(double));
    double *B = malloc(elems * sizeof(double));
    double *C = malloc(elems * sizeof(double));

    if (!A || !B || !C) {
        fprintf(stderr, "Memory allocation failed\n");
        free(A); free(B); free(C);
        return;
    }

    for (size_t i = 0; i < elems; i++) {
        A[i] = (double)(i % 100);
        B[i] = (double)((i * 7) % 100);
        C[i] = 0.0;
    }

    measure_matrix_mul(A, B, C, N, Bsize);

    free(A); free(B); free(C);
}

void run_prefetch_menu(void) {
    printf("\n=== PREFETCH TEST ===\n");

    size_t stride_list[] = {
        1,2,4,8,16,32,64,128,256,512,1024,2048,4096
    };
    size_t num = sizeof(stride_list)/sizeof(stride_list[0]);

    measure_prefetch(1000000, 1000, stride_list, num);
}

void run_tlb_menu(void) {
    printf("\n=== TLB TEST ===\n");
    measure_tlb(16384, 4096, 1000000);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    if (argc < 2) {
        // Fallback: If no argument, print the menu for manual execution
        printf("=== MICROBENCHMARK MENU ===\n");
        printf("1) Bandwidth tests\n");
         printf("2) Latency tests\n");
        printf("3) Stride test\n");
    printf("4) Copy test\n");
    printf("5) Matrix multiplication\n");
    printf("6) Prefetch sensitivity test\n");
    printf("7) TLB latency test\n");
        fprintf(stderr, "Usage: %s <test_number_1_to_7>\n", argv[0]);
        return 1;
    }

    int choice= atoi(argv[1]);
    switch (choice) {
        case 1: run_bandwidth_menu(); break;
        case 2: run_latency_menu(); break;
        case 3: run_stride_menu(); break;
        case 4: run_copy_menu(); break;
        case 5: run_matrix_menu(); break;
        case 6: run_prefetch_menu(); break;
        case 7: run_tlb_menu(); break;
        default: fprintf(stderr, "Invalid choice.\n", choice); return 1 ;
    }

    return 0;
}

// Compile with:
// gcc -O0 -Wall main.c timer.c write_bandwidth.c measure_latency.c measure_stride.c measure_copy.c measure_matrix_mul.c measure_internal_bandwidth.c measure_internal_latency.c measure_prefetch.c measure_tlb.c -o cache_test