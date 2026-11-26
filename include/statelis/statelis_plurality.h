#ifndef STATELIS_STATELIS_PLURALITY_H
#define STATELIS_STATELIS_PLURALITY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
bool statelis_vote_plurality_u32_experiment(const uint32_t *votes,size_t count,uint32_t *winner,size_t *winner_count);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_PLURALITY_H */
