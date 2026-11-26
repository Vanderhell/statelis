#ifndef STATELIS_STATELIS_SENSOR_VOTE_WEIGHTED_I32_H
#define STATELIS_STATELIS_SENSOR_VOTE_WEIGHTED_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Three categorical sensors; succeed only when one code has > half total weight. */
bool statelis_sensor_vote_weighted_i32(int32_t v0, uint32_t w0, int32_t v1, uint32_t w1,
                                 int32_t v2, uint32_t w2, int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_SENSOR_VOTE_WEIGHTED_I32_H */
