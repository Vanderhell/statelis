#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_probability_mix_q.h>
static uint32_t ref(uint32_t p,uint32_t q,uint32_t a){uint64_t n=(uint64_t)a*p+(uint64_t)(65536u-a)*q,x=n/65536u,r=n%65536u;if(r>65536u-r||(r==65536u-r&&(x&1u)))x++;return(uint32_t)x;}
int main(void){for(uint32_t p=0;p<=65536u;p+=4096u)for(uint32_t q=0;q<=65536u;q+=4096u)for(uint32_t a=0;a<=65536u;a+=4096u){uint32_t x;if(!statelis_probability_mix_q(p,q,a,&x)||x!=ref(p,q,a)||x<(p<q?p:q)||x>(p>q?p:q))return 1;}uint32_t o=77;if(statelis_probability_mix_q(65537,0,0,&o)||o!=77||statelis_probability_mix_q(0,0,65537,&o)||o!=77||statelis_probability_mix_q(0,0,0,NULL))return 2;puts("17^3 grid, convex bounds, endpoints, invalid preservation PASS");return 0;}