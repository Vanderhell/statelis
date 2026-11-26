#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_bernoulli_loglik_q.h>
int main(void){const uint32_t ps[]={0,1,2,32767,32768,32769,65534,65535,65536};for(unsigned i=0;i<9;i++)for(uint32_t y=0;y<2;y++){int32_t o=77;uint32_t p=ps[i],s=y?p:65536u-p;if(s==0){if(statelis_bernoulli_loglik_q(p,y,&o)||o!=77)return 1;}else if(!statelis_bernoulli_loglik_q(p,y,&o))return 2;}int32_t o=77;if(statelis_bernoulli_loglik_q(65537,0,&o)||o!=77||statelis_bernoulli_loglik_q(1,2,&o)||o!=77||statelis_bernoulli_loglik_q(0,1,NULL))return 3;puts("probability/outcome boundaries, impossible observations and invalid preservation PASS");return 0;}