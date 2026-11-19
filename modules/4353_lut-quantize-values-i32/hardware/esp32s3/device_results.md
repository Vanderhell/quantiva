# ESP32-S3 device results

- Primitive: `rm_lut_quantize_values_i32` (SPECIALIZED), maps batches of signed int32 values to uniformly spaced uint16 codes with exact nearest/ties-to-even rounding.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness uses 4096-element input/output buffers; globals: 54,204 bytes; flash: 278,767 bytes.
- Three runs checked 320 arrays and 45,024 values each (135,072 values total), exactly matching Python integer quotient/remainder rounding. Coverage included all values -128..127 across 5 level counts, exact half-way ties, INT32 endpoints with 2 and 65,536 levels, 300 seeded arrays/run, large arrays of 256/1,024/4,096 elements, invalid bounds/levels/null pointers, empty null-pointer success, and an out-of-range value at the end of an array. Every rejected conversion preserved all output sentinels.
- Mean latency across mixed batch sizes: 109.32073, 109.29600, and 109.14284 us/call. Maximum observed: 915,568, 915,729, and 915,648 cycles (about 3.82 ms), from the 4,096-value conversion. These maxima are not WCET guarantees; total cost scales linearly with count and includes a validation pass plus a conversion pass.
- Compile, flash verification, and device differential checks passed. The two-pass contract ensures a late invalid sample cannot partially modify the output.
- Useful for offline or setup-time compression of calibration tables into compact uint16 lookup codes. Not ideal in a tight control loop or for one value at a time; scalar quantization or a prevalidated table avoids array-validation overhead. Callers must keep input/output disjoint and account for the temporary/output memory cost.
# ESP32-S3 device validation: rm_lut_quantize_values_i32

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Candidate firmware: 278,783 bytes flash image, 22,204 bytes static RAM.

The quantizer maps an int32 interval to `[0,levels-1]` using exact nearest-even rational arithmetic. Independent Python big-integer `divmod` oracle compared every output and checked the half-code error bound. Three runs × 854 arrays covered exhaustive input values for spans 1–16 with levels 2–16, full int32 endpoints with levels 2/3/256/65536, random signed intervals and all level choices, invalid/out-of-range values, invalid levels, zero count and null pointers. All output slots, including untouched tail and failure sentinel, were checked.

| Run | Arrays | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 854 | 0 | 5,352.08 | 29,044 |
| 2 | 854 | 0 | 5,354.38 | 28,377 |
| 3 | 854 | 0 | 5,349.52 | 29,455 |

All 2,562 calls matched. Mean 22.29–22.31 us across varying array lengths; observed maximum 28,377–29,455 cycles is not WCET. Work is O(count), no heap. SPECIALIZED: useful when a LUT must be quantized to a fixed code width with bounded nearest-even error; not useful when source precision must be preserved or endpoints/levels vary per element.
