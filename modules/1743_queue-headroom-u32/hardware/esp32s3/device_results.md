# ESP32-S3 device validation ? rm_queue_headroom_u32

- Board: ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, USB-Serial/JTAG COM36. Build, upload, and flash hash verification passed.
- Sketch footprint: 278,455 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including harness/runtime.
- Each run: 30,525 calls (capacity/usage boundaries including zero, full, overcommitted, UINT32_MAX; plus 30,000 seeded valid full-width pairs and 500 seeded invalid cases). Invalid calls must fail and preserve output sentinel.
- Oracle: arbitrary-precision Python checks `capacity - used` for valid values and invalid-domain/status semantics independently.

| Run | Cases | Mismatches | Mean time/call | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 30,525 | 0 | 0.09236 us | 1,100 |
| 2 | 30,525 | 0 | 0.09246 us | 1,100 |
| 3 | 30,525 | 0 | 0.09215 us | 1,064 |

Total 91,575 checks, zero mismatches. The guarded subtraction is useful at queue admission points in RTOS buffers, DMA rings, sensor pipelines, and packet queues. It cannot provide an atomic/coherent occupancy snapshot; callers own synchronization. Direct subtraction is cheaper if all input pairs are guaranteed valid, so the helper's value is explicit validation and underflow prevention. Stateless; long-run state testing is not applicable. ACCEPTED remains supported.
