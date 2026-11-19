# ESP32-S3 device result: rm_charge_balance_need_q

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz.

## Device checks

Compiled/flashed and processed 23,409 cases: exhaustive vectors of lengths 2..4 over [-3,3], signed int32 extremes, equal values, invalid counts 0/1/33, null-pointer combinations, and 15,000 seeded full-width vectors of lengths 2..32. Python arbitrary-precision `max-min` oracle produced two independent order-sensitive 64-bit digests; both matched the device. The initial invalid-count wire encoder sent values for count 33 even though the firmware correctly skipped reading them. The framing was corrected and the entire run repeated successfully.

Mean 102.536 cycles/call; observed max 4,246 cycles at 240 MHz, not a WCET guarantee. Firmware: 278,955 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Embedded use

Measures the exact spread `max(cell_q)-min(cell_q)` across 2..32 same-scale BMS readings. Useful as one metric in cell-balance monitoring before charger-specific thresholds; it is not a balancing decision or authorization. Caller must ensure readings share a pack and sample epoch. Noise filtering, hysteresis, temperature/voltage guards and balancing policy remain outside this scalar operation.
