# ESP32-S3 device validation — rm_cap_from_charge_time_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated C implementation compiled and uploaded. Arduino reported 278,543 bytes program storage and 21,436 bytes global/static RAM; the primitive has no heap, table, or persistent state.

The independent Python oracle forms the exact arbitrary-precision product `current_uA * elapsed_us`, divides by `delta_voltage_mV`, and performs ties-to-even rounding with quotient/remainder. It checks exact uint64 output, null/zero-denominator rejection, and output preservation using sentinel `0x123456789abcdef0`.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Exhaustive current 0..23 µA × time 0..23 µs × voltage delta 1..23 mV | 13,248 | 0 | 200.39 | 4,874 |
| Seed 0x3842ca9, directed ties/extremes/invalids + 100,000 seeded full-width triples | 100,008 | 0 | 254.06 | 4,589 |
| Total | 113,256 | 0 | — | 4,874 |

All 113,256 calls matched the exact integer oracle. The seeded run covers maximum uint32 operands; `(UINT32_MAX)^2` is tested directly and returned the documented `0xFFFFFFFE00000001` nF when divided by 1 mV. Zero voltage change and null output rejected transactionally. At 240 MHz, means were 0.835 and 1.058 microseconds. Maximum observed cycle counts are not a WCET guarantee.

## Embedded use

Useful for production-test fixtures or diagnostics estimating capacitance from a controlled, constant-current charge interval and measured voltage change. It is stateless wide integer arithmetic with explicit units and deterministic tie behavior. It is physically inapplicable to resistor-fed RC charging when current changes with voltage, and it does not compensate leakage, ESR, dielectric absorption, voltage dependence, calibration or measurement uncertainty. Use current integration or a circuit-specific model when the constant-current assumption does not hold.
