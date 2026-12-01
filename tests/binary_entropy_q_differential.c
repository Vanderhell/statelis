#include <statelis/statelis_binary_entropy.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t round_nearest_even(long double value)
{
    long double integral = floorl(value);
    long double fraction = value - integral;
    uint32_t rounded = (uint32_t)integral;

    if (fraction > 0.5L || (fraction == 0.5L && (rounded & 1u) != 0u))
        ++rounded;
    return rounded;
}

static uint32_t reference_entropy(uint32_t probability_q16)
{
    const long double p = (long double)probability_q16 / 65536.0L;
    const long double q = 1.0L - p;
    long double entropy = 0.0L;

    if (p != 0.0L) entropy -= p * logl(p) / logl(2.0L);
    if (q != 0.0L) entropy -= q * logl(q) / logl(2.0L);
    return round_nearest_even(entropy * 65536.0L);
}

int main(void)
{
    uint32_t previous = 0u;
    uint32_t worst_absolute_probability = 0u;
    long double maximum_absolute_code_error = 0.0L;
    uint32_t probability;

    for (probability = 0u; probability <= UINT32_C(65536); ++probability) {
        uint32_t actual = UINT32_MAX;
        const uint32_t expected = reference_entropy(probability);
        const long double p = (long double)probability / 65536.0L;
        const long double q = 1.0L - p;
        long double entropy = 0.0L;
        long double code_error;

        CHECK(statelis_binary_entropy_q_experiment(probability, &actual));
        CHECK(actual <= UINT32_C(65536));
        if (p != 0.0L) entropy -= p * logl(p) / logl(2.0L);
        if (q != 0.0L) entropy -= q * logl(q) / logl(2.0L);
        code_error = fabsl((long double)actual - entropy * 65536.0L);
        if (code_error > maximum_absolute_code_error) {
            maximum_absolute_code_error = code_error;
            worst_absolute_probability = probability;
        }
        CHECK(actual == expected);
        CHECK(actual >= previous || probability > UINT32_C(32768));
        previous = actual;
    }
    CHECK(previous == 0u);

    for (probability = 0u; probability <= UINT32_C(32768); ++probability) {
        uint32_t actual = UINT32_MAX;
        uint32_t symmetric = UINT32_MAX;
        CHECK(statelis_binary_entropy_q_experiment(probability, &actual));
        CHECK(statelis_binary_entropy_q_experiment(UINT32_C(65536) - probability, &symmetric));
        CHECK(actual == symmetric);
    }
    {
        uint32_t output = UINT32_C(0x13579bdf);
        CHECK(!statelis_binary_entropy_q_experiment(UINT32_C(65537), &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!statelis_binary_entropy_q_experiment(0u, NULL));
        CHECK(!statelis_binary_entropy_q_experiment(UINT32_MAX, &output));
        CHECK(output == UINT32_C(0x13579bdf));
    }

    printf("binary entropy exhaustive logl differential PASS; rounded-code mismatch: 0; max observed absolute error: %.9f Q16.16 codes at p=%u\n",
           (double)maximum_absolute_code_error, worst_absolute_probability);
    return 0;
}
