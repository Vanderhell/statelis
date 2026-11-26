#include <stdint.h>
#include <stddef.h>
#include <statelis/statelis_classify_argmax_margin_i32.h>
int main(void) {
 int32_t a[2]={INT32_MIN,INT32_MAX}; uint8_t w=9u; uint32_t m=77u; union { uint8_t w; uint32_t m; } alias;
 if(!statelis_classify_argmax_margin_i32(a,2u,&w,&m)||w!=1u||m!=UINT32_MAX) return 1;
 w=9u;m=77u;
 if(statelis_classify_argmax_margin_i32(a,1u,&w,&m)||w!=9u||m!=77u) return 2;
 if(statelis_classify_argmax_margin_i32(a,9u,&w,&m)||w!=9u||m!=77u) return 3;
 if(statelis_classify_argmax_margin_i32(NULL,2u,&w,&m)||w!=9u||m!=77u) return 4;
 if(statelis_classify_argmax_margin_i32(a,2u,NULL,&m)||m!=77u) return 5;
 if(statelis_classify_argmax_margin_i32(a,2u,&w,NULL)||w!=9u) return 6;
 if(statelis_classify_argmax_margin_i32(a,2u,&alias.w,&alias.m)) return 7;
 return 0;
}
