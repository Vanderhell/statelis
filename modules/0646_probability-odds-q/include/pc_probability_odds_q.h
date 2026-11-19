#ifndef RM_PROBABILITY_ODDS_Q_H
#define RM_PROBABILITY_ODDS_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Convert Q16.16 probability p<1 to odds p/(1-p), nearest-even Q16.16. */
bool pc_probability_odds_q(uint32_t probability_q16,uint32_t *odds_q16);
#endif
