#include <statelis/statelis_odds_probability_q.h>
bool statelis_odds_probability_q(uint32_t odds,uint32_t*out){if(!out)return false;uint64_t n=(uint64_t)odds*65536u,d=(uint64_t)odds+65536u,q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))q++;*out=(uint32_t)q;return true;}
