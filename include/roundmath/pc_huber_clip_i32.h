#ifndef RM_HUBER_CLIP_I32_EXPERIMENT_H
#define RM_HUBER_CLIP_I32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Clips a signed residual to [-threshold,+threshold]; threshold is inclusive. */
bool pc_huber_clip_i32(int32_t residual, uint32_t threshold, int32_t *out);
#endif
