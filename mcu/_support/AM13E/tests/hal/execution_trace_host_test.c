/* UNIT clock/register primitives only, never native measurements. */
#include "execution_trace.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
uint32_t e62_unit_clock,e62_unit_mask,e62_unit_ipsr,e62_unit_running=1U;
extern volatile uint32_t am13e_execution_trace_seq,am13e_execution_trace_overflow;
extern volatile uint32_t am13e_execution_trace_first[64][12];
extern volatile uint32_t am13e_execution_trace_ring[256][12];
extern volatile uint32_t am13e_execution_trace_stats[10][3];
int main(void)
{
    E62ExecutionToken t=am13e_execution_trace_begin();
    am13e_execution_trace_end(1,t,0,0,0);assert(!am13e_execution_trace_seq);
    am13e_execution_trace_enable();e62_unit_clock=UINT32_MAX-10U;e62_unit_ipsr=15;e62_unit_mask=1;
    t=am13e_execution_trace_begin();e62_unit_clock=5;
    am13e_execution_trace_end(1,t,17,18,19);
    assert(am13e_execution_trace_seq==1 && e62_unit_mask==1);
    assert(am13e_execution_trace_first[0][2]==UINT32_MAX-10U && am13e_execution_trace_first[0][3]==5);
    assert(am13e_execution_trace_first[0][4]==15 && am13e_execution_trace_first[0][5]==1 && am13e_execution_trace_first[0][6]==1);
    assert(am13e_execution_trace_stats[1][1]==16U);
    e62_unit_running=0;t=am13e_execution_trace_begin();am13e_execution_trace_end(1,t,0,0,0);
    assert(am13e_execution_trace_stats[1][2]==1U);
    e62_unit_running=1;e62_unit_mask=0;
    for(unsigned i=0;i<400U;++i){t=am13e_execution_trace_begin();am13e_execution_trace_end(2,t,i,0,0);assert(e62_unit_mask==0);}
    assert(am13e_execution_trace_seq==402U && am13e_execution_trace_first[0][0]==1);
    assert(am13e_execution_trace_ring[(402U-1U)%256U][0]==402U);
    am13e_execution_trace_seq=UINT32_MAX;t=am13e_execution_trace_begin();am13e_execution_trace_end(1,t,0,0,0);
    assert(am13e_execution_trace_overflow==1U && am13e_execution_trace_seq==UINT32_MAX);
    puts("PASS_NEW UNIT trace disabled/clock-wrap/stopped-clock/preserved-mask/retained-prefix/ring/saturation evidence");
    return 0;
}
