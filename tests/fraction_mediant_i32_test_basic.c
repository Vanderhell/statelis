#include <statelis/statelis_fraction_mediant_i32.h>
#include <limits.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    int32_t n = 7, d = 8;
    CHECK(statelis_fraction_mediant_i32(1, 3, 1, 2, &n, &d) && n == 2 && d == 5);
    CHECK(statelis_fraction_mediant_i32(1, -3, -1, 2, &n, &d) && n == -2 && d == 5);
    CHECK(statelis_fraction_mediant_i32(0, 1, 0, 1, &n, &d) && n == 0 && d == 1);
    d = 8;
    CHECK(!statelis_fraction_mediant_i32(1, 0, 1, 2, &n, &d) && d == 8);
    CHECK(!statelis_fraction_mediant_i32(1, 2, 1, 3, &n, &n));
    return 0;
}
