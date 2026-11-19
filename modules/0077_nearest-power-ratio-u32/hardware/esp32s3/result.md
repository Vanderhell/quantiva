# ESP32-S3 device result: `rm_nearest_power_ratio_u32`

## Outcome

PASS on the ESP32-S3 at 240 MHz. Category: logarithmic ratio classification and dyadic scaling.

## What it does

Given positive `numerator/denominator`, it returns exponent `k` whose power `2^k` is closest in log2 distance. This is useful for choosing a power-of-two gain, attenuation, or scale from an exact ratio without floating point. It optimizes relative/logarithmic scale, not absolute numeric error; use ordinary ratio rounding when absolute error is the goal.

## Device and build

- Board: ESP32-S3, USB-Serial/JTAG, 240 MHz
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 310,628 bytes flash and 22,192 bytes global RAM, including runtime and test harness.

## Verification

- Invalid checks: zero numerator, zero denominator, null output, and output preservation.
- Exhaustive small domain: all 65,536 numerator/denominator pairs from 1..256.
- One million seeded full-width positive ratios, seed `0x524D0077`.
- Independent device oracle scans every exponent boundary from -32 through 31 and compares squared integers with widened shifts. It does not use the implementation's bit-length estimate.
- Extreme ratio checks included `1/UINT32_MAX` and `UINT32_MAX/1`.
- All 1,065,536 valid differential inputs passed. Stress checksum: `1256367457`.

## Target timing

25 batches of 10,000 calls at 240 MHz for ratio `1234567/7654321`, expected exponent `-3`:

- Mean: 15,779 cycles per 100 calls = 157.79 cycles/call
- Minimum: 15,772 cycles per 100 calls = 157.72 cycles/call
- Maximum: 15,787 cycles per 100 calls = 157.87 cycles/call
- One-million-case differential run: 1,506,634,024 cycles including the boundary-scan oracle.

The million-case timing includes test oracle work and is not a primitive-only throughput number. Full sketch footprint includes Arduino runtime and harness. The measured repeated-call timing is for one ratio; bit-length loop count varies with inputs.

## Raw device output

```text
RMDEVICE|rm_nearest_power_ratio_u32|PASS|stress=1000000|exhaustive=65536|checksum=1256367457|stress_cycles=1506634024|exponent=-3|batch=10000|min_cycles_x100=15772|mean_cycles_x100=15779|max_cycles_x100=15787|cpu_mhz=240
```
