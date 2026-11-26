#ifndef STATELIS_STATELIS_MAD3_I32_H
#define STATELIS_STATELIS_MAD3_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Raw median(|sample - median(sample)|) for exactly three samples. */
bool statelis_mad3_i32(int32_t a, int32_t b, int32_t c, uint32_t *mad);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_MAD3_I32_H */
