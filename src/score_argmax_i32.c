#include <statelis/statelis_score_argmax.h>
bool statelis_score_argmax_i32_experiment(const int32_t*s,size_t n,size_t*out){if(!s||!out||n==0)return false;size_t best=0;for(size_t i=1;i<n;i++)if(s[i]>s[best])best=i;*out=best;return true;}
