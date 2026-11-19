# ESP32-S3 device results

- Primitive: `rm_root_secant_bounded_q` (SPECIALIZED), one bounded integer secant proposal with nearest-even interpolation and midpoint fallback.
- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Firmware flash 278,895 bytes; globals 21,436 bytes. Firmware links production lower-midpoint and ratio-interpolation primitives.
- Three runs of 71 bracket cases each (213 total) matched an independent Python `Fraction` secant oracle, including nearest-even ties, both sign orientations, endpoint roots, adjacent-grid exhaustion, fallback, full int32 coordinates/ordinates, invalid same-sign/order cases and null outputs.
- Mean latency was 0.8305, 0.7450, and 0.6753 us/call. Maximum observed was 3,376, 336, and 336 cycles; these are observed values, not WCET bounds.
- Compile, upload/hash verification, and device/oracle checks passed. This proposes a point only; a caller must evaluate the function and maintain a valid sign-changing bracket.
