#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_probability_bayes_binary_q.h>
static uint32_t ref(uint32_t p,uint32_t t,uint32_t f,uint32_t y){uint64_t a=y?t:65536u-t,b=y?f:65536u-f,n=(uint64_t)p*a,d=n+(uint64_t)(65536u-p)*b,z=n*65536u,q=z/d,r=z%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return (uint32_t)q;}
int main(void){const uint32_t v[]={0,1,2,16384,32767,32768,32769,49152,65534,65535,65536};for(unsigned i=0;i<11;i++)for(unsigned j=0;j<11;j++)for(unsigned k=0;k<11;k++)for(uint32_t y=0;y<2;y++){uint32_t o=77;uint64_t a=y?v[j]:65536u-v[j],b=y?v[k]:65536u-v[k],d=(uint64_t)v[i]*a+(uint64_t)(65536u-v[i])*b;int ok=statelis_probability_bayes_binary_q(v[i],v[j],v[k],y,&o);if((d==0&&ok)||(d&&(!ok||o!=ref(v[i],v[j],v[k],y))))return 1;}
 uint32_t o=91;if(statelis_probability_bayes_binary_q(0,65536,0,1,&o)||o!=91||statelis_probability_bayes_binary_q(65537,0,0,0,&o)||o!=91||statelis_probability_bayes_binary_q(0,0,0,2,&o)||o!=91||statelis_probability_bayes_binary_q(0,0,0,0,NULL))return 2;puts("11^3 x 2 exact cases incl impossible evidence, invalid preservation PASS");return 0;}
