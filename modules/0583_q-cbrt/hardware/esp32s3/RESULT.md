# ESP32-S3 device result: `rm_q_cbrt_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: signed fixed-point nonlinear transform / DSP and sensor scaling
- Contract: nearest-even Q16.16 encoding of the real cube root for every signed int32 Q16.16 input; exact integer midpoint comparison, no tables or floating point.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz with hardware single-precision FPU; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Exhaustively checked all 65,536 signed int16 input values against `cbrtf` plus nearest-even Q16.16 conversion within one output code; output monotonicity was checked over this interval.
- Checked 250,000 deterministic full-width inputs and 11 endpoint/special inputs against the float reference; signed odd symmetry passed wherever the opposite input is representable, including explicit `INT32_MIN` handling.
- Device checks reported zero failures; `elapsed_us=1678355` for exhaustive, endpoint, random, and symmetry checks.
- 5,011 serial cases (11 boundary/special inputs and 5,000 seeded full-width values) matched the independent Python arbitrary-integer floor-cube-root and exact midpoint oracle exactly in 2.986 s.
- Test firmware: 329,424 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Isolated function object: 159 bytes `.text` in this Xtensa build.
- 1,000-call benchmark: integer routine 517.58 cycles/call; `cbrtf` plus Q16.16 quantization 333.67 cycles/call. The integer method was about 1.55 times slower on this FPU-equipped board.

## Host evidence

- Added strict GCC C11 `host_differential.c`: exhaustive int16 values and 1,000,000 seeded full-width inputs compared with independent long-double `cbrtl`, plus odd symmetry and extreme endpoints: PASS.
- Python exact-integer tests: 2 passed, including exhaustive int16 and 100,000 seeded full-width property checks.
- Research record reports Clang-cl source compilation PASS; sanitizer runtimes unavailable.

## Embedded suitability

May suit no-FPU firmware that requires signed cube root over the full Q16.16 raw domain, deterministic nearest-even codes, and no lookup table. It handles negative values and `INT32_MIN` safely. On this ESP32-S3, `cbrtf` was faster, so use the integer method only when its deterministic integer contract or no-FPU portability is needed. Power and end-to-end latency were not measured.
