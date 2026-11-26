#include <statelis/statelis_fraction_mediant_i32.h>
#include <limits.h>
#include <stddef.h>

static uint64_t gcd_u64(uint64_t a, uint64_t b)
{
    while (b != 0u) { uint64_t r = a % b; a = b; b = r; }
    return a;
}
static uint64_t abs_i64_u64(int64_t x)
{
    return x < 0 ? (uint64_t)(-(x + 1)) + 1u : (uint64_t)x;
}

bool statelis_fraction_mediant_i32(int32_t a_num, int32_t a_den,
                             int32_t b_num, int32_t b_den,
                             int32_t *result_num, int32_t *result_den)
{
    int64_t an = a_num, ad = a_den, bn = b_num, bd = b_den;
    int64_t n, d;
    uint64_t g;
    if (result_num == NULL || result_den == NULL || result_num == result_den ||
        ad == 0 || bd == 0) return false;
    if (ad < 0) { an = -an; ad = -ad; }
    if (bd < 0) { bn = -bn; bd = -bd; }
    g = gcd_u64(abs_i64_u64(an), (uint64_t)ad);
    an /= (int64_t)g; ad /= (int64_t)g;
    g = gcd_u64(abs_i64_u64(bn), (uint64_t)bd);
    bn /= (int64_t)g; bd /= (int64_t)g;
    n = an + bn;
    d = ad + bd;
    g = gcd_u64(abs_i64_u64(n), (uint64_t)d);
    n /= (int64_t)g;
    d /= (int64_t)g;
    if (n < INT32_MIN || n > INT32_MAX || d > INT32_MAX) return false;
    *result_num = (int32_t)n;
    *result_den = (int32_t)d;
    return true;
}
