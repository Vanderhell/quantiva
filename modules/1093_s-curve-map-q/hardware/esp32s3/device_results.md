# ESP32-S3 results: `rm_s_curve_map_q16`

## Device/build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, 240 MHz, USB Serial/JTAG.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa build and upload PASS.
- Harness image 280,167 bytes flash (21% of 1,310,720); global RAM 21,860 bytes (6% of 327,680), including runtime/transport.

## Exhaustive device oracle

Three reset runs each tested all 65,537 valid inputs, 0..65536 inclusive. The independent Python `Fraction` oracle evaluates the polynomial as `3*x*x*S - 2*x*x*x` over `S*S` and rounds nearest-even. All 32 exact halfway cases are within the exhaustive domain. All 196,611 results matched.

| Run | Inputs | Mean cycles/call | Max observed |
|---:|---:|---:|---:|
| 1 | 65,537 | 43.68 | 1,230 |
| 2 | 65,537 | 43.57 | 1,230 |
| 3 | 65,537 | 43.69 | 1,230 |
| Total | 196,611 | 43.65 | 1,230 |

At 240 MHz mean is 0.182 microseconds/call. Maximum readings are interrupt-affected and not hard real-time WCET evidence.

## Host/compiler evidence

GCC exhaustive test passed every input, output bound, monotonicity, reflection symmetry, endpoint/midpoint and invalid-call property. Python Fraction oracle passed all 65,537 values and found 32 exact ties. Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa builds passed. ASan/UBSan could not link because MinGW lacks the sanitizer runtimes.

Host GCC `-O2`: 10,000,000 calls in 76 ms (single run); GCC `-Os` object text 192 bytes.

## Embedded fit

Useful for ease-in/ease-out progress, LED brightness ramps, interpolation weights and setpoint scheduling when a cubic smoothstep is the intended curve. Use linear maps for constant velocity and a higher-order curve when endpoint continuity requirements differ. This is not a safety limiter; use clamp/saturation for bounds.
