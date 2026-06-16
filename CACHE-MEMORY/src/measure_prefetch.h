#ifndef MEASURE_PREFETCH_H
#define MEASURE_PREFETCH_H

#include <stddef.h>

void measure_prefetch(size_t block_size, int repetitions, const size_t *stride_list, size_t strides );

#endif // MEASURE_PREFETCH_H