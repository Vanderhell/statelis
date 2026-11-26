#ifndef STATELIS_STATELIS_ANOMALY_COUNT_U32_H
#define STATELIS_STATELIS_ANOMALY_COUNT_U32_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

/* Count one anomalous sample with saturation. False leaves count unchanged. */
bool statelis_anomaly_count_u32(uint32_t *count, bool anomalous);


#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_ANOMALY_COUNT_U32_H */
