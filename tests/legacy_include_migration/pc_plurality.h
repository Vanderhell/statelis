#ifndef RM_VOTE_PLURALITY_EXPERIMENT_H
#define RM_VOTE_PLURALITY_EXPERIMENT_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
bool pc_vote_plurality_u32_experiment(const uint32_t *votes,size_t count,uint32_t *winner,size_t *winner_count);
#endif
