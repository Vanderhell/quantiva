# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 3.3.10, target `esp32:esp32:esp32s3`.
- Production C implementation linked directly into the harness.
- Build report: 278,847 bytes program storage; 21,436 bytes global RAM. The harness reserved 32 constellation entries on stack; the production routine itself is stateless and uses no table or heap.

## Workload and oracle

Three deterministic runs (seeds 0x3313c0de–0x3313c0e0), 40,631 cases each (121,893 total). Each run covered the complete reduced `[-2,2]` sample and two-symbol selection space (15,625 cases), tie-first behavior, a full-int32 endpoint comparison, null constellation, zero count, null output with sentinel preservation, and 25,000 seeded full-width samples with 1–32 caller-owned points.

The independent Python oracle computed arbitrary-precision squared Euclidean metrics and selected the first minimum. All device outputs and error statuses matched exactly; zero mismatches across all three runs.

Mean cost was 708.52–711.19 cycles (2.95–2.96 us at 240 MHz). Maximum observed call cost was 5,549 cycles (23.12 us); this maximum came from a higher-count/full-width case. Timing surrounds the primitive only, not serial I/O or the host oracle.

## Result

Device measurements support deterministic exact nearest-symbol selection for the tested implementation and board. Runtime is linear in the caller-supplied count, so applications must bound that count and may prefer a QAM-specific slicer or decision tree for larger regular constellations.
