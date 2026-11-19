# ESP32-S3 device results

- Primitive: `rm_approx_rms_error_q` (SPECIALIZED), computes rounded root-mean-square raw-Q error for two same-scale int16 blocks without allocating an error array.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG, OPI PSRAM enabled (`PSRAM=opi`). Harness stores the maximum-size pair of int16 arrays in PSRAM (256 KiB total); globals: 21,916 bytes; sketch flash: 284,013 bytes.
- Three runs checked 127 array pairs each (381 total), including count 65,536 in PSRAM, 32 exact half-integer RMS ties with even/odd lower roots, random full-width int16 data, opposite endpoints, null/empty cases, and count 65,537 rejection. Outputs exactly matched a Python integer-square-root and midpoint-comparison oracle; invalid calls preserved the sentinel.
- Mean latency across the mixed corpus: 153.63776, 161.57051, and 163.34423 us/call. Maximum observed: 1,878,494, 1,878,364, and 1,878,522 cycles (about 7.83 ms) for the largest arrays. These are observed timings, not WCET guarantees; scan cost scales linearly with count.
- Compile, flash verification, PSRAM allocation, and device comparisons passed. The output is integer RMS rounded to nearest with ties to even; the raw-Q scale is preserved.
- Useful for comparing fixed-point audio, sensor, or image blocks when squared error is the right signal metric. Not a substitute for peak error or mean absolute error, and not a perceptual audio metric. For short real-time blocks, internal SRAM is preferable to PSRAM; the caller must ensure both blocks use the same Q scale.
