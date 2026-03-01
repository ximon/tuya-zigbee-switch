#include "hal/battery.h"

#ifdef BATTERY_POWERED

#include "em_cmu.h"
#include "em_iadc.h"

// EFR32MG21/MG22 IADC VDD measurement
//
// The IADC positive input iadcPosInputAvdd routes AVDD through an internal
// /4 hardware attenuator.  With the 1.21 V internal reference the 12-bit
// result relates to supply voltage as:
//
//   VDD_mv = result * 4 * 1210 / 4095
//
// The IADC is initialised on demand and powered down after each reading to
// avoid continuous current draw (~100 µA) on the IADC clock tree.

void hal_battery_reinit_after_retention(void) {
    // SiLabs EM2 retention preserves peripheral registers; no re-init needed.
}

uint16_t hal_battery_get_voltage_mv(void) {
    CMU_ClockEnable(cmuClock_IADC0, true);

    IADC_Init_t       iadc_init   = IADC_INIT_DEFAULT;
    IADC_AllConfigs_t all_cfgs    = IADC_ALLCONFIGS_DEFAULT;
    IADC_InitSingle_t single_init = IADC_INITSINGLE_DEFAULT;
    IADC_SingleInput_t input      = IADC_SINGLEINPUT_DEFAULT;

    // Use internal 1.21 V reference so we can measure supply voltage
    all_cfgs.configs[0].reference    = iadcCfgReferenceInt1V2;
    all_cfgs.configs[0].vRef         = 1210;
    all_cfgs.configs[0].osrHighSpeed = iadcCfgOsrHighSpeed2x;

    // AVDD is routed through a /4 divider to the positive input
    input.posInput = iadcPosInputAvdd;
    input.negInput = iadcNegInputGnd;

    IADC_init(IADC0, &iadc_init, &all_cfgs);
    IADC_initSingle(IADC0, &single_init, &input);

    IADC_command(IADC0, iadcCmdStartSingle);
    while (!(IADC_getStatus(IADC0) & IADC_STATUS_SINGLEFIFODV))
        ;
    IADC_Result_t result = IADC_pullSingleFifoResult(IADC0);

    // Power down IADC to stop unnecessary clock draw
    IADC_reset(IADC0);
    CMU_ClockEnable(cmuClock_IADC0, false);

    // VDD_mv = result.data * 4 * 1210 / 4095
    uint32_t vdd_mv = ((uint32_t)result.data * 4U * 1210U) / 4095U;
    return (uint16_t)vdd_mv;
}

#endif // BATTERY_POWERED
