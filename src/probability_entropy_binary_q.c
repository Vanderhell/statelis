#include <statelis/statelis_probability_entropy_binary_q.h>
#include <statelis/statelis_bernoulli_loglik_q.h>
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t a=neg?(uint64_t)(-n):(uint64_t)n,q=a/d,r=a%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return neg?-(int64_t)q:(int64_t)q;}
bool statelis_probability_entropy_binary_q(uint32_t p,uint32_t*out){if(!out||p>65536u)return false;int32_t l1=0,l0=0;if(p&& !statelis_bernoulli_loglik_q(p,1,&l1))return false;if(p<65536u&&!statelis_bernoulli_loglik_q(p,0,&l0))return false;int64_t n=-(int64_t)p*l1-(int64_t)(65536u-p)*l0;int64_t h=div_even(n,65536u);if(h<0||h>UINT32_MAX)return false;*out=(uint32_t)h;return true;}
