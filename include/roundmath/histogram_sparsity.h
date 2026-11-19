#ifndef RM_HISTOGRAM_SPARSITY_Q_EXPERIMENT_H
#define RM_HISTOGRAM_SPARSITY_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_histogram_sparsity_q_experiment(const uint32_t *bins,
                                        size_t bin_count,
                                        uint32_t *sparsity_q16);
#endif
