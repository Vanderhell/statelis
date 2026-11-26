#ifndef RM_FRUGAL_MEDIAN_STEP_I32_EXPERIMENT_H
#define RM_FRUGAL_MEDIAN_STEP_I32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t estimate;
    bool initialized;
} pc_frugal_median_i32_experiment_state;

bool pc_frugal_median_i32_experiment_init(pc_frugal_median_i32_experiment_state *state);
bool pc_frugal_median_i32_experiment_step(pc_frugal_median_i32_experiment_state *state,
                                          int32_t sample);
#endif
