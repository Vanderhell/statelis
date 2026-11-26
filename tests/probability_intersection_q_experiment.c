#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_probability_intersection_q.h>
static uint32_t ref(uint32_t p,uint32_t q){uint64_t n=(uint64_t)p*q,a=n/65536u,r=n%65536u;if(r>65536u-r||(r==65536u-r&&(a&1u)))a++;return(uint32_t)a;}
int main(void){for(uint32_t p=0;p<=65536u;p+=256u)for(uint32_t q=0;q<=65536u;q+=256u){uint32_t a;if(!statelis_probability_intersection_q(p,q,&a)||a!=ref(p,q))return 1;}const uint32_t e[]={0,1,3,32768,65535,65536};for(unsigned i=0;i<6;i++)for(unsigned j=0;j<6;j++){uint32_t a,b;if(!statelis_probability_intersection_q(e[i],e[j],&a)||!statelis_probability_intersection_q(e[j],e[i],&b)||a!=b||a>e[i]||a>e[j])return 2;}uint32_t o=77;if(statelis_probability_intersection_q(65537,0,&o)||o!=77||statelis_probability_intersection_q(0,0,NULL))return 3;puts("coarse grid, boundary symmetry/range and invalid preservation PASS");return 0;}