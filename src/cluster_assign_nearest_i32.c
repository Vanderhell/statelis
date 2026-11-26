#include <statelis/statelis_cluster_assign_nearest_i32.h>
#include <stddef.h>
static uint64_t abs_difference(int32_t a,int32_t b){int64_t d=(int64_t)a-(int64_t)b;return d<0?(uint64_t)(-d):(uint64_t)d;}
bool statelis_cluster_assign_nearest_i32(const int32_t *centers,uint8_t count,int32_t sample,uint8_t *center_index){
 uint8_t i,best=0u;uint64_t best_distance;
 if(centers==NULL||center_index==NULL||count==0u||count>STATELIS_CLUSTER_ASSIGN_NEAREST_MAX_CENTERS)return false;
 best_distance=abs_difference(sample,centers[0]);
 for(i=1u;i<count;++i){uint64_t d=abs_difference(sample,centers[i]);if(d<best_distance){best=i;best_distance=d;}}
 *center_index=best;return true;
}
