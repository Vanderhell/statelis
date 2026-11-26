#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_odds_probability_q.h>
static uint32_t ref(uint32_t o){uint64_t n=(uint64_t)o*65536u,d=(uint64_t)o+65536u,q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return(uint32_t)q;}
int main(void){for(uint32_t o=0;o<65536u;o++){uint32_t p;if(!statelis_odds_probability_q(o,&p)||p!=ref(o))return 1;}const uint32_t x[]={65535,65536,65537,UINT32_MAX-1u,UINT32_MAX};for(unsigned i=0;i<5;i++){uint32_t p;if(!statelis_odds_probability_q(x[i],&p)||p!=ref(x[i])||p>65536u)return 2;}if(statelis_odds_probability_q(0,NULL))return 3;puts("65,536 low odds + UINT32 upper boundaries vs exact rational oracle PASS");return 0;}