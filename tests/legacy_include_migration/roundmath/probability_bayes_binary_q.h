#ifndef RM_PROBABILITY_BAYES_BINARY_Q_H
#define RM_PROBABILITY_BAYES_BINARY_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Bayesian posterior for binary evidence. All probabilities are Q16.16 [0,1]. */
bool pc_probability_bayes_binary_q(uint32_t prior_q16, uint32_t likelihood_true_q16, uint32_t likelihood_false_q16, uint32_t observed, uint32_t *posterior_q16);
#endif
