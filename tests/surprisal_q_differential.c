#include <statelis/statelis_surprisal.h>

#include <math.h>
#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    uint32_t previous = UINT32_MAX;
    uint32_t probability;

    for (probability = 1u; probability <= UINT32_C(65536); ++probability) {
        uint32_t actual = UINT32_MAX;
        long double exact = -logl((long double)probability / 65536.0L) / logl(2.0L);
        long double scaled = exact * 65536.0L;
        uint32_t expected = (uint32_t)floorl(scaled + 0.5L);
        uint32_t error;

        CHECK(statelis_surprisal_q_experiment(probability, &actual));
        error = actual > expected ? actual - expected : expected - actual;
        CHECK(error <= 1u);
        CHECK(actual <= previous);
        previous = actual;
    }

    CHECK(previous == 0u);
    {
        uint32_t output = UINT32_C(0x13579bdf);
        CHECK(!statelis_surprisal_q_experiment(0u, &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!statelis_surprisal_q_experiment(UINT32_C(65537), &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!statelis_surprisal_q_experiment(UINT32_MAX, &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!statelis_surprisal_q_experiment(1u, NULL));
    }

    return 0;
}
