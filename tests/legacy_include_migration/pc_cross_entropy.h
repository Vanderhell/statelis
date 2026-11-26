#ifndef RM_CROSS_ENTROPY_Q_EXPERIMENT_H
#define RM_CROSS_ENTROPY_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_cross_entropy_q_experiment(const uint32_t *target_q16,
                                   const uint32_t *model_q16,
                                   size_t bin_count,
                                   uint32_t *cross_entropy_q16);
#endif
