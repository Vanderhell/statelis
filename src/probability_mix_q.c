#include <statelis/statelis_probability_mix_q.h>
bool statelis_probability_mix_q(uint32_t p,uint32_t q,uint32_t a,uint32_t*out){if(!out||p>65536u||q>65536u||a>65536u)return false;uint64_t n=(uint64_t)a*p+(uint64_t)(65536u-a)*q,whole=n/65536u,rem=n%65536u;if(rem>65536u-rem||(rem==65536u-rem&&(whole&1u)))whole++;*out=(uint32_t)whole;return true;}
