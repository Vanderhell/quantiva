# ESP32-S3 device result: `rm_q_gaussian_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: standard-normal probability density / statistical and sensor processing
- Contract: nearest-even Q16.16 approximation to `φ(z)=exp(-z²/2)/sqrt(2π)` for standardized raw `z` in `[-262144,262144]` (real `[-4,4]`), with maximum error one output raw code.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz with single-precision FPU; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Exhaustively checked all 524,289 valid raw inputs against `expf` and the Q16.16 nearest-even conversion within one code. Symmetry and the density shape (increasing to zero, decreasing after zero) were checked across the full interval.
- Checked an additional 250,000 seeded in-domain values. Invalid inputs just outside either endpoint and null output were rejected with output preservation.
- Device reported zero failures; combined validation loop `elapsed_us=25330564`.
- 5,013 serial inputs (13 edge/special values and 5,000 seeded values) matched independent Python `exp`, `sqrt`, and `π` evaluation within one raw code; invalid endpoints were rejected. Oracle runtime: 2.557 s.
- Test firmware: 330,300 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Isolated implementation object: 392 bytes `.text` in this Xtensa build.
- 100-call benchmark: integer implementation 4,387.55 cycles/call; `expf` plus Q16.16 quantization 356.26 cycles/call. The float path was about 12.3 times faster on this FPU-equipped S3.

## Host evidence

- Added strict GCC C11 harness: full 524,289-point input domain and 1,000,000 seeded in-domain values compared with independent long-double `expl`/`sqrtl`/`acosl`, plus symmetry, shape, and invalid-output atomicity: PASS.
- Python contract tests: 2 passed; research record reports 10,000 seeded `math` oracle comparisons within one code.
- Research record reports Clang-cl implementation compile PASS; configured sanitizer runtimes unavailable.

## Embedded suitability

May fit no-FPU firmware that already uses standardized Q16.16 input and needs a bounded-error normal density on exactly `[-4,4]`. It does not provide a cumulative distribution or variable mean/standard deviation. On this S3 the float path was over 12 times faster and the code object is 392 bytes; prefer FPU math when available. Power and application-level latency were not measured.
