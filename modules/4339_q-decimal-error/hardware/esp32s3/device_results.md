# ESP32-S3 device validation: rm_q_decimal_error

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED implementation firmware: 278,715 bytes flash image, 21,436 bytes static RAM.

Contract returns exact non-reduced rational numerator/denominator for `q_raw/2^f - coefficient/10^p`, with f<=31 and p<=9. Independent Python arbitrary-precision arithmetic checks both fields exactly, including negative and maximum-magnitude combinations. Coverage: signed int32 extrema and cross-products, valid scale limits, invalid scales, null pointer, unchanged sentinel, and 100,000 seeded values/scales/null probes per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 100,217 | 0 | 117.00 | 3,794 |
| 2 | 100,217 | 0 | 103.29 | 4,757 |
| 3 | 100,217 | 0 | 104.81 | 4,789 |

All 300,651 calls matched. Mean latency 0.430–0.488 us at 240 MHz. Maximum observed is not WCET. Stateless; useful for exact diagnostics/calibration comparisons between binary fixed-point and decimal representations. SPECIALIZED due to narrow format-conversion use.
