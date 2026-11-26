#ifndef RM_GINI_IMPURITY_Q_EXPERIMENT_H
#define RM_GINI_IMPURITY_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_gini_impurity_q_experiment(const uint32_t *probability_q16,
                                  size_t bin_count,
                                  uint32_t *impurity_q16);
#endif
