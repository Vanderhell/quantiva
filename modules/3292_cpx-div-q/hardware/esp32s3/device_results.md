# ESP32-S3 device results: `rm_cpx_div_q`

## Target and method

- ESP32-S3 revision v0.2 at 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG COM36.
- Tested the integrated production C implementation with a binary USB-JTAG harness. Timing encloses only `rm_cpx_div_q`.
- Independent host oracle uses Python arbitrary-precision integer numerators and exact rational ties-to-even rounding.
- Test firmware image: 279,187 B flash program storage; 21,436 B global RAM.

## Workload and results

Three seeds (`0x32921`, `0x32922`, `0x32923`) each checked 135,317 inputs (405,951 total), with zero mismatches:

- Exhaustive pairs of complex values with components in `[-4,4]` over fractional scales 0..4 (32,805 cases/run).
- Endpoint matrix using `{INT32_MIN,-1,0,1,INT32_MAX}` for all four components at scales 0, 1, 16, and 31 (2,500/run).
- Directed zero-divisor, exact signed ties, output overflow, invalid scale, null input/output, and exact aliases to numerator or divisor.
- 100,000 seeded full-width complex numerator/divisor pairs and valid scales per run.
- Exact status, result, and failure-preservation behavior compared against the rational oracle.

All three device runs passed. Mean execution times were 6.879030, 6.854964, and 6.837364 us at 240 MHz. Maximum observed call was 9,705 cycles (40.44 us); this is not a formal worst-case timing bound.

## Interpretation

The production API passed exact full-width and rounding-boundary checks on Xtensa hardware. Its variable-cost scaled division is several microseconds per call on this target, so callers should reserve it for complex fixed-point division paths where the checked integer contract and floating-point independence are useful.
