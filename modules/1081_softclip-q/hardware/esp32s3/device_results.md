# ESP32-S3 results: `rm_softclip_q`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, CPU 240 MHz, USB Serial/JTAG.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa build and upload PASS.
- Firmware image 280,219 bytes flash (21% of 1,310,720), 21,492 bytes global RAM (6% of 327,680), including runtime/USB harness.

## Device oracle results

Three reset-and-run sessions each checked 20,000 `(raw, frac_bits)` pairs. The independent Python `Fraction` oracle computes the softsign rational function and Python's nearest-even `round`. Inputs cover every f from 1 through 30, signed extrema and near-zero values, plus deterministic full-int32 random pairs. All 60,000 outputs matched; protocol and framing checks passed.

| Run | Calls | Mean cycles/call | Max observed |
|---:|---:|---:|---:|
| 1 | 20,000 | 328.31 | 4,000 |
| 2 | 20,000 | 323.46 | 4,002 |
| 3 | 20,000 | 319.14 | 3,913 |
| Total | 60,000 | 323.64 | 4,002 |

At 240 MHz the aggregate mean is 1.349 microseconds/call. Large maxima are interrupt-affected outliers and do not establish a hard WCET.

## Host and compiler evidence

GCC exhaustive/property test passed 983,235 cases across int16 raw values and f=1..15, with endpoint and invalid-argument checks. Independent Python `Fraction` differential passed 100,210 full-width/Q cases. Clang strict implementation syntax, clang-cl `/W4 /WX`, and Xtensa build passed. Full Clang test executable was not built. ASan/UBSan unavailable because MinGW lacks `libasan`/`libubsan`.

Host GCC `-O2`: 5,000,000 calls in 79 ms (single run); GCC `-Os` object text 208 bytes.

## Embedded fit

Useful on no-FPU motor/control or sensor outputs that need smooth bounded shaping with reproducible fixed-point math and no table. The tested target cost is higher than a hard clip, and 64-bit division makes this a poor fast-ISR primitive. It implements softsign `x/(1+|x|)`, not `tanh`; use a cubic/piecewise curve or floating `tanh` when that transfer shape is required.
