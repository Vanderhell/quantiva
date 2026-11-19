# ESP32-S3 device validation: rm_q_decimal_places

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED implementation plus CTZ dependency: 278,639 bytes flash image, 21,436 bytes static RAM.

Contract: return the minimum number of decimal fractional places that exactly represents raw/2^fractional_bits. Python oracle uses arbitrary-precision absolute value and trailing-zero count, independent from the C CTZ implementation. Coverage includes `INT64_MIN`, signed extrema, powers of two, all fractional widths 0–63, invalid widths 64/255/UINT_MAX, null output with unchanged sentinel, and 100,000 seeded signed values/widths/null probes per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 100,612 | 0 | 67.44 | 4,228 |
| 2 | 100,612 | 0 | 70.05 | 4,385 |
| 3 | 100,612 | 0 | 68.62 | 4,228 |

All 301,836 calls matched. Mean latency 0.281–0.292 us at 240 MHz. Maximum observed timings are not a WCET guarantee. Stateless routine. SPECIALIZED remains suitable for compact exact decimal rendering of binary fixed-point telemetry, but only when this representation requirement is present.
