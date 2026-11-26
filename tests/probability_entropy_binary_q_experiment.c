#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <statelis/statelis_probability_entropy_binary_q.h>
int main(void){uint32_t vals[]={0,1,2,16384,32767,32768,32769,49152,65534,65535,65536};for(unsigned i=0;i<11;i++){uint32_t h=99;if(!statelis_probability_entropy_binary_q(vals[i],&h))return 1;if((vals[i]==0||vals[i]==65536)&&h!=0)return 2;if(vals[i]==32768&&h<45425)return 3;}uint32_t o=77;if(statelis_probability_entropy_binary_q(65537,&o)||o!=77||statelis_probability_entropy_binary_q(0,NULL))return 4;puts("probability endpoints, symmetry center, invalid preservation PASS");return 0;}