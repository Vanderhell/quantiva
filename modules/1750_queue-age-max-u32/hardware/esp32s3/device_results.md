# ESP32-S3 device validation ? rm_queue_age_max_u32

- ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, COM36. Firmware build/upload and flash verification passed.
- Test sketch footprint: 278,491 B flash (21%) and 21,436 B global RAM (6%); includes harness/runtime.
- Three deterministic runs of 30,013 snapshots each (90,039 total), each with 1?8 timestamps. Cases include age 0, 1, `0x7fffffff`, ambiguous `0x80000000`, future/ambiguous values, wraparound across UINT32_MAX, mixed valid/invalid arrays, and 30,000 seeded snapshots. Invalid snapshots must fail without changing output.
- Oracle independently computes modular ages with Python integers and rejects any age >= 2^31.

| Run | Snapshots | Mismatches | Mean time/snapshot | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 30,013 | 0 | 0.28117 us | 1,183 |
| 2 | 30,013 | 0 | 0.28146 us | 1,192 |
| 3 | 30,013 | 0 | 0.27995 us | 1,194 |

All 90,039 snapshots matched. This is useful for oldest-item age checks in bounded RTOS queues and timestamped sensor/packet queues when modular counter wrap must be handled under the half-range rule. Cost is linear in queue length and validation can reject the whole snapshot; simpler direct subtraction is preferable without wrapping counters, and a queue-wide scan is unnecessary if the application tracks the oldest item safely. Caller must provide a stable snapshot. Stateless; no long-run state test applies. SPECIALIZED remains supported.
