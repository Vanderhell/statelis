#include <statelis/statelis_cluster_update_center_i32.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
static int64_t rounded_mean(int64_t sum,uint32_t count)
{
    int64_t divisor=(int64_t)count;
    int64_t q=sum/divisor;
    int64_t r=sum%divisor;
    uint64_t ar=(uint64_t)(r<0?-r:r);
    if(ar*UINT64_C(2)>(uint64_t)divisor ||
       (ar*UINT64_C(2)==(uint64_t)divisor && q%INT64_C(2)!=0)) {
        q+=sum<0?-INT64_C(1):INT64_C(1);
    }
    return q;
}
bool statelis_cluster_update_center_i32(int32_t sample,int64_t *sum,
                                  uint32_t *count,int32_t *center)
{
    int64_t next_sum;
    int64_t next_center;
    uint32_t next_count;
    if(sum==NULL||count==NULL||center==NULL ||
       (void *)sum==(void *)count || (void *)sum==(void *)center ||
       (void *)count==(void *)center || *count==UINT32_MAX ||
       (*count==0u && *sum!=0)) return false;
    if((sample>0 && *sum>INT64_MAX-(int64_t)sample) ||
       (sample<0 && *sum<INT64_MIN-(int64_t)sample)) return false;
    next_sum=*sum+(int64_t)sample;
    next_count=*count+1u;
    next_center=rounded_mean(next_sum,next_count);
    if(next_center<INT32_MIN || next_center>INT32_MAX) return false;
    *center=(int32_t)next_center;
    *sum=next_sum;
    *count=next_count;
    return true;
}
