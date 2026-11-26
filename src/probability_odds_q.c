#include <statelis/statelis_probability_odds_q.h>
bool statelis_probability_odds_q(uint32_t p,uint32_t*out){if(!out||p>=65536u)return false;uint64_t n=(uint64_t)p*65536u,d=65536u-p,q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))q++;*out=(uint32_t)q;return true;}
