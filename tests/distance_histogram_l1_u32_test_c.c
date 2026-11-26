#include <statelis/statelis_distance_histogram_l1_u32.h>
#include <assert.h>
#include <stdint.h>

static uint32_t next(uint32_t *s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }
static uint64_t oracle(const uint32_t *a,const uint32_t *b,size_t n) {
    size_t i; uint64_t sum=0u;
    for(i=0u;i<n;++i) sum += a[i]>=b[i] ? (uint64_t)(a[i]-b[i]) : (uint64_t)(b[i]-a[i]);
    return sum;
}
static void check(const uint32_t *a,const uint32_t *b,size_t n) {
    uint64_t got=UINT64_MAX,rev=UINT64_MAX;
    assert(statelis_distance_histogram_l1_u32(a,b,n,&got));
    assert(statelis_distance_histogram_l1_u32(b,a,n,&rev));
    assert(got==oracle(a,b,n) && got==rev);
}
int main(void) {
    uint32_t a,b,code,seed=UINT32_C(0x1936cafe),trial,i,n;
    uint32_t x[64] = {0u},y[64] = {0u};
    /* Exhaust all pairs of vectors of lengths 0..4 over {0,1,2,UINT32_MAX}. */
    for(n=0u;n<=4u;++n) {
        uint32_t total=1u; for(i=0u;i<n;++i) total*=4u;
        for(a=0u;a<total;++a) for(b=0u;b<total;++b) {
            code=a; for(i=0u;i<n;++i){const uint32_t d=code%4u;x[i]=d==3u?UINT32_MAX:d;code/=4u;}
            code=b; for(i=0u;i<n;++i){const uint32_t d=code%4u;y[i]=d==3u?UINT32_MAX:d;code/=4u;}
            check(x,y,n);
        }
    }
    for(trial=0u;trial<100000u;++trial) {
        n=next(&seed)%65u; for(i=0u;i<n;++i){x[i]=next(&seed);y[i]=next(&seed);} check(x,y,n);
    }
    { const uint32_t hi[]={UINT32_MAX,0u,UINT32_MAX}; const uint32_t lo[]={0u,UINT32_MAX,0u};
      uint64_t d=0u; assert(statelis_distance_histogram_l1_u32(hi,lo,3u,&d)); assert(d==UINT64_C(12884901885)); }
    {uint64_t d=77u; assert(statelis_distance_histogram_l1_u32(0,0,0u,&d)&&d==0u);
      d=77u; assert(!statelis_distance_histogram_l1_u32(0,y,1u,&d)&&d==77u);
      assert(!statelis_distance_histogram_l1_u32(x,y,1u,0));}
    return 0;
}
