#ifndef STATELIS_STATELIS_HISTOGRAM_SPARSITY_H
#define STATELIS_STATELIS_HISTOGRAM_SPARSITY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool statelis_histogram_sparsity_q_experiment(const uint32_t *bins,
                                        size_t bin_count,
                                        uint32_t *sparsity_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_HISTOGRAM_SPARSITY_H */
