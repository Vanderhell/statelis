#ifndef RM_HISTOGRAM_MERGE_U32_EXPERIMENT_H
#define RM_HISTOGRAM_MERGE_U32_EXPERIMENT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Input/output ranges must be disjoint or exactly identical. */
bool pc_histogram_merge_u32_experiment(const uint32_t *left,
                                       const uint32_t *right,
                                       size_t bin_count,
                                       uint32_t *merged_out);
#endif
