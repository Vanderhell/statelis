#ifndef RM_BERNOULLI_LOGLIK_Q_H
#define RM_BERNOULLI_LOGLIK_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Bernoulli log likelihood for outcome 0/1 and Q16.16 p in [0,1]. */
bool pc_bernoulli_loglik_q(uint32_t probability_q16,uint32_t outcome,int32_t *loglik_q16);
#endif
