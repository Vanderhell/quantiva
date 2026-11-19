# ESP32-S3 device results: `rm_cpx_clamp_mag_q`

## Target and method

- ESP32-S3 revision v0.2 at 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG COM36.
- Tested integrated production C API; cycle counter encloses only `rm_cpx_clamp_mag_q`.
- Independent Python arbitrary-precision oracle uses exact squared-norm comparison, `isqrt`, ceil-root, and truncating component scaling.
- Every returned vector is also checked against the exact squared-radius invariant.
- Test firmware image: 278,719 B flash program storage and 21,436 B global RAM.

## Workload and results

Three deterministic runs (`0x32981`, `0x32982`, `0x32983`), 331,166 cases/run (993,498 total), with zero mismatches and zero radius-bound violations:

- Exhaustive 129×129 input grid over six limits, including zero and `UINT32_MAX` (99,846 cases/run).
- Both axes exhaustive across signed int16, using eight limits around important boundaries.
- All pairs from seven int32 edge values against zero, one, five, `INT32_MAX`, and `UINT32_MAX`.
- Null input/output, exact in-place alias, and 100,000 seeded full-width input/uint32-limit pairs per run.
- Exact output matched the oracle, including unchanged-output behavior on null-pointer failures.

Mean candidate times were 3.387288, 3.408923, and 3.405959 us at 240 MHz. Maximum observed call was 8,404 cycles (35.02 us); this is measured, not a formal worst-case bound.

## Interpretation

The target confirms the checked radial clamp keeps the full int32 vector domain inside every tested uint32 radius limit, including exact `UINT32_MAX` behavior and the zero limit. It also confirms aliasing and transactional null failures. The ACCEPTED production API remains an appropriate hard-bound operation for embedded vector limits.
