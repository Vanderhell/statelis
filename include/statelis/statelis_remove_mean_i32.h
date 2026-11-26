#ifndef STATELIS_STATELIS_REMOVE_MEAN_I32_H
#define STATELIS_STATELIS_REMOVE_MEAN_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Mean is nearest-even; outputs are exact sample-minus-rounded-mean in int64. */
bool statelis_remove_mean_i32_experiment(const int32_t *input, uint32_t count,
                                   int64_t *output, int32_t *mean_out);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_REMOVE_MEAN_I32_H */
