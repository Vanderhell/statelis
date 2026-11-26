#ifndef STATELIS_STATELIS_GINI_IMPURITY_H
#define STATELIS_STATELIS_GINI_IMPURITY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool statelis_gini_impurity_q_experiment(const uint32_t *probability_q16,
                                  size_t bin_count,
                                  uint32_t *impurity_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_GINI_IMPURITY_H */
