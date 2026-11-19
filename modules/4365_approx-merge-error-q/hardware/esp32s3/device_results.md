# ESP32-S3 device results

- Primitive: `rm_approx_merge_error_q` (SPECIALIZED), reports the exact maximum sampled deviation when replacing an irregularly spaced LUT run with its endpoint chord.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness uses two 256-element arrays; globals: 22,972 bytes; flash: 278,811 bytes.
- Three runs checked 448 curves each (1,344 total), with exact agreement against a Python `Fraction` chord oracle. Counts ranged 2..256; cases included constant/alternating/extreme and nonlinear curves, 400 seeded irregular/full-width curves/run, duplicate/descending x values, null x/y/result, and count boundaries. Invalid calls preserved both result fields.
- Mean latency: 34.85799, 34.78100, and 34.83430 us/call. Maximum observed: 18,677, 17,975, and 18,279 cycles; maxima are not WCET guarantees. Runtime is linear in count.
- Compile, flash verification, and device comparisons passed. The output is an exact rational residual `numerator/(x_last-x_first)`; no division or rounding is performed.
- Useful for evaluating the sampled error cost of merging calibration LUT knots before deciding whether to remove interior entries. It does not estimate error between samples or guarantee a continuous-function bound. For uniform spacing or already stored slope/error metadata, simpler cached calculations may be preferable.
# ESP32-S3 device validation: rm_approx_merge_error_q

Board: ESP32-S3 v0.2, 240 MHz, Arduino ESP32 core 3.3.10, USB-Serial/JTAG, COM36. Isolated firmware: 279,040 bytes flash, 22,972 bytes static RAM for 256-point arrays.

The function returns the exact maximum sampled absolute chord deviation as `numerator / (x_last-x_first)`. Independent Python big-integer arithmetic computed the endpoint chord residual for every interior sample. Three runs × 1,030 cases covered counts 2–256 with linear, quadratic and impulse curves, nonuniform strictly increasing uint16 x values, int32 extrema, duplicate/decreasing x rejection, invalid counts, null pointers and unchanged result sentinel, plus 256 seeded random curves per run.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---|---:|---:|---:|---:|
| 1 | 1,030 | 0 | 8,545.19 | 17,831 |
| 2 | 1,030 | 0 | 8,566.12 | 18,469 |
| 3 | 1,030 | 0 | 8,581.57 | 18,473 |

All 3,090 calls matched. Mean 35.60–35.76 us across varied sample counts; observed max 17,831–18,473 cycles (~77 us), not WCET. Stateless O(count), no heap. SPECIALIZED for offline LUT merge/calibration error checks; frequent maximum-size scans add measurable load. The uint16 x type makes x>65535 invalid values unrepresentable.
