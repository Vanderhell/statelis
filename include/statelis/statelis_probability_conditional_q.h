#ifndef STATELIS_STATELIS_PROBABILITY_CONDITIONAL_Q_H
#define STATELIS_STATELIS_PROBABILITY_CONDITIONAL_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Compute P(A|B)=P(A intersect B)/P(B), Q16.16 nearest-even. */
bool statelis_probability_conditional_q(uint32_t joint_q16,uint32_t condition_q16,uint32_t *conditional_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_PROBABILITY_CONDITIONAL_Q_H */
