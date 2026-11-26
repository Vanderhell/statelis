#include "pc_mod_average_u32.h"

uint32_t pc_mod_average_u32(uint32_t a, uint32_t b)
{
    return (a & b) + ((a ^ b) >> 1);
}
