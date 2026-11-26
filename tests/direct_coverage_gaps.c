#include <statelis/statelis.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

int main(void)
{
    const int32_t reference[3] = { 1, 3, 9 };
    const int32_t approximation[3] = { 0, 5, 8 };
    statelis_approx_mean_error_q_result result = { UINT64_C(99), UINT32_C(88) };
    CHECK(statelis_approx_mean_error_q(reference, approximation, 3u, &result));
    CHECK(result.error_sum == UINT64_C(4));
    CHECK(result.count == 3u);
    result.error_sum = UINT64_C(99); result.count = 88u;
    CHECK(!statelis_approx_mean_error_q(reference, approximation, 0u, &result));
    CHECK(result.error_sum == UINT64_C(99) && result.count == 88u);
    CHECK(!statelis_approx_mean_error_q(NULL, approximation, 3u, &result));
    CHECK(result.error_sum == UINT64_C(99) && result.count == 88u);
    return 0;
}
