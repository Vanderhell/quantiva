# ESP32-S3 device validation: rm_q_percent_to_ratio

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED implementation firmware: 278,571 bytes flash image, 21,436 bytes static RAM.

The function divides signed same-scale percent raw units by 100 and rounds to nearest, ties to even. Independent Python big-integer oracle checked all remainders 0–99 around representative quotients, signed extrema and null output, plus 100,000 seeded int64 values/null probes per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 122,019 | 0 | 394.46 | 5,015 |
| 2 | 122,019 | 0 | 394.57 | 5,018 |
| 3 | 122,019 | 0 | 399.65 | 5,024 |

All 366,057 calls matched. Mean latency 1.64–1.67 us at 240 MHz. Max observed values are not WCET bounds. Stateless. SPECIALIZED: useful for same-scale percent display conversion; general ratios or different binary scales need a broader API.
