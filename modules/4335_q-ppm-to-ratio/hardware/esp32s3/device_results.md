# ESP32-S3 device validation: rm_q_ppm_to_ratio

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED firmware: 278,579 bytes flash image, 21,436 bytes static RAM.

The function converts signed same-scale ppm raw units to ratio raw units with nearest-even division by 1,000,000. Independent Python big-int oracle checked signed extrema, values around integer/millionth boundaries and exact half-way rounding with even/odd quotient, plus 100,000 seeded int64 values and null probes per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 100,564 | 0 | 404.84 | 4,976 |
| 2 | 100,564 | 0 | 414.42 | 4,978 |
| 3 | 100,564 | 0 | 414.93 | 8,058 |

All 301,692 calls matched. Mean latency 1.69–1.73 us at 240 MHz. Max observed timing is not WCET. Stateless; specialized for same-scale ppm representation conversion.
