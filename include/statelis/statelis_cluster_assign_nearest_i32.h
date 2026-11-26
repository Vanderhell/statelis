#ifndef STATELIS_STATELIS_CLUSTER_ASSIGN_NEAREST_I32_H
#define STATELIS_STATELIS_CLUSTER_ASSIGN_NEAREST_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#define STATELIS_CLUSTER_ASSIGN_NEAREST_MAX_CENTERS 8u
/* Assign scalar sample to nearest center. Centers are an unsorted array of
 * 1..8 int32 values; ties select lowest input index. Failure preserves index. */
bool statelis_cluster_assign_nearest_i32(const int32_t *centers, uint8_t count,
                                   int32_t sample, uint8_t *center_index);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_CLUSTER_ASSIGN_NEAREST_I32_H */
