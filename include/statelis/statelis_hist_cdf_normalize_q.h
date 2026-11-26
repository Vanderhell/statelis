#ifndef STATELIS_STATELIS_HIST_CDF_NORMALIZE_Q_H
#define STATELIS_STATELIS_HIST_CDF_NORMALIZE_Q_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Normalize a raw cumulative histogram into unsigned Qf in [0, 1]. `f` is
 * fractional_bits (0..31). The last CDF entry is the nonzero total. Output
 * may exactly alias input or be disjoint; partial overlap is unsupported.
 * Failure leaves output unchanged. */
bool statelis_hist_cdf_normalize_q(const uint32_t *cdf, size_t bin_count,
                             unsigned fractional_bits,
                             uint32_t *normalized_out);


#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_HIST_CDF_NORMALIZE_Q_H */
