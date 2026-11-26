#ifndef STATELIS_STATELIS_CLASSIFY_ARGMAX_MARGIN_I32_H
#define STATELIS_STATELIS_CLASSIFY_ARGMAX_MARGIN_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#define STATELIS_CLASSIFY_ARGMAX_MARGIN_MAX_COUNT 8u
/* For 2..8 signed scores, return the first maximum's index and the unsigned
 * gap to the second-highest score (ties included). Outputs must be distinct
 * and must not overlap values. Invalid arguments preserve both outputs. */
bool statelis_classify_argmax_margin_i32(const int32_t *values, uint8_t count,
                                   uint8_t *winner, uint32_t *margin);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_CLASSIFY_ARGMAX_MARGIN_I32_H */
