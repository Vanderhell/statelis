#include "../include/pc_accumulate_minmax_i32.h"
#include <limits.h>
#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
int main(void){pc_accumulate_minmax_i32_state s={0,0,false};
 CHECK(pc_accumulate_minmax_i32(0,&s)&&s.minimum==0&&s.maximum==0&&s.initialized);
 CHECK(pc_accumulate_minmax_i32(INT32_MAX,&s)&&s.minimum==0&&s.maximum==INT32_MAX);
 CHECK(pc_accumulate_minmax_i32(INT32_MIN,&s)&&s.minimum==INT32_MIN&&s.maximum==INT32_MAX);
 CHECK(pc_accumulate_minmax_i32(4,&s)&&s.minimum==INT32_MIN&&s.maximum==INT32_MAX);
 CHECK(!pc_accumulate_minmax_i32(1,0));
 {pc_accumulate_minmax_i32_state bad={5,4,true},old=bad; CHECK(!pc_accumulate_minmax_i32(3,&bad)); CHECK(bad.minimum==old.minimum&&bad.maximum==old.maximum&&bad.initialized);}
 return 0;}
