#ifndef STATELIS_STATELIS_PROBABILITY_MIX_Q_H
#define STATELIS_STATELIS_PROBABILITY_MIX_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Convex mix: alpha*p + (1-alpha)*q, all Q16.16 probabilities. */
bool statelis_probability_mix_q(uint32_t p_q16,uint32_t q_q16,uint32_t alpha_q16,uint32_t *mixed_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_PROBABILITY_MIX_Q_H */
