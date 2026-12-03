#include <statelis/statelis_fraction_mediant_i32.h>
#include <limits.h>
#include <stddef.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    int32_t n = 7, d = 8;
    CHECK(statelis_fraction_mediant_i32(1, 3, 1, 2, &n, &d) && n == 2 && d == 5);
    CHECK(statelis_fraction_mediant_i32(1, -3, -1, 2, &n, &d) && n == -2 && d == 5);
    CHECK(statelis_fraction_mediant_i32(0, 1, 0, 1, &n, &d) && n == 0 && d == 1);
    CHECK(statelis_fraction_mediant_i32(INT32_MIN, 1, INT32_MAX, 1, &n, &d) && n == -1 && d == 2);
    CHECK(statelis_fraction_mediant_i32(0, INT32_MIN, 0, 1, &n, &d) && n == 0 && d == 1);
    n = 123;
    d = 456;
    CHECK(!statelis_fraction_mediant_i32(1, 0, 1, 2, &n, &d) && n == 123 && d == 456);
    CHECK(!statelis_fraction_mediant_i32(1, INT32_MIN, 1, INT32_MIN, &n, &d) && n == 123 && d == 456);
    CHECK(!statelis_fraction_mediant_i32(1, 2, 1, 3, &n, &n) && n == 123);
    CHECK(!statelis_fraction_mediant_i32(1, 2, 1, 3, NULL, &d) && d == 456);
    return 0;
}
