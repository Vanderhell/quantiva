# ESP32-S3 validation: rm_q_db_from_ratio_q16

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino ESP32 core 3.3.10. The on-device self-check reported zero failures.

## Contract exercised

A positive signed Q16.16 amplitude ratio raw value (1 through `INT32_MAX`) maps to nearest-even Q16.16 `20*log10(ratio_raw/65536)`. Zero, negative values, and a null output pointer are rejected; rejected calls preserve a non-null output value. This is the amplitude convention; power ratios require `10*log10` instead.

## Device and host checks

- Device sampled 32,769 points spanning the entire positive signed input range and compared with a double-precision `20*log10` reference: all were within one output code.
- Device monotonicity across that ordered grid, 14 explicit endpoint/power-of-two neighbors, 4,096 seeded full-range values, and invalid-input atomicity: PASS.
- Serial Python `math.log10` differential: 5,014 valid values within one Q16.16 code; zero and negative rejection with output preservation: PASS. Oracle exchange elapsed 3.630 s.
- Strict host GCC C11 differential using independent `log10l`: exhaustive raw values 1..32767, endpoint matrix, and 1,000,000 seeded positive inputs all passed within one code; invalid atomicity passed.
- Existing research also reports 100,000 seeded Python values and a Clang-cl implementation compile passing. ASan/UBSan runtimes and MSVC were unavailable as recorded in the experiment report.

## Timing and footprint

The device grid, seeded, edge, and invalid checks took 2,215,115 microseconds (about 2.22 s). A 100-call cycle-counter measurement on the same 32 inputs averaged 10,990.72 cycles per integer API call and 3,370.10 cycles per double `log10` reference call. On this ESP32-S3 build the integer implementation was about 3.3 times slower, so fixed-point output does not provide a speed benefit here.

The target object contained 468 bytes of text, with zero data and BSS. The complete test firmware occupied 331,080 bytes of flash and 22,184 bytes of global RAM; 305,496 bytes remained in the reported 327,680-byte dynamic-memory budget. Firmware totals include serial and reference-test code and are not primitive-only costs.

## Build and target

Built and uploaded with Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, and the Xtensa ESP32-S3 GCC toolchain. Flash verification succeeded. No device sanitizer or alternate target compiler run was performed.

## Embedded use

This specialized primitive can provide a bounded integer-only dB conversion for amplitude measurements in firmware where the fixed-point API is required and the measured cost is acceptable. On this MCU, `double log10` was substantially faster; use the floating-point path when its runtime and numeric contract suit the application. A table/interpolation method may suit a narrow calibration range. Callers must select amplitude versus power semantics explicitly, and choose a floor before the call if zero amplitude needs a display value.

## Artifacts

`esp32s3.ino` runs the board grid, edge, invalid-input, and cycle measurements. `verify_device.py` checks serial outputs against Python `math.log10`. `tests/host_differential.c` preserves the host strict-C differential harness. The copied source and `roundmath/` header are the isolated target build inputs.
