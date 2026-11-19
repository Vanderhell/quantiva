# ESP32-S3 device validation

## Setup

- Board: ESP32-S3 v0.2, 240 MHz, USB-Serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10; firmware built with `arduino-cli` for `esp32:esp32:esp32s3`.
- Image: 279,159 bytes flash, 21,436 bytes globals (reported by Arduino build).
- Isolated candidate C implementation was linked directly into the serial harness; no production API dependency.

## Workload and oracle

Ran three deterministic seeds (0x33041, 0x33042, 0x33043), 152,024 calls each, 456,072 total. Each run included all two-entry complex arrays over components {-1,0,1} at Q0..Q4 (32,805), single-active-term endpoint combinations (19,208), directed rounding/cancellation/overflow/null/alias/invalid-scale cases, and 100,000 full-width seeded inputs. Python `Fraction` independently computed exact product sums, nearest-even rounding, range validity, and transactional failure output.

All three runs PASS with zero mismatches. Mean per-call time was 2.433138, 2.442877, and 2.458513 us at 240 MHz (computed from per-call cycle counts); maximum observed per-call costs were 5,208, 4,441, and 4,510 cycles. The timed interval covers only the primitive call; serial transport and oracle work are outside it.

## Conclusion

On this target the fixed two-term operation is fast, but its distinctive value remains the exact one-round and cancellation-safe contract. It is SPECIALIZED because the contract is narrow and its measured image/stack costs are substantial compared with simpler composition. Device testing supports the host differential evidence; these timings are board/build specific.
