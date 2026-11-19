#ifndef RM_PROBABILITY_UNION_Q_H
#define RM_PROBABILITY_UNION_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 probability of union of independent events; nearest-even rounding. */
bool pc_probability_union_q(uint32_t p_q16,uint32_t q_q16,uint32_t *union_q16);
#endif
