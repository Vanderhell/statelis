#include <statelis/statelis_probability_intersection_q.h>
bool statelis_probability_intersection_q(uint32_t p,uint32_t q,uint32_t*out){if(!out||p>65536u||q>65536u)return false;uint64_t product=(uint64_t)p*q,s=65536u,whole=product/s,rem=product%s;if(rem>s-rem||(rem==s-rem&&(whole&1u)))whole++;*out=(uint32_t)whole;return true;}
