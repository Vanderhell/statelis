#ifndef RM_REMOVE_MEAN_I32_EXPERIMENT_H
#define RM_REMOVE_MEAN_I32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Mean is nearest-even; outputs are exact sample-minus-rounded-mean in int64. */
bool pc_remove_mean_i32_experiment(const int32_t *input, uint32_t count,
                                   int64_t *output, int32_t *mean_out);
#endif
