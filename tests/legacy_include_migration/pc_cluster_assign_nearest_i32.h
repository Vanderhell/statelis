#ifndef RM_CLUSTER_ASSIGN_NEAREST_I32_H
#define RM_CLUSTER_ASSIGN_NEAREST_I32_H
#include <stdbool.h>
#include <stdint.h>
#define RM_CLUSTER_ASSIGN_NEAREST_MAX_CENTERS 8u
/* Assign scalar sample to nearest center. Centers are an unsorted array of
 * 1..8 int32 values; ties select lowest input index. Failure preserves index. */
bool pc_cluster_assign_nearest_i32(const int32_t *centers, uint8_t count,
                                   int32_t sample, uint8_t *center_index);
#endif
