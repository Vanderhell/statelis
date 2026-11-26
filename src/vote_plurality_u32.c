#include <statelis/statelis_plurality.h>
bool statelis_vote_plurality_u32_experiment(const uint32_t*v,size_t n,uint32_t*out,size_t*out_count){if(!v||!out||!out_count||n==0)return false;uint32_t best=v[0];size_t best_n=0;for(size_t i=0;i<n;i++){size_t c=0;for(size_t j=0;j<n;j++)if(v[j]==v[i])c++;if(c>best_n){best=v[i];best_n=c;}}*out=best;*out_count=best_n;return true;}
