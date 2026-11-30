# ESP32-S3 validation: rm_q_inv_sigmoid_q0_16

## Result

The candidate ran on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 rev 0.2, 240 MHz, USB-Serial/JTAG, Arduino ESP32 core 3.3.10). Device self-checks reported zero failures.

## Contract exercised

Input is unsigned Q0.16 probability raw code `p=1..65535`; output is signed Q16.16 nearest-even `ln(p/(65536-p))`. Code zero is rejected, and a rejected call preserves the caller's output. The device checks exercised the full input domain and the API's invalid-input behavior.

## Device tests

- Exhaustively evaluated all 65,535 valid input codes against the device `logf` reference with a tolerance of one output code: PASS.
- Checked output monotonicity over the full domain: PASS.
- Checked 4,096 deterministic complementary probability pairs `p` and `65536-p` for exact sign antisymmetry: PASS.
- Checked zero input rejection, null output rejection, and output preservation on failure: PASS.
- Host strict-C differential harness against an independent `logl` oracle: all 65,535 valid codes and 1,000,000 seeded calls passed; monotonicity, symmetry, and invalid atomicity passed.
- Python `math.log` serial differential oracle: 5,009 valid values passed within one raw code; zero rejection and output preservation passed. Serial oracle elapsed time: 2.855 s.

## Timing and footprint

Device full-domain checks took 3,500,437 microseconds (about 3.50 s). In the firmware's 100-call cycle-counter microbenchmark, the API averaged 11,035.39 CPU cycles/call; the `logf` reference path averaged 374.31 cycles/call for the same 32-value input set. These are measurements from this harness and build, not a universal latency guarantee. On this target the integer API is much slower than the hardware-supported floating-point alternative, so its fixed-point contract does not imply a speed advantage.

The candidate object measured 518 bytes of text, 0 bytes of data, and 0 bytes of BSS. The complete test firmware used 330,052 bytes of flash and 22,184 bytes of global RAM; 305,496 bytes remained available from the reported 327,680-byte dynamic-memory budget. Firmware size includes the test, serial interface, and math reference and is not the primitive-only cost.

## Build and target

Built and uploaded with Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, and Xtensa ESP32-S3 GCC toolchain. Upload verification succeeded. No separate Clang/MSVC or sanitizer run was performed on the device.

## Embedded use

This specialized transform is useful when a firmware interface or fixed-point logistic pipeline requires deterministic Q16.16 log-odds without floating-point values crossing the API boundary. It is a poor choice when execution speed is the priority on this ESP32-S3: the measured `logf` path was far faster. Consider floating point when the target has efficient FP support and its range/rounding contract is acceptable; use a small local transform when only a narrow probability range is needed.

## Artifacts

`esp32s3.ino` contains the autonomous board checks and cycle measurement. `verify_device.py` runs the serial Python oracle. `roundmath/` and the sketch-root C file are the isolated candidate implementation used for the target build. `tests/host_differential.c` is the host exhaustive and seeded differential harness.
