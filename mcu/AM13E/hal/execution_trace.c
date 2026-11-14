#include "execution_trace.h"
#ifdef AM13E_SIM_ONLY_EXECUTION_TRACE
#ifdef E62_EXEC_TRACE_UNIT
extern uint32_t e62_unit_clock,e62_unit_mask,e62_unit_ipsr,e62_unit_running;
static uint32_t clock_now(void){return e62_unit_clock++;}
static uint32_t mask_now(void){return e62_unit_mask;}
static uint32_t ipsr_now(void){return e62_unit_ipsr;}
static uint32_t running_now(void){return e62_unit_running;}
#define disable_irq() (e62_unit_mask=1U)
#define restore_irq(m) (e62_unit_mask=(m))
#define barrier() ((void)0)
#else
#include <soc.h>
#include <dl_ecap.h>
static uint32_t clock_now(void){return DL_ECAP_getTimeStampCounter(ECAP1);}
static uint32_t mask_now(void){return __get_PRIMASK();}
#ifdef E62_EXEC_TRACE_REGISTER_TEST
/* Host register fixture only: no native exception timing claim. */
static uint32_t ipsr_now(void){return 0U;}
#else
static uint32_t ipsr_now(void){return __get_IPSR();}
#endif
static uint32_t running_now(void){return !!(ECAP1->ECCTL2&ECAP_ECCTL2_TSCTRSTOP_MASK);}
#define disable_irq() __disable_irq()
#define restore_irq(m) __set_PRIMASK(m)
#define barrier() __DMB()
#endif
static volatile uint32_t enabled;
volatile uint32_t am13e_execution_trace_seq,am13e_execution_trace_overflow;
volatile uint32_t am13e_execution_trace_first[64][12];
volatile uint32_t am13e_execution_trace_ring[256][12];
volatile uint32_t am13e_execution_trace_stats[10][3]; /* count,max ticks, invalid clock */
void am13e_execution_trace_enable(void){enabled=1U;}
E62ExecutionToken am13e_execution_trace_begin(void)
{
    E62ExecutionToken t={0};t.enabled=enabled;
    if(t.enabled){t.start=clock_now();t.ipsr=ipsr_now();t.mask=mask_now();t.running=running_now();}
    return t;
}
void am13e_execution_trace_end(unsigned event,E62ExecutionToken t,uint32_t a,uint32_t b,uint32_t c)
{
    if(!t.enabled || !event || event>9U)return;
    const uint32_t end=clock_now(),mask=mask_now(),running=running_now();
    const uint32_t values[12]={0U,event,t.start,end,t.ipsr,t.mask,mask,
                              t.running|(running<<1U),a,b,c,0U};
    disable_irq();
    if(am13e_execution_trace_seq==UINT32_MAX){am13e_execution_trace_overflow=1U;restore_irq(mask);return;}
    const uint32_t n=am13e_execution_trace_seq+1U;
    for(unsigned i=1;i<12U;++i){
        am13e_execution_trace_ring[(n-1U)%256U][i]=values[i];
        if(n<=64U)am13e_execution_trace_first[n-1U][i]=values[i];
    }
    const uint32_t dt=end-t.start;
    ++am13e_execution_trace_stats[event][0];
    if(t.running && running && dt<UINT32_C(0x80000000)){
        if(dt>am13e_execution_trace_stats[event][1])am13e_execution_trace_stats[event][1]=dt;
    }else ++am13e_execution_trace_stats[event][2];
    barrier();am13e_execution_trace_ring[(n-1U)%256U][0]=n;
    if(n<=64U)am13e_execution_trace_first[n-1U][0]=n;
    barrier();am13e_execution_trace_seq=n;
    restore_irq(mask);
}
#else
typedef int execution_trace_not_selected;
#endif
