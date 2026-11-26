#ifndef STATELIS_STATELIS_DISTANCE_HISTOGRAM_L1_U32_H
#define STATELIS_STATELIS_DISTANCE_HISTOGRAM_L1_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Exact raw-count L1 distance between same-bin-domain histograms. A null
 * input is allowed only for zero bins. Failure leaves *distance_out unchanged. */
bool statelis_distance_histogram_l1_u32(const uint32_t *a, const uint32_t *b,
                                  size_t bin_count, uint64_t *distance_out);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_DISTANCE_HISTOGRAM_L1_U32_H */
