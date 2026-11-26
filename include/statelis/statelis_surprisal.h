#ifndef STATELIS_STATELIS_SURPRISAL_H
#define STATELIS_STATELIS_SURPRISAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool statelis_surprisal_q_experiment(uint32_t probability_q16,uint32_t *surprisal_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_SURPRISAL_H */
