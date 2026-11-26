#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static uint64_t neg_log2_q32(uint32_t p)
{
    uint32_t v=p,e=0u,f=0u;
    uint64_t z;
    while((v>>1u)!=0u){v>>=1u;++e;}
    z=(uint64_t)p<<(31u-e);
    for(unsigned i=0u;i<32u;++i){z=(z*z)>>31u;f<<=1u;if(z>=(UINT64_C(1)<<32u)){z>>=1u;f|=1u;}}
    return ((uint64_t)(16u-e)<<32u)-f;
}
bool statelis_binary_entropy_q_experiment(uint32_t p,uint32_t *out)
{
    uint32_t q;uint64_t w,k,r;
    if(out==NULL||p>UINT32_C(65536))return false;
    if(p==0u||p==UINT32_C(65536)){*out=0u;return true;}
    q=UINT32_C(65536)-p;
    w=(uint64_t)p*neg_log2_q32(p)+(uint64_t)q*neg_log2_q32(q);
    k=w>>32u;r=w&UINT64_C(0xffffffff);
    if(r>UINT64_C(0x80000000)||(r==UINT64_C(0x80000000)&&(k&1u)))++k;
    *out=(uint32_t)k;return true;
}
