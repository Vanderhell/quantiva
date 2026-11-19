# ESP32-S3 device result: `rm_quantize_pow2_u32`

## Outcome

PASS on the ESP32-S3 dongle connected as COM36. This candidate specializes unsigned nearest-even quantization to steps that are powers of two. Category: fixed-point quantization / binary scaling.

## What it does and where it fits

For a shift from 0 through 31, it rounds a `uint32_t` value to the nearest multiple of `2^shift`, resolving exact ties toward an even multiple index. It reports invalid shifts, null output, and an unrepresentable rounded result without wrapping. This is useful for binary-aligned ADC values, counters, buffer sizes, and PWM quantities on embedded targets.

## Device and build

- Board: ESP32-S3, 240 MHz, USB-Serial/JTAG
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 310,312 bytes flash; 22,192 bytes global RAM. These totals include the Arduino runtime and measurement/test harness, not a production-only link.

## Verification performed

- Structured edge and invalid-input checks, including shifts 0, 1, 30, 31, 32, and 33, tie cases, `UINT32_MAX`, and output preservation on failure.
- Exhaustive differential test: 131,072 pairs (`value=0..4095`, every valid shift 0..31).
- Seeded full-width differential/stability run: 1,000,000 pairs, seed `0x524D0068`.
- Independent oracle uses 64-bit division/remainder and exact quotient/remainder tie-even rounding; it does not reuse the candidate's bit-mask implementation.
- Idempotence checked after every successful quantization.
- All checks passed. Stress checksum: `2444623469`.

## Timing on the target

25 batches of 10,000 repeated calls at 240 MHz:

- Mean: 8,743 cycles per 100 calls = 87.43 cycles/call
- Minimum: 8,736 cycles per 100 calls = 87.36 cycles/call
- Maximum: 8,751 cycles per 100 calls = 87.51 cycles/call
- One-million-case verification run: 289,786,279 cycles

The benchmark call used value `123456789`, shift `8`, expected result `123456768`. The one-million-case duration includes the independent oracle and checks, so it is not primitive-only throughput.

## Limits and comparison

This contract only covers power-of-two steps and ties-to-even. Use the generic `rm_quantize_unsigned_u32` when the step is arbitrary. The host build comparison against that generic candidate showed about 36% lower elapsed time, and this target run confirmed consistent primitive timing. A direct generic-vs-specialized timing on the ESP32-S3 was not part of this run. Reported flash/RAM totals are for the complete sketch and cannot be attributed to the primitive alone.

## Raw device output

```text
RMDEVICE|rm_quantize_pow2_u32|PASS|stress=1000000|exhaustive=131072|checksum=2444623469|stress_cycles=289786279|batch=10000|min_cycles_x100=8736|mean_cycles_x100=8743|max_cycles_x100=8751|cpu_mhz=240
```
