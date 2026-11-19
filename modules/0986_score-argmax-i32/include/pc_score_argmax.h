#ifndef RM_SCORE_ARGMAX_EXPERIMENT_H
#define RM_SCORE_ARGMAX_EXPERIMENT_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
bool pc_score_argmax_i32_experiment(const int32_t *scores,size_t count,size_t *index);
#endif
