# ESP32-S3 device validation: rm_q_permille_to_ratio

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED firmware: 278,575 bytes flash image, 21,436 bytes static RAM.

The candidate converts same-scale signed permille raw units by nearest-even division by 1000. Independent Python big-int oracle checked every remainder 0–999 around representative quotients, signed extrema and null output, plus 100,000 seeded int64 values/null probes per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 114,021 | 0 | 408.48 | 4,985 |
| 2 | 114,021 | 0 | 413.84 | 4,999 |
| 3 | 114,021 | 0 | 410.10 | 5,027 |

All 342,063 calls matched. Mean 1.70–1.72 us at 240 MHz. Max observed values are not WCET bounds. Stateless; specialized use is same-scale permille display conversion.
