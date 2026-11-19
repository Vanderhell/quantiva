# ESP32-S3 device result: `rm_q_expm1_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: fixed-point nonlinear function / rate, growth, and decay calculations
- Contract: Q16.16 approximation of `exp(x)-1`, input raw range `[-65536,32768]` (real `[-1,0.5]`), nearest-even result within one output raw code; reject out-of-range inputs.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz, with hardware single-precision FPU; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Exhaustively evaluated all 98,305 valid raw inputs on the device. Every call succeeded, output was monotone, and the result differed by at most one raw code from `expm1f` followed by nearest-even quantization.
- Invalid inputs one code outside either endpoint and null output were rejected; caller output remained unchanged.
- Full-domain device sweep: zero failures, `elapsed_us=2099262` (about 21.4 microseconds per input including FPU reference and monotonic checks).
- 5,013 serial inputs (13 boundary/small-value cases and 5,000 seeded inputs) matched an independent 90-digit Python `Decimal` oracle within one raw code; two out-of-domain inputs were rejected. Oracle run: 3.246 s.
- Test firmware: 330,044 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Isolated implementation object: 360 bytes `.text` in this Xtensa build.
- 100-call cycle benchmark: integer fixed-point implementation 4,816.85 cycles/call; `expm1f` plus Q16.16 quantization 296.57 cycles/call. The specialized integer algorithm was about 16.2 times slower on this FPU-equipped board.

## Existing host evidence

- Python contract tests: 2 passed, including a 10,000-case seeded 90-digit Decimal oracle run.
- Existing research record reports complete-domain long-double differential and an additional 1,000,000 seeded in-domain cases within the one-code error bound, with monotone output. Host sanitizer runtimes unavailable.

## Embedded suitability

May suit no-FPU firmware that needs deterministic Q16.16 `expm1` over exactly this narrow domain and accepts the measured one-code error tolerance. On this ESP32-S3, `expm1f` was substantially faster and the candidate consumes 360 bytes of code, so it is a poor speed choice where a usable FPU exists. It is not a general exponential function; values outside `[-1,0.5]` are rejected. Power and application-level latency were not measured.
