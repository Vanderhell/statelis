#ifndef STATELIS_STATELIS_CIRCULAR_WEIGHTED_MEAN_Q_H
#define STATELIS_STATELIS_CIRCULAR_WEIGHTED_MEAN_Q_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

#define STATELIS_CIRCULAR_WEIGHTED_MEAN_Q_MAX_COUNT UINT8_C(32)

typedef struct statelis_circular_weighted_mean_q_result {
    uint32_t phase_q0_32;
    uint32_t resultant_q1_31;
} statelis_circular_weighted_mean_q_result;

/* Weighted vector mean of Q0.32 turn phases. Weights are uint16_t and may be
 * zero; at least one must be positive. Reject resultant magnitudes less than
 * or equal to min_resultant_q1_31. False preserves result. */
bool statelis_circular_weighted_mean_q(const uint32_t *phases_q0_32,
                                const uint16_t *weights,
                                uint8_t count,
                                uint32_t min_resultant_q1_31,
                                statelis_circular_weighted_mean_q_result *result);


#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_CIRCULAR_WEIGHTED_MEAN_Q_H */
