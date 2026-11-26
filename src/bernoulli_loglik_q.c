#include <statelis/statelis_bernoulli_loglik_q.h>
#include <stddef.h>
#define S30 (INT64_C(1)<<30)
#define LN2 INT64_C(744261118)
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t a=neg?(uint64_t)(-n):(uint64_t)n,q=a/d,r=a%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return neg?-(int64_t)q:(int64_t)q;}
static int64_t ln_q30(uint32_t x){int64_t k=0;uint64_t norm=x;while(norm<32768u){norm<<=1u;k--;}uint64_t m=norm<<14u;int64_t z=div_even((int64_t)((m-S30)*S30),m+S30),z2=div_even(z*z,S30),term=z,sum=z;for(unsigned i=1;i<=24u;i++){term=div_even(term*z2,S30);sum+=div_even(term,2u*i+1u);}return 2*sum+k*LN2;}
bool statelis_bernoulli_loglik_q(uint32_t p,uint32_t outcome,int32_t*out){if(!out||p>65536u||outcome>1u)return false;uint32_t selected=outcome?p:65536u-p;if(selected==0u)return false;int64_t result=div_even(ln_q30(selected),UINT64_C(1)<<14u);if(result<INT32_MIN||result>INT32_MAX)return false;*out=(int32_t)result;return true;}
