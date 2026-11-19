# ESP32-S3 device result: `rm_quantize_log2_u32`

## Outcome

PASS on the ESP32-S3 dongle connected as COM36. Category: logarithmic quantization and range classification. The primitive maps a positive `uint32_t` to the power of two nearest in log2 distance, rather than nearest in ordinary numeric distance.

## Embedded use

Useful for coarse sensor or signal magnitude bands, power-of-two gain selection, and storage or buffer classes when logarithmic spacing is desired and floating point is undesirable. It is not a substitute for nearest-value quantization or arbitrary thresholds. Zero is invalid; if the nearest output would be `2^32`, the call fails and preserves the output.

## Device and build

- Board: ESP32-S3, 240 MHz, USB-Serial/JTAG
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 310,504 bytes flash; 22,192 bytes global RAM, including Arduino runtime and test harness.

## Verification

- Structured checks for zero, 1, 2, `UINT32_MAX`, and representability edges.
- 320 values in neighborhoods around all 32 logarithmic decision thresholds.
- Exhaustive differential check for values 0 through 65,535.
- One million deterministic full-width inputs, seed `0x524D0069`.
- Oracle uses binary search integer square root of the geometric threshold, then compares the input against that integer boundary. It is independent of the implementation's square-and-compare path.
- Successful outputs were checked for idempotence; failures checked output preservation.
- All checks passed. Stress checksum: `1423386856`.

## Target timing

25 batches of 10,000 primitive calls at 240 MHz, using input `123456789`:

- Mean: 31,664 cycles per 100 calls = 316.64 cycles/call
- Minimum: 31,659 cycles per 100 calls = 316.59 cycles/call
- Maximum: 31,670 cycles per 100 calls = 316.70 cycles/call
- One-million-input differential/stability run: 767,500,002 cycles; includes oracle and checks, not primitive-only throughput.

The repeated-call timing spread was 0.11 cycles/call across the observed min/max. The relatively high cost reflects the leading-bit scan and 64-bit threshold arithmetic; compare with a table or floating-point approach if latency matters and those costs are acceptable.

## Raw device output

```text
RMDEVICE|rm_quantize_log2_u32|PASS|stress=1000000|exhaustive=65536|thresholds=320|checksum=1423386856|stress_cycles=767500002|batch=10000|min_cycles_x100=31659|mean_cycles_x100=31664|max_cycles_x100=31670|cpu_mhz=240
```
