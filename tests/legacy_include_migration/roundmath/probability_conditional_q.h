#ifndef RM_PROBABILITY_CONDITIONAL_Q_H
#define RM_PROBABILITY_CONDITIONAL_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Compute P(A|B)=P(A intersect B)/P(B), Q16.16 nearest-even. */
bool pc_probability_conditional_q(uint32_t joint_q16,uint32_t condition_q16,uint32_t *conditional_q16);
#endif
