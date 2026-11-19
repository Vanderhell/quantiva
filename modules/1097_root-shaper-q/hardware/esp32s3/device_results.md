# ESP32-S3 results: production `rm_sqrt_shaper_q16`

## Device/build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, 240 MHz, USB Serial/JTAG.
- Production implementation built and uploaded with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa.
- Full harness image 280,267 bytes flash (21% of 1,310,720), globals 21,860 bytes (6% of 327,680), including runtime/transport.

## Exhaustive device oracle

Three reset runs each checked all 65,537 valid Q16 inputs 0..65536. A 70-digit Python Decimal oracle independently evaluates `sqrt(x/65536)*65536` with nearest-even conversion. All 196,611 results matched.

| Run | Inputs | Mean cycles/call | Max observed |
|---:|---:|---:|---:|
| 1 | 65,537 | 636.12 | 2,121 |
| 2 | 65,537 | 634.77 | 2,121 |
| 3 | 65,537 | 636.66 | 2,121 |
| Total | 196,611 | 635.85 | 2,121 |

At 240 MHz, mean is 2.649 microseconds/call. This is a substantial cost for a scalar map on the tested ESP32-S3; avoid tight loops/fast control paths unless the curve is needed. The maximum is not a hard WCET guarantee.

## Host and compiler evidence

Production C properties passed for monotonicity, range, exact endpoints/quarter point and invalid-call preservation. Both isolated and production implementations matched all 65,537 Decimal-oracle values. GCC, Clang strict syntax, clang-cl `/W4 /WX` and Xtensa builds passed. ASan/UBSan unavailable because MinGW lacks the sanitizer runtimes.

Host GCC `-O2`: 5,000,000 calls in 390 ms (one run). GCC `-Os` production object text: 208 bytes.

## Embedded fit

Useful for normalized brightness/gamma expansion, unipolar envelope shaping and sensor response where the square-root curve is wanted. The target cost is about 2.65 us per call. Prefer a table, approximation, hardware/FPU square root or different mapping when latency matters; prefer linear scaling if proportional response is intended.
