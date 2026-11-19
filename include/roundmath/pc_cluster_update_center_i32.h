#ifndef RM_CLUSTER_UPDATE_CENTER_I32_H
#define RM_CLUSTER_UPDATE_CENTER_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Add one int32 observation to caller-owned exact cluster sum/count and
 * return the nearest-even integer mean. Initialize sum=count=0. On failure,
 * all state/output is preserved. count may grow through UINT32_MAX. Pointers\n * must refer to disjoint caller-owned objects. */
bool pc_cluster_update_center_i32(int32_t sample, int64_t *sum,
                                  uint32_t *count, int32_t *center);
#endif
