# ESP32-S3 device results

- Primitive: `rm_lut_compression_ratio_q` (SPECIALIZED), computes original/compressed byte ratio in unsigned Q(f) with nearest/ties-to-even rounding.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,531 bytes flash and 21,436 bytes globals.
- Three runs checked 73,691 tuples each (221,073 total), with exact Python integer quotient/remainder agreement. Corpus included an exhaustive 0..255 original-size grid across 11 divisors and seven fractional-bit settings, constructed half-way ties, uint32 extremes, 50,000 seeded full-width tuples/run, zero divisors, f=32, null outputs, and rounded-result overflow. Failure preserved the output sentinel.
- Mean latency: 1.29119, 1.26009, and 1.28890 us. Maximum observed: 4,899, 7,164, and 6,877 cycles; maxima may include interrupt/scheduling outliers and are not WCET guarantees.
- Compile, flash verification, and device comparisons passed. The Q format is caller-selected; outputs that exceed uint32 are rejected rather than saturated.
- Useful for reporting compact LUT/storage ratios in diagnostics or setup metadata. Not useful for exact byte accounting, where the integer pair is already clearer; choose f based on required precision and ensure the output range can represent expected ratios. Floating point is easier when a binary fixed-point representation is not required.
# ESP32-S3 device validation: rm_lut_compression_ratio_q

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated firmware: 278,607 bytes flash image, 21,436 bytes static RAM.

Computes `original_bytes/compressed_bytes` in unsigned QF with nearest-even rounding, rejecting zero compressed size, F>31, null output, and results above UINT32_MAX. Independent Python big-integer `divmod` oracle tested signed-unavailable uint32 extrema, zero/invalid denominator and scale, output overflow, output sentinel preservation, exact halfway cases (even and odd quotient) across F=0..30, and 100,000 seeded uint32 triples per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 100,474 | 0 | 229.11 | 4,777 |
| 2 | 100,474 | 0 | 227.82 | 4,869 |
| 3 | 100,474 | 0 | 227.02 | 4,608 |

All 301,422 calls matched. Mean 0.946–0.955 us at 240 MHz. Max observed values are not WCET. Stateless; SPECIALIZED for LUT/storage diagnostics reporting a fixed-point compression ratio. Avoid if a direct byte comparison or a wider ratio type is more appropriate.
