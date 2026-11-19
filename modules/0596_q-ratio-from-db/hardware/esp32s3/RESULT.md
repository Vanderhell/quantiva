# ESP32-S3 validation: rm_q_ratio_from_db_q16

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), using Arduino ESP32 core 3.3.10. Device self-checks reported zero failures.

## Contract exercised

The operation approximates the Q16.16 amplitude ratio `10^(dB/20)`. Inputs at or below raw -7,000,000 return zero. Calculation inputs extend through raw +6,553,600 (+100 dB), but calls whose positive Q16.16 result is not representable in `int32_t` return false and preserve the output. Consequently, the representable positive-output limit is reached before +100 dB (near +90.31 dB). This is an amplitude ratio; power ratios use a different exponent convention.

## Device and host checks

- On-device ordered grid of 32,769 dB inputs from raw -7,000,000 through +6,553,600: every representable result was within two raw output codes of a double-precision `pow` reference; unrepresentable results were rejected atomically. Monotonicity across representable results passed.
- On-device 15 edge values including `INT32_MIN`, the low cutoff neighbors, zero, the high overflow region, +100 dB, and `INT32_MAX`: PASS.
- On-device 4,096 seeded values across the nominal calculation range: approximation bound or expected output-overflow rejection passed.
- Zero-output underflow behavior, null output rejection, and atomic preservation for unrepresentable outputs: PASS.
- Serial Python `pow` oracle: 5,016 inputs passed, including representability checks, the <=2-code bound, underflow zero, and overflow rejection. Exchange elapsed time: 2.360 s.
- Strict host GCC C11 differential against independent long-double `powl`: all 13,553,601 documented integer inputs from -7,000,000 through +6,553,600 and 1,000,000 seeded cases passed the <=2-code error contract.
- Research host validation also records Clang-cl strict compile PASS; MSVC and ASan/UBSan unavailable as documented in the experiment report.

## Timing and footprint

The device checks took 2,144,551 microseconds (about 2.14 s). A 100-call cycle-counter measurement averaged 4,738.48 cycles for the fixed-point API and 9,261.03 cycles for the double `pow` reference on the same 32-value input set. This target-specific sample favored the integer implementation by about 1.95x; it is not an energy or universal latency measurement.

The Xtensa candidate object had 595 bytes of text, zero data, and zero BSS. The complete test firmware used 333,960 bytes of flash and 22,184 bytes of global RAM; 305,496 bytes remained from the reported 327,680-byte dynamic-memory budget. Firmware totals include test and serial code, and are not primitive-only costs.

## Build and target

Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC toolchain. Flash upload verification succeeded. No sanitizer or alternate on-device compiler was used.

## Embedded use

Useful for amplitude/RF/audio firmware that needs a bounded-cost fixed-point reconstruction and accepts the documented two-code approximation. On this board the measured integer path was faster than the double `pow` reference. A lookup/interpolation table may be better over a narrow calibration interval. Callers must handle the `false` return for unrepresentable high ratios, and must not use this amplitude formula for power levels. Use floating point when it is available and its precision/range requirements are easier to maintain.

## Artifacts

`esp32s3.ino` runs the device grid, edge, seeded, overflow, and cycle checks. `verify_device.py` sends serial test values and compares against Python `pow`. `tests/host_differential.c` holds the exhaustive long-double host harness. The copied C source and `roundmath/` header are the target build inputs.
