# ESP32-S3 device result: `rm_q_lorentzian_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: Cauchy/Lorentzian probability density / statistical signal processing
- Contract: nearest-even Q16.16 approximation to `1/(π*(1+z²))`, with standardized input `z` in `[-4,4]` and one-code maximum error.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz with single-precision FPU; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Exhaustively checked all 524,289 valid raw inputs against a float formula within one output code. Verified symmetry and monotonic density shape across the full domain.
- Checked 250,000 seeded additional inputs; invalid values immediately outside both endpoints and null output were rejected with caller-output preservation.
- Device checks reported zero failures; full-loop `elapsed_us=1943129`.
- 5,013 serial cases (13 edge/special values and 5,000 seeded values) matched the independent Python `π` formula within one code; invalid endpoints were rejected. Oracle runtime: 4.243 s.
- Test firmware: 329,312 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Isolated implementation object: 187 bytes `.text` in this Xtensa build.
- 1,000-call benchmark: integer routine 248.25 cycles/call; direct float formula plus Q16.16 quantization 172.28 cycles/call. Float was about 1.44 times faster on this board, a much smaller gap than for the adjacent exponential-series approximations.

## Host evidence

- Added strict GCC C11 harness: full domain and 1,000,000 seeded values versus independent long-double formula, plus symmetry, density shape, and invalid-output atomicity: PASS.
- Python contract tests: 2 passed; research record reports 10,000 seeded libm oracle comparisons within one code.
- Research record reports Clang-cl implementation compile PASS; configured sanitizer runtimes unavailable.

## Embedded suitability

Useful when a fixed unit-scale Cauchy density on `[-4,4]` is needed in a Q16.16 pipeline, particularly where avoiding floating math is important. The contract does not cover variable peak or width. On this S3, the direct float formula was only about 1.44 times faster; measure the exact target and workload before choosing. Power and application-level latency were not measured.
