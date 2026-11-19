# ESP32-S3 device result: `rm_q_log1p_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: fixed-point logarithm / gain, rate, and sensor correction
- Contract: Q16.16 approximation of `ln(1+x)`, raw input `[-32768,65536]` (real `[-0.5,1]`), nearest-even divisions and at most one output raw code error; invalid inputs are rejected.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz, hardware single-precision FPU; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Exhaustively evaluated all 98,305 valid raw inputs. Every call succeeded, output remained monotone, and it stayed within one raw code of `log1pf` followed by nearest-even quantization.
- Invalid input values immediately outside both bounds and null output were rejected; caller output remained unchanged.
- Full sweep reported zero failures and `elapsed_us=4040712` (about 41.1 microseconds per input including reference and monotonic checks).
- 5,014 serial inputs (14 edge/small values and 5,000 seeded values) matched an independent 90-digit Python `Decimal` oracle within one raw code; invalid endpoints were rejected. Oracle run: 3.889 s.
- Test firmware: 330,000 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Isolated implementation object: 370 bytes `.text` in this Xtensa build.
- 100-call cycle benchmark: Q16.16 implementation 9,629.71 cycles/call; `log1pf` plus Q16.16 quantization 362.26 cycles/call. The fixed-point implementation was about 26.6 times slower on this FPU-equipped board.

## Host evidence

- Added strict GCC C11 `host_differential.c`: entire 98,305-input domain and 1,000,000 seeded cases compared against independent long-double `log1pl`, plus monotonicity and invalid-output atomicity: PASS.
- Python contract tests: 2 passed, including 10,000 seeded cases against 90-digit Decimal.
- Research record reports Clang-cl source compile PASS; configured ASan/UBSan runtime libraries unavailable.

## Embedded suitability

May suit no-FPU firmware already using Q16.16, needing a stable `ln(1+x)` transform on the restricted `[-0.5,1]` domain and accepting a one-code absolute error bound. On this ESP32-S3, `log1pf` was about 26.6 times faster, and the candidate uses a 370-byte code object, so it is a poor choice when a suitable FPU math library is available. It does not cover arbitrary positive logarithm inputs. Power and whole-application latency were not measured.
