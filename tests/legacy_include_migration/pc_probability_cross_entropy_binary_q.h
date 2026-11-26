#ifndef RM_PROBABILITY_CROSS_ENTROPY_BINARY_Q_H
#define RM_PROBABILITY_CROSS_ENTROPY_BINARY_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Cross entropy H(target,prediction) in Q16.16 nats. */
bool pc_probability_cross_entropy_binary_q(uint32_t target_q16,uint32_t prediction_q16,uint32_t *cross_entropy_q16);
#endif
