# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2, 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 3.3.10, `esp32:esp32:esp32s3`; production C source linked into the harness.
- Build report: 278,655 bytes program storage and 21,436 bytes global RAM. Harness uses a fixed 32-entry input buffer; production function allocates no dynamic memory and has no persistent state.

## Workload and oracle

Three deterministic runs (0x3317c0de–0x3317c0e0) executed 40,630 cases each (121,890 total). Each run contains all 15,625 three-sample blocks over a five-by-five coordinate set, the maximum `2^63` power case, opposite int32 endpoints, empty input, null input, null output sentinel preservation, and 25,000 seeded full-width blocks with lengths 1–32.

The independent Python oracle computes exact arbitrary-precision component squares and selects the maximum. Every status and output matched on-device; zero mismatches across all runs.

Mean cost was 280.72–282.46 cycles (1.17–1.18 us at 240 MHz); maximum observed was 4,560 cycles (19.00 us), in a longer full-width block. Cycle measurement covers the primitive call only, excluding transport and oracle cost.

## Result

Exact raw peak power was confirmed over full int32 values. Runtime scales linearly with caller-provided block length; firmware must bound the count or use a streaming peak state for larger windows. Measurements are specific to the tested hardware/toolchain.
