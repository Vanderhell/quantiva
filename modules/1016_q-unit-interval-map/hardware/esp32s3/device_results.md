# ESP32-S3 results: `rm_q_unit_interval_map`

## Device

- ESP32-S3, esptool-confirmed MAC `3c:0f:02:d9:76:f0`, COM36; 240 MHz; USB Serial/JTAG.
- Arduino CLI 1.4.1, ESP32 core 3.3.10 / Xtensa build.
- Firmware image 280,263 bytes flash (21% of 1,310,720); globals 21,500 bytes (6% of 327,680). This includes Arduino runtime and test transport.

## Differential test

`verify_device.py` reset the device between three runs, checked its MAC banner, and compared every output against an independent Python `Fraction` oracle implementing clamp followed by exact rational nearest-even rounding. Each run tested 20,000 input/range triples, including:

- exact lower and upper endpoints, clamping on either side, and the full `INT32_MIN..INT32_MAX` span;
- nearest-even halfway cases mapping to 0.5, 1.5 and 2.5 raw Q0.16 units;
- seeded full-width `int32` values and ranges.

All 60,000 outputs matched. No framing or transport errors occurred.

| Run | Cases | Mean cycles/map | Max observed |
|---:|---:|---:|---:|
| 1 | 20,000 | 103.56 | 3,146 |
| 2 | 20,000 | 104.93 | 3,049 |
| 3 | 20,000 | 104.97 | 3,197 |
| Total | 60,000 | 104.49 | 3,197 |

At 240 MHz, aggregate mean is 0.435 microseconds per mapping. Large maxima are occasional cycle-counter outliers and do not establish a real-time worst-case bound.

## Independent host tests and builds

GCC strict C test: 4,488 exhaustive small-range combinations, 343 selected signed-endpoint combinations, 100,000 seeded full-width cases, invalid degenerate range and null output transactional checks PASS. Python `Fraction` shared-library differential: 4,488 exhaustive +100,000 seeded full-width cases PASS. Clang 22 strict syntax, clang-cl 22 `/W4 /WX`, and ESP32 build PASS. ASan/UBSan could not link because MinGW does not include `libasan` or `libubsan`.

## Cost

Host GCC `-O2` benchmark: 2,000,000 maps in 14 ms (single run); GCC `-Os` object text 192 bytes. Target function's measured mean on this ESP32-S3 is 104.49 cycles. Full harness footprint above is not the incremental primitive size.

## Embedded use

Useful for deterministic conversion of ADC, sensor, protocol and calibration ranges into a fixed Q0.16 unit interval. The defined output includes 65536 for exactly one, so consumers must allocate at least 17 value bits. It is unsuitable when another fractional precision or extrapolation is needed; a simple affine transform or a floating-point pipeline may be clearer in those cases.
