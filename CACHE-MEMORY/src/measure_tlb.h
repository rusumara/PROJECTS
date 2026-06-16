#ifndef MEASURE_TLB_H
#define MEASURE_TLB_H

#include <stddef.h>

void measure_tlb(size_t num_pages, size_t page_size, int repetitions);

#endif // MEASURE_TLB_H