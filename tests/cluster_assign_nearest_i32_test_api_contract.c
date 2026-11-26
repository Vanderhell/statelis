#include <stdint.h>
#include <stddef.h>
#include <statelis/statelis_cluster_assign_nearest_i32.h>
int main(void){int32_t c[2]={INT32_MIN,INT32_MAX};uint8_t i=99u;
 if(!statelis_cluster_assign_nearest_i32(c,2u,0,&i)||i!=1u)return 1;
 if(!statelis_cluster_assign_nearest_i32(c,2u,INT32_MAX,&i)||i!=1u)return 2;
 i=99u;if(statelis_cluster_assign_nearest_i32(c,0u,0,&i)||i!=99u)return 3;
 if(statelis_cluster_assign_nearest_i32(c,9u,0,&i)||i!=99u)return 4;
 if(statelis_cluster_assign_nearest_i32(NULL,2u,0,&i)||i!=99u)return 5;
 if(statelis_cluster_assign_nearest_i32(c,2u,0,NULL))return 6;
 return 0;}
