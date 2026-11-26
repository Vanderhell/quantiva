#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/* Estimate capacitance in nF from a constant-current charge measurement:
 * C[nF] = I[uA] * elapsed[us] / deltaV[mV]. Round nearest, ties to even.
 * False for null output or zero voltage delta; failure leaves output unchanged.
 * Inputs are uint32 so the product fits uint64. */
bool quantiva_cap_from_charge_time_q(uint32_t current_uA, uint32_t elapsed_us,
                               uint32_t delta_voltage_mV,
                               uint64_t *capacitance_nF)
{
    uint64_t numerator;
    uint64_t quotient;
    uint32_t remainder;
    if (capacitance_nF == 0 || delta_voltage_mV == 0u) return false;
    numerator = (uint64_t)current_uA * (uint64_t)elapsed_us;
    quotient = numerator / delta_voltage_mV;
    remainder = (uint32_t)(numerator % delta_voltage_mV);
    if ((uint64_t)remainder * 2u > delta_voltage_mV ||
        ((uint64_t)remainder * 2u == delta_voltage_mV && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    *capacitance_nF = quotient;
    return true;
}
