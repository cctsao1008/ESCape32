#pragma once
/* Passive SIM_ONLY execution probes. Never consumed by control policy.
 * ECAP ticks are not absolute virtual timestamps or hardware WCET proof. */
#ifdef AM13E_SIM_ONLY_EXECUTION_TRACE
#include <stdint.h>
#if !defined(AM13E_SIM_ONLY_BOARD_PROFILE)
#error "Execution probes require explicit SIM_ONLY"
#endif
enum { E62_X_TIMER=1,E62_X_CAPTURE,E62_X_TICK,E62_X_PENDSV,
       E62_X_SCHEDULE,E62_X_CANCEL,E62_X_PUBLISH,E62_X_PUBLISH_MASK,
       E62_X_TIMER_ENTRY };
typedef struct { uint32_t start,ipsr,mask,running,enabled; } E62ExecutionToken;
void am13e_execution_trace_enable(void);
E62ExecutionToken am13e_execution_trace_begin(void);
void am13e_execution_trace_end(unsigned event,E62ExecutionToken token,
                              uint32_t a,uint32_t b,uint32_t c);
#define E62_X_BEGIN(name) E62ExecutionToken name=am13e_execution_trace_begin()
#define E62_X_END(name,event,a,b,c) am13e_execution_trace_end(event,name,a,b,c)
#define E62_X_ENABLE() am13e_execution_trace_enable()
#else
#define E62_X_BEGIN(name)
#define E62_X_END(name,event,a,b,c) ((void)0)
#define E62_X_ENABLE() ((void)0)
#endif
