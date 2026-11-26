#include <stdbool.h>
#include <stdint.h>

#define ONE UINT32_C(65536)
#define Q32_ONE UINT64_C(4294967296)

static uint64_t neg_log2_q32(uint32_t raw)
{
    uint32_t v=raw, exponent=0u, fraction=0u;
    uint64_t z;
    unsigned i;
    while ((v>>1u)!=0u) { v>>=1u; ++exponent; }
    z=(uint64_t)raw << (31u-exponent);
    for (i=0u;i<32u;++i) {
        z=(z*z)>>31u;
        fraction<<=1u;
        if (z>=Q32_ONE) { z>>=1u; fraction|=1u; }
    }
    return ((uint64_t)(16u-exponent)<<32u)-fraction;
}

static uint64_t weighted_entropy_q48(const uint32_t *values,unsigned count)
{
    uint64_t sum=0u;
    unsigned i;
    for (i=0u;i<count;++i) {
        if (values[i]!=0u) sum+=(uint64_t)values[i]*neg_log2_q32(values[i]);
    }
    return sum;
}

bool statelis_mutual_information_binary_q_experiment(const uint32_t joint_q16[4],
                                               uint32_t *mutual_information_q16)
{
    uint64_t total=0u, hx, hy, hxy;
    int64_t information_q48;
    uint64_t quotient, remainder;
    uint32_t rows[2], columns[2];
    unsigned i;

    if ((joint_q16==0)||(mutual_information_q16==0)) return false;
    for (i=0u;i<4u;++i) {
        if ((joint_q16[i]>ONE)||(total>(uint64_t)ONE-joint_q16[i])) return false;
        total+=joint_q16[i];
    }
    if (total!=ONE) return false;
    rows[0]=joint_q16[0]+joint_q16[1];
    rows[1]=joint_q16[2]+joint_q16[3];
    columns[0]=joint_q16[0]+joint_q16[2];
    columns[1]=joint_q16[1]+joint_q16[3];
    hx=weighted_entropy_q48(rows,2u);
    hy=weighted_entropy_q48(columns,2u);
    hxy=weighted_entropy_q48(joint_q16,4u);
    information_q48=(int64_t)hx+(int64_t)hy-(int64_t)hxy;
    if (information_q48<0) information_q48=0;
    quotient=(uint64_t)information_q48>>32u;
    remainder=(uint64_t)information_q48&UINT64_C(0xffffffff);
    if ((remainder>UINT64_C(0x80000000))||
        ((remainder==UINT64_C(0x80000000))&&((quotient&1u)!=0u))) ++quotient;
    if (quotient>ONE) quotient=ONE;
    *mutual_information_q16=(uint32_t)quotient;
    return true;
}
