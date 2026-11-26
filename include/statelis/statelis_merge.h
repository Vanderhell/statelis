#ifndef STATELIS_STATELIS_MERGE_H
#define STATELIS_STATELIS_MERGE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Input/output ranges must be disjoint or exactly identical. */
bool statelis_histogram_merge_u32_experiment(const uint32_t *left,
                                       const uint32_t *right,
                                       size_t bin_count,
                                       uint32_t *merged_out);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_MERGE_H */
