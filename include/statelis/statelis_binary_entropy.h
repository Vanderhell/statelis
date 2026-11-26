#ifndef STATELIS_STATELIS_BINARY_ENTROPY_H
#define STATELIS_STATELIS_BINARY_ENTROPY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool statelis_binary_entropy_q_experiment(uint32_t probability_q16,uint32_t *entropy_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_BINARY_ENTROPY_H */
