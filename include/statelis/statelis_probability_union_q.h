#ifndef STATELIS_STATELIS_PROBABILITY_UNION_Q_H
#define STATELIS_STATELIS_PROBABILITY_UNION_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Q16.16 probability of union of independent events; nearest-even rounding. */
bool statelis_probability_union_q(uint32_t p_q16,uint32_t q_q16,uint32_t *union_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_PROBABILITY_UNION_Q_H */
