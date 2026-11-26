#ifndef STATELIS_STATELIS_HUBER_CLIP_I32_H
#define STATELIS_STATELIS_HUBER_CLIP_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Clips a signed residual to [-threshold,+threshold]; threshold is inclusive. */
bool statelis_huber_clip_i32(int32_t residual, uint32_t threshold, int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_HUBER_CLIP_I32_H */
