#include <statelis/statelis_predict_median3_i32.h>
int32_t statelis_predict_median3_i32(int32_t x0, int32_t x1, int32_t x2)
{
    int32_t t;
    if (x0 > x1) { t = x0; x0 = x1; x1 = t; }
    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (x0 > x1) { t = x0; x0 = x1; x1 = t; }
    return x1;
}
