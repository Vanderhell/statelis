#ifndef RM_PROBABILITY_INTERSECTION_Q_H
#define RM_PROBABILITY_INTERSECTION_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 intersection of independent events: product, nearest-even rounding. */
bool pc_probability_intersection_q(uint32_t p_q16,uint32_t q_q16,uint32_t *intersection_q16);
#endif
