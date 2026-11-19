#ifndef RM_ACCUMULATE_MINMAX_I32_H
#define RM_ACCUMULATE_MINMAX_I32_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { int32_t minimum; int32_t maximum; bool initialized; } pc_accumulate_minmax_i32_state;
bool pc_accumulate_minmax_i32(int32_t sample, pc_accumulate_minmax_i32_state *state);
#endif
