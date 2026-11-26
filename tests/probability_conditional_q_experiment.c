#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_probability_conditional_q.h>
static uint32_t ref(uint32_t j,uint32_t c){uint64_t n=(uint64_t)j*65536u,a=n/c,r=n%c;if(r>c-r||(r==c-r&&(a&1u)))a++;return(uint32_t)a;}
int main(void){for(uint32_t c=256;c<=65536u;c+=256u)for(uint32_t j=0;j<=c;j+=256u){uint32_t x;if(!statelis_probability_conditional_q(j,c,&x)||x!=ref(j,c)||x>65536u)return 1;}const uint32_t c[]={1,2,3,32768,65535,65536};for(unsigned i=0;i<6;i++){uint32_t x;if(!statelis_probability_conditional_q(0,c[i],&x)||x!=0||!statelis_probability_conditional_q(c[i],c[i],&x)||x!=65536u)return 2;}uint32_t o=77;if(statelis_probability_conditional_q(1,0,&o)||o!=77||statelis_probability_conditional_q(2,1,&o)||o!=77||statelis_probability_conditional_q(0,65537,&o)||o!=77||statelis_probability_conditional_q(0,1,NULL))return 3;puts("coarse legal joint/condition grid, endpoints, impossible/zero/out-of-range preservation PASS");return 0;}