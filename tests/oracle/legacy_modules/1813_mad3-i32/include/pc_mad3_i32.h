#ifndef RM_EXPERIMENT_MAD3_I32_H
#define RM_EXPERIMENT_MAD3_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Raw median(|sample - median(sample)|) for exactly three samples. */
bool pc_mad3_i32(int32_t a, int32_t b, int32_t c, uint32_t *mad);
#endif
