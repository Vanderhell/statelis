#ifndef RM_QUEUE_AGE_MEAN_U32_H
#define RM_QUEUE_AGE_MEAN_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Return nearest-even integer mean modular age. Require 1<=count<=UINT32_MAX
 * and every age <2^31; failure preserves *mean_age. */
bool pc_queue_age_mean_u32(uint32_t now, const uint32_t *enqueue_ticks,
                           size_t count, uint32_t *mean_age);

#endif
