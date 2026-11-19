#ifndef RM_HISTOGRAM_MODE_U32_EXPERIMENT_H
#define RM_HISTOGRAM_MODE_U32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
bool pc_histogram_mode_u32_experiment(const uint32_t *bins,
                                      uint32_t bin_count,
                                      uint32_t *mode_index);
#endif
