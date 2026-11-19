# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 core 3.3.10, `esp32:esp32:esp32s3`; production C implementation linked into the harness.
- Build report: 278,923 bytes program storage and 21,436 bytes global RAM. Harness storage is fixed at 32 complex samples; the primitive itself has no persistent or dynamic state.

## Workload and oracle

Three deterministic runs (0x3318c0de–0x3318c0e0), 40,630 cases each (121,890 total). Each run includes all 15,625 three-sample blocks over a five-by-five complex alphabet, full int32 extrema and maximum-output witnesses, null pointer/zero count/null-output cases with output sentinel verification, and 25,000 seeded full-width blocks with lengths 1–32.

The independent Python oracle accumulates exact arbitrary-precision squared powers, finds `floor(sqrt(floor(S/count)))`, and compares the exact rational mean power to the squared half-integer boundary; exact ties use even parity. All results and failure statuses matched on-device, with zero mismatches.

Mean call cost was 5,500.32–5,505.90 cycles (22.92–22.94 us at 240 MHz); maximum observed was 11,629 cycles (48.45 us). Timing surrounds only the primitive; transport and oracle costs are excluded.

## Result

Device testing supports the exact nearest-even RMS contract for these workloads and the tested target. Runtime is linear in `count`; the application must bound its block and memory sizes. No system-level deadline claim is implied by these measurements.
