# ESP32-S3 device results

- Primitive: `rm_root_newton_bounded_q` (SPECIALIZED), one safeguarded integer Newton proposal within a caller-provided coordinate bracket.
- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Firmware flash 278,987 bytes; globals 21,436 bytes. Uses production lower-midpoint helper for fallback.
- Three runs of 142 cases each (426 total) matched the independent Python `Fraction` nearest-even Newton oracle. Coverage includes q_bits 0..31, full int32 endpoints, roots, zero derivative rejection, grid exhaustion, midpoint fallback and invalid coordinate/output cases.
- Mean latency was 1.0291, 0.9555, and 0.9212 us/call. Maximum observed was 3,026, 1,442, and 398 cycles. These are observed timings, not WCET bounds.
- Compile, upload/hash verification, and device/oracle comparisons passed. The helper proposes one point only; it does not update or prove the bracket, ensure convergence, or evaluate the function. The caller must check progress and keep all Q scales consistent.
