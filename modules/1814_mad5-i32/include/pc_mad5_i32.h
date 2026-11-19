#ifndef RM_EXPERIMENT_MAD5_I32_H
#define RM_EXPERIMENT_MAD5_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Raw median(|sample - median(sample)|) for exactly five samples. */
bool pc_mad5_i32(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e,
                 uint32_t *mad);
#endif
