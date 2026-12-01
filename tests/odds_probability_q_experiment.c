#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <statelis/statelis_odds_probability_q.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

/* Independent exact oracle: binary-search the rounded Q16 result, then use
 * exact product distances to choose the nearest value (ties to even). */
static uint32_t reference_probability(uint32_t odds)
{
    const uint64_t numerator = (uint64_t)odds * UINT64_C(65536);
    const uint64_t denominator = (uint64_t)odds + UINT64_C(65536);
    uint64_t low = 0u;
    uint64_t high = UINT64_C(65537);
    uint64_t remainder;

    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * denominator <= numerator) low = middle;
        else high = middle;
    }
    remainder = numerator - low * denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (low & 1u) != 0u)) {
        ++low;
    }
    return (uint32_t)low;
}

static int check_value(uint32_t odds)
{
    uint32_t actual = UINT32_C(0xa5a5a5a5);
    const uint32_t expected = reference_probability(odds);
    if (!statelis_odds_probability_q(odds, &actual)) return 1;
    if (actual != expected || actual > UINT32_C(65536)) return 2;
    return 0;
}

int main(void)
{
    static const uint32_t boundaries[] = {
        0u, 1u, 2u, 32767u, 32768u, 65535u, 65536u, 65537u,
        UINT32_MAX / 2u, UINT32_MAX - 1u, UINT32_MAX
    };
    uint32_t seed = UINT32_C(0x9e3779b9);
    unsigned iteration;
    size_t i;

    for (i = 0u; i < sizeof(boundaries) / sizeof(boundaries[0]); ++i)
        CHECK(check_value(boundaries[i]) == 0);
    for (uint32_t odds = 0u; odds < UINT32_C(65536); ++odds)
        CHECK(check_value(odds) == 0);
    for (iteration = 0u; iteration < 100000u; ++iteration)
        CHECK(check_value(next_u32(&seed)) == 0);
    CHECK(check_value(UINT32_MAX) == 0);
    CHECK(!statelis_odds_probability_q(0u, NULL));

    puts("odds-to-probability exhaustive low domain and 100000 full-width exact-reference cases PASS");
    return 0;
}
