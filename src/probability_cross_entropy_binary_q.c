#include <statelis/statelis_probability_cross_entropy_binary_q.h>
#include <statelis/statelis_bernoulli_loglik_q.h>
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t a=neg?(uint64_t)(-n):(uint64_t)n,q=a/d,r=a%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return neg?-(int64_t)q:(int64_t)q;}
bool statelis_probability_cross_entropy_binary_q(uint32_t target,uint32_t pred,uint32_t*out){if(!out||target>65536u||pred>65536u)return false;int32_t l1=0,l0=0;if(target&&!statelis_bernoulli_loglik_q(pred,1,&l1))return false;if(target<65536u&&!statelis_bernoulli_loglik_q(pred,0,&l0))return false;int64_t n=-(int64_t)target*l1-(int64_t)(65536u-target)*l0;int64_t h=div_even(n,65536u);if(h<0||h>UINT32_MAX)return false;*out=(uint32_t)h;return true;}
