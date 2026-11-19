# ESP32-S3 device validation: rm_q_ratio_to_ppm

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED implementation firmware: 278,587 bytes flash image, 21,436 bytes static RAM.

Contract converts signed int32 QF ratio to integer ppm for F in 0–31, nearest-even. Independent Python arbitrary-precision rational oracle computes `ratio_raw * 1,000,000 / 2^F`. Test set covers signed int32 extrema, every F, invalid F, null output, explicit exact half-way cases at F=7..31 with both signs and even/odd neighboring quotients, plus 100,000 seeded values per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 100,465 | 0 | 101.09 | 6,724 |
| 2 | 100,465 | 0 | 103.79 | 4,277 |
| 3 | 100,465 | 0 | 105.17 | 4,601 |

All 301,395 calls matched. Mean latency 0.421–0.438 us at 240 MHz. Max observed is not WCET. Stateless, with no overflow possible for the specified int32×1,000,000 intermediate in int64. SPECIALIZED for applications explicitly converting Q ratios to ppm.
