#include <statelis/statelis_remove_mean_i32.h>
#include <stddef.h>

bool statelis_remove_mean_i32_experiment(const int32_t *input,uint32_t count,int64_t *output,int32_t *mean_out)
{
    int64_t sum=0,mean64;
    uint64_t magnitude,quotient,remainder;
    if(input==NULL||count==0u||output==NULL||mean_out==NULL)return false;
    for(uint32_t i=0;i<count;i++)sum+=(int64_t)input[i];
    magnitude=sum<0?(uint64_t)(-sum):(uint64_t)sum;
    quotient=magnitude/count;
    remainder=magnitude%count;
    if(remainder>(uint64_t)count-remainder||
       (remainder==(uint64_t)count-remainder&&(quotient&1u)!=0u))++quotient;
    mean64=sum<0?-(int64_t)quotient:(int64_t)quotient;
    for(uint32_t i=0;i<count;i++)output[i]=(int64_t)input[i]-mean64;
    *mean_out=(int32_t)mean64;
    return true;
}
