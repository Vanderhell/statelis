#ifndef STATELIS_STATELIS_BERNOULLI_LOGLIK_Q_H
#define STATELIS_STATELIS_BERNOULLI_LOGLIK_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Bernoulli log likelihood for outcome 0/1 and Q16.16 p in [0,1]. */
bool statelis_bernoulli_loglik_q(uint32_t probability_q16,uint32_t outcome,int32_t *loglik_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_BERNOULLI_LOGLIK_Q_H */
