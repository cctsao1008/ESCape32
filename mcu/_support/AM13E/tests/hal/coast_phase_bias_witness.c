/* UNIT hypothesis vectors only; no fabricated native/physical measurements.
 * The reference code is a test input, never production calibration. */
#include "coast_phase_plan.h"
#include <assert.h>
#include <stdio.h>
static int replay(unsigned amplitude,int raw_offset,int reference_offset)
{
    static const unsigned patterns[]={5,5,1,1,3,3};
    uint16_t reference[3];
    for(unsigned p=0;p<3;++p)reference[p]=(uint16_t)(1000+reference_offset);
    am13e_coast_phase_reset();
    for(unsigned n=0;n<6;++n){
        AM13E_AdcRaw r={0};r.sample_count=n+1;
        r.acquisition_tick=r.completion_tick=(n+1)*16;
        r.phase_a=(uint16_t)(1000+raw_offset+((patterns[n]&1)?amplitude:0));
        r.phase_b=(uint16_t)(1000+raw_offset+((patterns[n]&2)?amplitude:0));
        r.phase_c=(uint16_t)(1000+raw_offset+((patterns[n]&4)?amplitude:0));
        am13e_coast_phase_update(&r,7);
    }
    return am13e_coast_phase_select(96,7,0,reference,0);
}
int main(void)
{
    const int nominal=replay(1,0,0),matched_common=replay(1,1,1);
    const int biased_reference=replay(1,0,1),biased_adc=replay(1,1,0);
    printf("UNIT select nominal=%d matched_common=%d reference_plus1=%d adc_plus1=%d\n",nominal,matched_common,biased_reference,biased_adc);
    assert(nominal==4 && matched_common==nominal);
    /* The mean-subtracted phase pattern is common-offset invariant, but
     * the calibrated-reference crossing predicate is not. */
    assert(biased_reference!=nominal || biased_adc!=nominal);
    puts("PASS_NEW UNIT sensitivity witness; physical bias bounds, direction and reacquisition remain INCOMPLETE");
}
