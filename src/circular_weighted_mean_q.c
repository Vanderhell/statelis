#include <statelis/statelis_circular_weighted_mean_q.h>

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static const int64_t atan_turns_q32[31] = {
    INT64_C(536870912), INT64_C(316933406), INT64_C(167458907), INT64_C(85004756),
    INT64_C(42667331), INT64_C(21354465), INT64_C(10679838), INT64_C(5340245),
    INT64_C(2670163), INT64_C(1335087), INT64_C(667544), INT64_C(333772),
    INT64_C(166886), INT64_C(83443), INT64_C(41722), INT64_C(20861),
    INT64_C(10430), INT64_C(5215), INT64_C(2608), INT64_C(1304), INT64_C(652),
    INT64_C(326), INT64_C(163), INT64_C(81), INT64_C(41), INT64_C(20),
    INT64_C(10), INT64_C(5), INT64_C(3), INT64_C(1), INT64_C(1)
};

#define Q31_CORDIC_GAIN_INV INT64_C(1304065748)
#define PHASE_QUARTER UINT32_C(0x40000000)
#define PHASE_HALF UINT32_C(0x80000000)
#define PHASE_THREE_QUARTERS UINT32_C(0xc0000000)

static int64_t shift_zero(int64_t value, unsigned shift)
{
    uint64_t magnitude = value < 0 ? (uint64_t)(-value) : (uint64_t)value;
    int64_t quotient = (int64_t)(magnitude >> shift);
    return value < 0 ? -quotient : quotient;
}

static int32_t clamp_q31(int64_t value)
{
    if (value > INT32_MAX) return INT32_MAX;
    if (value < INT32_MIN) return INT32_MIN;
    return (int32_t)value;
}

static void phase_to_unit_vector(uint32_t phase, int32_t *cosine_q31,
                                 int32_t *sine_q31)
{
    int64_t x = Q31_CORDIC_GAIN_INV;
    int64_t y = 0;
    int64_t z;
    bool negate = false;
    unsigned i;

    if (phase <= PHASE_QUARTER) {
        z = (int64_t)phase;
    } else if (phase < PHASE_THREE_QUARTERS) {
        z = (int64_t)phase - (int64_t)PHASE_HALF;
        negate = true;
    } else {
        z = (int64_t)phase - INT64_C(4294967296);
    }

    for (i = 0u; i < 31u; ++i) {
        int64_t sx = shift_zero(x, i);
        int64_t sy = shift_zero(y, i);
        if (z >= 0) {
            x -= sy;
            y += sx;
            z -= atan_turns_q32[i];
        } else {
            x += sy;
            y -= sx;
            z += atan_turns_q32[i];
        }
    }
    if (negate) {
        x = -x;
        y = -y;
    }
    *cosine_q31 = clamp_q31(x);
    *sine_q31 = clamp_q31(y);
}

static int64_t divide_round_even(int64_t numerator, uint64_t denominator)
{
    uint64_t magnitude = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
    uint64_t quotient = magnitude / denominator;
    uint64_t remainder = magnitude % denominator;
    uint64_t twice_remainder = remainder * UINT64_C(2);
    if (twice_remainder > denominator ||
        (twice_remainder == denominator && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return numerator < 0 ? -(int64_t)quotient : (int64_t)quotient;
}

static uint32_t sqrt_round_nearest_even(uint64_t value)
{
    uint64_t lo = 0u;
    uint64_t hi = UINT64_C(3037000500);
    uint64_t root;
    uint64_t delta;
    while (lo + UINT64_C(1) < hi) {
        uint64_t mid = lo + (hi - lo) / UINT64_C(2);
        if (mid * mid <= value) lo = mid;
        else hi = mid;
    }
    root = lo;
    delta = value - root * root;
    if (delta > root) ++root;
    if (root > UINT64_C(2147483648)) root = UINT64_C(2147483648);
    return (uint32_t)root;
}

static uint32_t vector_phase(int32_t x_q31, int32_t y_q31)
{
    int64_t x = x_q31;
    int64_t y = y_q31;
    int64_t z = 0;
    unsigned i;
    if (x < 0) {
        z = y >= 0 ? INT64_C(2147483648) : -INT64_C(2147483648);
        x = -x;
        y = -y;
    }
    for (i = 0u; i < 31u; ++i) {
        int64_t sx = shift_zero(x, i);
        int64_t sy = shift_zero(y, i);
        if (y > 0) {
            x += sy;
            y -= sx;
            z += atan_turns_q32[i];
        } else if (y < 0) {
            x -= sy;
            y += sx;
            z -= atan_turns_q32[i];
        }
    }
    return (uint32_t)(uint64_t)z;
}

bool statelis_circular_weighted_mean_q(const uint32_t *phases_q0_32,
                                const uint16_t *weights,
                                uint8_t count,
                                uint32_t min_resultant_q1_31,
                                statelis_circular_weighted_mean_q_result *result)
{
    int64_t sum_x = 0;
    int64_t sum_y = 0;
    uint64_t total_weight = 0u;
    uint8_t i;

    if (phases_q0_32 == NULL || weights == NULL || result == NULL ||
        count == 0u || count > STATELIS_CIRCULAR_WEIGHTED_MEAN_Q_MAX_COUNT ||
        min_resultant_q1_31 > UINT32_C(2147483648)) {
        return false;
    }

    for (i = 0u; i < count; ++i) {
        int32_t cosine_q31;
        int32_t sine_q31;
        phase_to_unit_vector(phases_q0_32[i], &cosine_q31, &sine_q31);
        sum_x += (int64_t)cosine_q31 * (int64_t)weights[i];
        sum_y += (int64_t)sine_q31 * (int64_t)weights[i];
        total_weight += weights[i];
    }
    if (total_weight == 0u || (sum_x == 0 && sum_y == 0)) {
        return false;
    }

    {
        int32_t mean_x = clamp_q31(divide_round_even(sum_x, total_weight));
        int32_t mean_y = clamp_q31(divide_round_even(sum_y, total_weight));
        if (mean_x == 0 && mean_y == 0) {
            return false;
        }
        uint64_t ax = mean_x < 0 ? (uint64_t)(-(int64_t)mean_x) : (uint64_t)mean_x;
        uint64_t ay = mean_y < 0 ? (uint64_t)(-(int64_t)mean_y) : (uint64_t)mean_y;
        uint64_t norm_squared = ax * ax + ay * ay;
        statelis_circular_weighted_mean_q_result value;
        value.resultant_q1_31 = sqrt_round_nearest_even(norm_squared);
        if (value.resultant_q1_31 <= min_resultant_q1_31) {
            return false;
        }
        value.phase_q0_32 = vector_phase(mean_x, mean_y);
        *result = value;
    }
    return true;
}
