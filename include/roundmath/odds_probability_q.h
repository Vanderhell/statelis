#ifndef RM_ODDS_PROBABILITY_Q_H
#define RM_ODDS_PROBABILITY_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Convert unsigned Q16.16 odds to probability odds/(1+odds), nearest-even. */
bool pc_odds_probability_q(uint32_t odds_q16,uint32_t *probability_q16);
#endif
