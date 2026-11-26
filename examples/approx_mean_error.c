#include <statelis/statelis_approx_mean_error_q.h>
int main(void) { const int32_t a[2]={1,3}, b[2]={0,4}; statelis_approx_mean_error_q_result r; return statelis_approx_mean_error_q(a,b,2u,&r)&&r.error_sum==2u?0:1; }
