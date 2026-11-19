#include "pc_probability_conditional_q.h"
bool pc_probability_conditional_q(uint32_t joint,uint32_t condition,uint32_t*out){if(!out||joint>65536u||condition==0u||condition>65536u||joint>condition)return false;uint64_t numerator=(uint64_t)joint*65536u,whole=numerator/condition,rem=numerator%condition;if(rem>condition-rem||(rem==condition-rem&&(whole&1u)))whole++;*out=(uint32_t)whole;return true;}
