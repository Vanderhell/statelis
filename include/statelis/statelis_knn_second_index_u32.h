#ifndef STATELIS_STATELIS_KNN_SECOND_INDEX_U32_H
#define STATELIS_STATELIS_KNN_SECOND_INDEX_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Return the second-nearest item index by ascending (distance,index) order.
 * Equal distances are distinct items and ties keep the lower input index first.
 * Requires 2..UINT32_MAX distances, a non-null output disjoint from distances.
 * Invalid input returns false and leaves *second_index unchanged. */
bool statelis_knn_second_index_u32(const uint32_t *distances, uint32_t count,
                             uint32_t *second_index);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_KNN_SECOND_INDEX_U32_H */
