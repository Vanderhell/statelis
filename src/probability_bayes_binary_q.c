#include <statelis/statelis_probability_bayes_binary_q.h>
bool statelis_probability_bayes_binary_q(uint32_t prior,uint32_t lt,uint32_t lf,uint32_t observed,uint32_t*out){
 if(!out||prior>65536u||lt>65536u||lf>65536u||observed>1u)return false;
 uint64_t s=observed?lt:65536u-lt, f=observed?lf:65536u-lf;
 uint64_t n=(uint64_t)prior*s, d=n+(uint64_t)(65536u-prior)*f;
 if(d==0)return false;
 uint64_t scaled=n*65536u,q=scaled/d,r=scaled%d;
 if(r>d-r||(r==d-r&&(q&1u)))q++;
 *out=(uint32_t)q;return true;
}
