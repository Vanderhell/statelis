#ifndef STATELIS_STATELIS_MEDIAN_H
#define STATELIS_STATELIS_MEDIAN_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t estimate;
    bool initialized;
} statelis_frugal_median_i32_experiment_state;

bool statelis_frugal_median_i32_experiment_init(statelis_frugal_median_i32_experiment_state *state);
bool statelis_frugal_median_i32_experiment_step(statelis_frugal_median_i32_experiment_state *state,
                                          int32_t sample);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_MEDIAN_H */
