#ifndef RM_ANOMALY_COUNT_U32_H
#define RM_ANOMALY_COUNT_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Count one anomalous sample with saturation. False leaves count unchanged. */
bool pc_anomaly_count_u32(uint32_t *count, bool anomalous);

#endif
