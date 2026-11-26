#ifndef STATELIS_STATELIS_WEIGHTED_SLOT_U32_H
#define STATELIS_STATELIS_WEIGHTED_SLOT_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Select slot by ticket in [0,sum(weights)); reject zero/overflowing totals. */
bool statelis_weighted_slot_u32(const uint32_t *weights, size_t count,
                          uint32_t ticket, uint32_t *slot);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_WEIGHTED_SLOT_U32_H */
