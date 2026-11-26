#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_probability_odds_q.h>
static uint32_t ref(uint32_t p){uint64_t n=(uint64_t)p*65536u,d=65536u-p,q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return(uint32_t)q;}
int main(void){for(uint32_t p=0;p<65536u;p++){uint32_t o;if(!statelis_probability_odds_q(p,&o)||o!=ref(p))return 1;}uint32_t o=77;if(statelis_probability_odds_q(65536,&o)||o!=77||statelis_probability_odds_q(UINT32_MAX,&o)||o!=77||statelis_probability_odds_q(0,NULL))return 2;uint32_t hi;if(!statelis_probability_odds_q(65535,&hi)||hi!=UINT32_C(0xFFFF0000))return 3;puts("all 65,536 finite Q16.16 probabilities, exact rational division, p=1/invalid preservation PASS");return 0;}