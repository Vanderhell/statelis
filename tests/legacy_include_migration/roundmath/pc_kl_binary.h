#ifndef RM_KL_DIVERGENCE_BINARY_Q_EXPERIMENT_H
#define RM_KL_DIVERGENCE_BINARY_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
bool pc_kl_divergence_binary_q_experiment(uint32_t p_q16,
                                         uint32_t q_q16,
                                         uint32_t *divergence_q16);
#endif
