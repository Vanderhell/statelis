#ifndef STATELIS_STATELIS_ODDS_PROBABILITY_Q_H
#define STATELIS_STATELIS_ODDS_PROBABILITY_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Convert unsigned Q16.16 odds to probability odds/(1+odds), nearest-even. */
bool statelis_odds_probability_q(uint32_t odds_q16,uint32_t *probability_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_ODDS_PROBABILITY_Q_H */
