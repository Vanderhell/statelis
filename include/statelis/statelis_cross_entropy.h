#ifndef STATELIS_STATELIS_CROSS_ENTROPY_H
#define STATELIS_STATELIS_CROSS_ENTROPY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool statelis_cross_entropy_q_experiment(const uint32_t *target_q16,
                                   const uint32_t *model_q16,
                                   size_t bin_count,
                                   uint32_t *cross_entropy_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_CROSS_ENTROPY_H */
