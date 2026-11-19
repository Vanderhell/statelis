#ifndef RM_PROBABILITY_ENTROPY_BINARY_Q_H
#define RM_PROBABILITY_ENTROPY_BINARY_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Binary Shannon entropy in Q16.16 nats for probability Q16.16 p. */
bool pc_probability_entropy_binary_q(uint32_t probability_q16,uint32_t *entropy_q16);
#endif
