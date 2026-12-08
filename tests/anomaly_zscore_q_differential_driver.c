#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_anomaly_zscore_q.h>
#ifdef ESP_PLATFORM
int main(void)
{
    int32_t out = INT32_C(123456789);
    if (!statelis_anomaly_zscore_q(15, 10, 5, 4u, &out) || out != 16) return 1;
    if (!statelis_anomaly_zscore_q(INT32_MIN, INT32_MAX, INT32_MAX, 0u, &out) || out != -2) return 2;
    out = INT32_C(123456789);
    if (statelis_anomaly_zscore_q(1, 0, 0, 8u, &out) || out != INT32_C(123456789)) return 3;
    return 0;
}
#else
int main(void)
{
    int32_t value, mean, standard_deviation, out;
    unsigned fractional_bits;
    while (scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %u",
                 &value, &mean, &standard_deviation, &fractional_bits) == 4) {
        int ok;
        out = INT32_C(123456789);
        ok = statelis_anomaly_zscore_q(value, mean, standard_deviation,
                                 fractional_bits, &out);
        printf("%d %" PRId32 "\n", ok, out);
    }
    return ferror(stdin) || ferror(stdout) ? 1 : 0;
}
#endif
