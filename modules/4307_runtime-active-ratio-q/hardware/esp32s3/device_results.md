# ESP32-S3 device validation: rm_runtime_active_ratio_q

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated SPECIALIZED implementation firmware: 278,763 bytes flash image, 21,436 bytes static RAM.

Contract tested: active/total converted to unsigned Q16.16 in [0,65536], nearest with ties to even. Independent Python arbitrary-precision integer divmod oracle checks exact outputs. Input set includes invalid zero denominator, active>total, NULL output and preserved sentinel, endpoints, ratios near boundaries, explicit half-way cases 1/131072, 3/131072, 5/131072, 7/131072, and 100,000 seeded 64-bit pairs per run including overflow-path cases.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 101,554 | 0 | 521.11 | 5,594 |
| 2 | 101,554 | 0 | 522.31 | 5,592 |
| 3 | 101,554 | 0 | 534.62 | 5,591 |

All 304,662 calls matched. Mean latency is 2.17–2.23 us at 240 MHz. Maximum observed timing is not a WCET guarantee. Stateless. SPECIALIZED remains appropriate for runtime accounting reports where Q16.16 and exact wide-counter handling are desired; the dependency-free but specialized software division path costs hundreds of cycles.
