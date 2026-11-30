# ESP32-S3 results: `rm_q_signed_unit_map`

## Device and build

- ESP32-S3, verified MAC `3c:0f:02:d9:76:f0` on COM36, 240 MHz, USB Serial/JTAG.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa build and upload PASS.
- Full test firmware 280,299 bytes flash (21% of 1,310,720), 21,500 bytes global RAM (6% of 327,680), including Arduino and USB test code.

## On-device oracle campaign

`verify_device.py` reset the board between three sessions, verified its MAC in the READY banner, and sent 20,000 triples per session. The independent Python `Fraction` oracle clamps to the declared input interval and evaluates the signed affine formula exactly before nearest-even rounding. Vectors include negative/positive half-way results, endpoints, out-of-range values, full `INT32_MIN..INT32_MAX` bounds, and seeded full-width random values.

All 60,000 device outputs matched. No protocol or framing errors occurred.

| Run | Cases | Mean cycles/map | Max observed |
|---:|---:|---:|---:|
| 1 | 20,000 | 110.80 | 3,328 |
| 2 | 20,000 | 112.66 | 3,485 |
| 3 | 20,000 | 111.50 | 3,500 |
| Total | 60,000 | 111.65 | 3,500 |

At 240 MHz, the mean is 0.465 microseconds/map. Max observations are interrupt-affected outliers and do not prove a hard real-time WCET.

## Host evidence

GCC strict C test passed the exhaustive small-range grid, 343 selected endpoint triples, 100,000 seeded full-width inputs and invalid-range transactional checks. Python `Fraction` shared-library oracle passed its exhaustive small grid and 100,000 seeded full-width cases. Clang strict syntax, clang-cl `/W4 /WX`, GCC and Xtensa builds passed. ASan/UBSan are unavailable because MinGW has no `libasan`/`libubsan` libraries.

Host GCC `-O2` benchmark: 2,000,000 mappings in 13 ms (one run); GCC `-Os` object text: 224 bytes.

## Embedded fit

Useful for signed sensor/control normalization when both endpoints must be exactly represented. Positive unity is raw 32768, which requires `int32_t`, not `int16_t`. The unsigned Q0.16 mapper is appropriate for [0,1] consumers; a float mapping is simpler if the rest of the pipeline is floating point.
