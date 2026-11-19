#ifndef RM_PROBABILITY_MIX_Q_H
#define RM_PROBABILITY_MIX_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Convex mix: alpha*p + (1-alpha)*q, all Q16.16 probabilities. */
bool pc_probability_mix_q(uint32_t p_q16,uint32_t q_q16,uint32_t alpha_q16,uint32_t *mixed_q16);
#endif
