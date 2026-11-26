#ifndef STATELIS_STATELIS_ACCUMULATE_MINMAX_I32_H
#define STATELIS_STATELIS_ACCUMULATE_MINMAX_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
typedef struct { int32_t minimum; int32_t maximum; bool initialized; } statelis_accumulate_minmax_i32_state;
bool statelis_accumulate_minmax_i32(int32_t sample, statelis_accumulate_minmax_i32_state *state);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_ACCUMULATE_MINMAX_I32_H */
