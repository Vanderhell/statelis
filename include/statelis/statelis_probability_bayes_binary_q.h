#ifndef STATELIS_STATELIS_PROBABILITY_BAYES_BINARY_Q_H
#define STATELIS_STATELIS_PROBABILITY_BAYES_BINARY_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Bayesian posterior for binary evidence. All probabilities are Q16.16 [0,1]. */
bool statelis_probability_bayes_binary_q(uint32_t prior_q16, uint32_t likelihood_true_q16, uint32_t likelihood_false_q16, uint32_t observed, uint32_t *posterior_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_PROBABILITY_BAYES_BINARY_Q_H */
