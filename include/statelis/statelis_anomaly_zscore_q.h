#ifndef STATELIS_STATELIS_ANOMALY_ZSCORE_Q_H
#define STATELIS_STATELIS_ANOMALY_ZSCORE_Q_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

/* Compute (value - mean) / standard_deviation as signed QF, nearest-even.
 * Inputs are int32 in common units; standard_deviation must be positive.
 * fractional_bits is 0..31. Failure preserves *zscore_q. */
bool statelis_anomaly_zscore_q(int32_t value, int32_t mean,
                         int32_t standard_deviation,
                         unsigned fractional_bits, int32_t *zscore_q);


#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_ANOMALY_ZSCORE_Q_H */
