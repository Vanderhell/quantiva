# ESP32-S3 device result: rm_halflife_from_decay_q

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz.

## Device checks

Compiled and flashed the isolated C implementation. Three exhaustive passes covered all 32,768 valid Q0.16 retention factors in [0.5,1), plus invalid values, null output, unity, UINT32_MAX and endpoints (98,325 calls total). Every output/status matched independent 90-digit Python Decimal evaluation of `ln(2)/-ln(r)` with nearest-even integer rounding. Mean 3,081.756 cycles/call (~12.84 us); observed maximum 9,878 cycles at 240 MHz, not a WCET guarantee.

Build: 278,683 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Use

Derives an integer update-step half-life from a stored Q0.16 exponential retention coefficient. This is specialized setup-time or occasional diagnostic work on no-FPU firmware; the measured ~12.8 us average makes it unsuitable for a per-sample hot loop. For fixed configurations, store the half-life or precomputed coefficient; use target floating point if it is faster and meets determinism needs. Q0.16 itself has already lost precision.
