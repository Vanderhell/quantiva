# ESP32-S3 device result: `rm_error_feedback_quantize_i32`

## Outcome

PASS on the ESP32-S3 dongle at 240 MHz. Category: stateful fixed-point quantization with error feedback.

## What it does

For each input, it adds the caller-owned residual, rounds the adjusted value to the nearest multiple of a positive step using ties-to-even, then stores the difference as the next residual. On success, output plus next residual equals input plus prior residual exactly. On invalid input or an unrepresentable result, both caller values remain unchanged.

This can preserve average amplitude in DAC/PWM, low-bit sensor storage or transport, and other streams where cumulative error matters. It is not useful when samples require independent quantization, when correlated/periodic residual patterns are harmful, or when saturation is required. State sharing needs caller-side serialization.

## Device and build

- Board: ESP32-S3, USB-Serial/JTAG, 240 MHz
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 311,052 bytes flash and 22,192 bytes global RAM, including Arduino runtime and harness.

## Verification

- Boundary checks included `INT32_MIN`, `INT32_MAX`, step 1, invalid step, and positive/negative ties.
- Exhaustive transitions: 53,136 (`input=-40..40`, `step=1..16`, `residual=-20..20`).
- One million randomized transitions with varying step and a persistent residual matched the widened reference.
- One million additional deterministic transitions at step 7 satisfied `sum(outputs)+final_residual == sum(inputs)+initial_residual`.
- Failure checks verified that the output and residual stay unchanged. All checks passed.
- The timing-run checksum was `4294956423`.

## Target timing

25 batches of 10,000 calls at 240 MHz, resetting residual to zero for each call with input `12345`, step `7`:

- Mean: 28,939 cycles per 100 calls = 289.39 cycles/call
- Minimum: 28,938 cycles per 100 calls = 289.38 cycles/call
- Maximum: 28,948 cycles per 100 calls = 289.48 cycles/call
- One-million-transition stateful verification run: 322,996,233 cycles, including randomized state updates.

The signed divide/remainder is relatively costly on this MCU. The complete sketch memory totals include test and runtime code; production-only linked size was not isolated.

## Raw device output

```text
RMDEVICE|rm_error_feedback_quantize_i32|PASS|stress=1000000|exhaustive=53136|conservation=1000000|checksum=4294956423|stress_cycles=322996233|batch=10000|min_cycles_x100=28938|mean_cycles_x100=28939|max_cycles_x100=28948|cpu_mhz=240
```
