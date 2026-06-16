#include <stdio.h>
#include "timer.h"
#include "measure_matrix_mul.h"

// C = C + A * B, all N x N, stored in row-major 1D arrays
double measure_matrix_mul(double *A, double *B, double *C, int N, int Bsize)
{
    double start = get_time_in_seconds();

    for (int i_block = 0; i_block < N; i_block += Bsize) {
        for (int j_block = 0; j_block < N; j_block += Bsize) {
            for (int k_block = 0; k_block < N; k_block += Bsize) {

                int i_max = i_block + Bsize;
                int j_max = j_block + Bsize;
                int k_max = k_block + Bsize;

                if (i_max > N) i_max = N;
                if (j_max > N) j_max = N;
                if (k_max > N) k_max = N;

                for (int i = i_block; i < i_max; i++) {
                    for (int j = j_block; j < j_max; j++) {

                        // index in flat C
                        int c_idx = i * N + j;
                        double sum = C[c_idx];

                        for (int k = k_block; k < k_max; k++) {
                            int a_idx = i * N + k;
                            int b_idx = k * N + j;
                            sum += A[a_idx] * B[b_idx];
                        }

                        C[c_idx] = sum;
                    }
                }
            }
        }
    }

    double end = get_time_in_seconds();
    double total_time = end - start;

    printf("Matrix multiply: N=%d, Bsize=%d, Time=%.6f s\n",
           N, Bsize, total_time);

    return total_time;
}
