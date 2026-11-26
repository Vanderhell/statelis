#include <statelis/statelis_mod_average_u32.h>
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    CHECK(statelis_mod_average_u32(0u, 0u) == 0u);
    CHECK(statelis_mod_average_u32(1u, 2u) == 1u);
    CHECK(statelis_mod_average_u32(2u, 3u) == 2u);
    CHECK(statelis_mod_average_u32(0u, UINT32_MAX) == UINT32_MAX / 2u);
    CHECK(statelis_mod_average_u32(UINT32_MAX, UINT32_MAX) == UINT32_MAX);
    CHECK(statelis_mod_average_u32(0x80000000u, 0xffffffffu) == 0xbfffffffu);
    CHECK(statelis_mod_average_u32(100u, 10u) == 55u);
    return 0;
}
