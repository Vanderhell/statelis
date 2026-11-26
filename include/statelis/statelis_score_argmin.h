#ifndef STATELIS_STATELIS_SCORE_ARGMIN_H
#define STATELIS_STATELIS_SCORE_ARGMIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
bool statelis_score_argmin_i32_experiment(const int32_t *scores,size_t count,size_t *index);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_SCORE_ARGMIN_H */
