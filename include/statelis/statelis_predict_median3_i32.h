#ifndef STATELIS_STATELIS_PREDICT_MEDIAN3_I32_H
#define STATELIS_STATELIS_PREDICT_MEDIAN3_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
/* Return the middle value of three signed samples, including ties. */
int32_t statelis_predict_median3_i32(int32_t x0, int32_t x1, int32_t x2);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_PREDICT_MEDIAN3_I32_H */
