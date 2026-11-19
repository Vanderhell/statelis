#include "pc_anomaly_count_u32.h"
#include <stddef.h>

bool pc_anomaly_count_u32(uint32_t *count, bool anomalous)
{
    if (count == NULL) return false;
    if (anomalous && *count != UINT32_MAX) ++*count;
    return true;
}
