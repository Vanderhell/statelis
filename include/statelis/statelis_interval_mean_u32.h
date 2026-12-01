#ifndef STATELIS_STATELIS_INTERVAL_MEAN_U32_H
#define STATELIS_STATELIS_INTERVAL_MEAN_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Return floor(sum(intervals) / count); invalid parameters preserve *mean. */
bool statelis_interval_mean_u32(const uint32_t *intervals, uint32_t count,
                          uint32_t *mean);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_INTERVAL_MEAN_U32_H */
