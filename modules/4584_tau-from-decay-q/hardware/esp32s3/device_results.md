# ESP32-S3 device result: rm_tau_from_decay_q

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, 240 MHz.

## Device checks

Compiled/flashed the isolated C implementation. Three exhaustive scans covered all 41,427 in-domain raw coefficients 24109..65535, plus invalid values, null output, unity and endpoints (124,302 calls total). Every result/status matched independent 90-digit Python Decimal evaluation of `1/-ln(retention_q16/65536)` rounded nearest-even. Mean 3,130.141 cycles/call (~13.04 us); observed max 10,593 cycles at 240 MHz, not a WCET bound.

Build: 278,867 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Use

Estimates an integer update-step e-folding time from a stored Q0.16 retention. This is specialized setup/calibration/diagnostic work for no-FPU firmware, not a sample-loop primitive: measured average cost is about 13 us. It cannot recover precision discarded when retention was quantized. If possible, preserve the original tau, or use floating-point logarithms on an FPU target.
