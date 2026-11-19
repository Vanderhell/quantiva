# ESP32-S3 device result: `rm_q_erf_approx_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: fixed-point statistical/sensor transform
- Contract: Q16.16 approximation of `erf(x)` for input raw `[-65536,65536]` (real `[-1,1]`), within one output raw code; rejects values outside the interval.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz with single-precision FPU; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Exhaustively tested all 131,073 valid raw inputs against `erff` plus nearest-even Q16.16 quantization within one code. Full-interval monotonicity and odd symmetry were checked.
- Checked 250,000 additional seeded in-domain values against the float reference. Invalid inputs immediately outside both bounds and null output were rejected; caller output remained unchanged.
- Device checks: zero failures, `elapsed_us=13695487` including float-reference, monotonicity, and symmetry work.
- 5,011 serial inputs (11 edge/small values and 5,000 seeded domain values) matched Python `math.erf` within one output code; two invalid endpoints were rejected. Oracle runtime: 2.760 s.
- Test firmware: 331,300 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Isolated implementation object: 458 bytes `.text` in this Xtensa build.
- 100-call benchmark: fixed-point routine 6,164.02 cycles/call; `erff` plus Q16.16 quantization 254.93 cycles/call. The integer routine was about 24 times slower on this FPU-equipped S3.

## Host evidence

- Added strict GCC C11 harness: exhaustive full input domain and 1,000,000 seeded in-domain values compared with independent long-double `erfl`, plus monotonicity, symmetry, and invalid-output atomicity: PASS.
- Python contract tests: 2 passed; the research record reports 10,000 seeded `math.erf` oracle comparisons within one code.
- Research record reports Clang-cl implementation compilation PASS; sanitizer runtimes unavailable.

## Embedded suitability

May suit no-FPU firmware already using Q16.16 and needing a bounded error-function transform on exactly `[-1,1]`, with a one-code absolute error contract. On this ESP32-S3, `erff` was much faster and the implementation occupies 458 bytes of code; prefer the FPU library when available. The API does not cover values outside the narrow domain. Power and application-level latency were not measured.
