#ifndef STATELIS_STATELIS_MAD5_I32_H
#define STATELIS_STATELIS_MAD5_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Raw median(|sample - median(sample)|) for exactly five samples. */
bool statelis_mad5_i32(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e,
                 uint32_t *mad);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_MAD5_I32_H */
