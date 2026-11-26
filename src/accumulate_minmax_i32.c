#include <statelis/statelis_accumulate_minmax_i32.h>
#include <stddef.h>
bool statelis_accumulate_minmax_i32(int32_t sample, statelis_accumulate_minmax_i32_state *state)
{
    if (state == NULL || (state->initialized && state->minimum > state->maximum)) return false;
    if (!state->initialized) {
        state->minimum = sample;
        state->maximum = sample;
        state->initialized = true;
    } else {
        if (sample < state->minimum) state->minimum = sample;
        if (sample > state->maximum) state->maximum = sample;
    }
    return true;
}
