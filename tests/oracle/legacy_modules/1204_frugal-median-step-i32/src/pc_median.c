#include "pc_median.h"
#include <stddef.h>

bool pc_frugal_median_i32_experiment_init(pc_frugal_median_i32_experiment_state *state)
{
    if (state == NULL) return false;
    state->estimate = 0;
    state->initialized = false;
    return true;
}

bool pc_frugal_median_i32_experiment_step(pc_frugal_median_i32_experiment_state *state,
                                          int32_t sample)
{
    if (state == NULL) return false;
    if (!state->initialized) {
        state->estimate = sample;
        state->initialized = true;
    } else if (sample > state->estimate) {
        ++state->estimate;
    } else if (sample < state->estimate) {
        --state->estimate;
    }
    return true;
}
