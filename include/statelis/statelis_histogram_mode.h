#ifndef STATELIS_STATELIS_HISTOGRAM_MODE_H
#define STATELIS_STATELIS_HISTOGRAM_MODE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool statelis_histogram_mode_u32_experiment(const uint32_t *bins,
                                      uint32_t bin_count,
                                      uint32_t *mode_index);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_HISTOGRAM_MODE_H */
