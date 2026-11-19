# ESP32-S3 device results

- Primitive: `rm_root_bisect_step_q` (SPECIALIZED), caller-driven bisection bracket state transition with exact root and grid-exhausted statuses.
- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Firmware flash 278,827 bytes; globals 21,436 bytes. Firmware uses production `rm_range_center_i32` for the lower midpoint.
- Three runs of 90 cases (270 total) matched an independent Python integer state-transition oracle. Cases covered full int32 coordinate span, both sign orientations, endpoint/midpoint roots, adjacent-grid exhaustion, malformed/equal brackets and null pointers with output atomicity. Each run also replayed a sequential Q16 bisection path around sqrt(2) to termination.
- Mean latency was 0.5731, 0.4607, and 0.4604 us/call. Maximum observed was 2,487, 122, and 122 cycles; measurements are observed values, not WCET bounds.
- Compile, upload/hash verification, and device comparisons passed. The helper only maintains a valid bracket; caller must ensure continuity, consistent Q scales and a correct midpoint function value.
