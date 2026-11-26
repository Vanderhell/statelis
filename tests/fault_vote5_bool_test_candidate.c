#include <statelis/statelis_fault_vote5_bool.h>
#include <assert.h>
#include <stdio.h>
int main(void){for(unsigned x=0;x<32;x++){bool a=x&1u,b=x&2u,c=x&4u,d=x&8u,e=x&16u;unsigned n=(unsigned)a+(unsigned)b+(unsigned)c+(unsigned)d+(unsigned)e;assert(statelis_fault_vote5_bool(a,b,c,d,e)==(n>=3));}puts("PASS all 32 input combinations");return 0;}
