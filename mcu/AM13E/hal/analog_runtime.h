/* AM13E reference AM13E23019 three-ADC raw monitoring interface (Rel17 FW1 backend).
 * Raw codes ONLY: R25/Beta, VBUS divider, reference and calibration
 * are not defined in AM13E reference HW Architecture Baseline v1.6.
 */
#pragma once
#if !defined(AM13E)
#error "AM13E ADC backend must not be used by legacy targets"
#endif
#include <stdint.h>
#include "analog_calibration_plan.h"

typedef struct {
    uint16_t current_u,current_v,current_w;
    uint16_t phase_a,phase_b,phase_c;
    uint16_t vbus,ibus,ntc;
    uint32_t sample_count,trigger_overruns;
    uint32_t acquisition_tick,completion_tick;
} AM13E_AdcRaw;

/* Rel17's original main/housekeeping owns scheduling. */
void am13e_app_adc_init(void);
#ifdef AM13E_EXPERIMENTAL_SC5_PROMPT_PRODUCER
/* Existing 16kHz PendSV worker; no new ADC request or interrupt. */
void am13e_app_adc_reference_service(void);
#endif
/* The Rel17 adctrig() declaration belongs to src/common.h. */
/* Strong TI CMSIS ADC interrupt handlers (also declared for -Wmissing-prototypes). */
void ADC0_INT1_IRQHandler(void);
void ADC1_INT1_IRQHandler(void);
void ADC2_INT1_IRQHandler(void);

/* Debug/monitoring access. Returns 0 until first complete nine-code epoch.
 * Reads are coherent against all three ADC INT1 completions via the snapshot sequence.
 */
int am13e_app_adc_get_raw(AM13E_AdcRaw *out);
/* Bounded atomic pending-reference copy, suitable for a masked motor
 * transaction. It never reads an ADC-owned snapshot or calculates in ISR. */
int am13e_app_adc_get_reference(AM13E_BemfReference *out);
/* Call with PRIMASK set before/after operations that can coalesce SysTick.
 * Old acquisitions (including pending ADC IRQs) must not cross this boundary. */
void am13e_app_adc_blackout_invalidate(void);
int am13e_app_adc_reference_fresh(const AM13E_BemfReference *ref);

#ifdef AM13E_SIM_ONLY_COAST_PHASE_ACQUIRE
int am13e_app_coast_observing(void);
void am13e_app_coast_observer_reset(void);
int am13e_app_coast_select(int reverse,uint32_t info[6]);
#endif

#ifdef AM13E_SIM_ONLY_EXECUTION_TRACE
/* Diagnostic flag only: not an authorization/freshness API. */
uint32_t am13e_adc_reference_valid_observation(void);
#endif
