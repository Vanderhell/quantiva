# ESP32-S3 device result: rm_quota_remaining_u32

## Disposition and purpose

`SPECIALIZED`; retained outside the public API. Category: quota reporting and saturating budget arithmetic. It returns `max(quota-consumed, 0)` over uint32 values. Overspending is a valid input and maps to zero; null output is rejected.

## Device and build

ESP32-S3 dongle revision v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 compiled the isolated implementation. esptool verified firmware: 310,212 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|PASS|checks=765572|exhaustive=65536|random=500000|sequence=100000|replay=50000x2`.

The independent oracle uses a comparison followed by mathematical unsigned subtraction only when `consumed < quota`. Tests covered all 65,536 pairs in `[0,255]^2`, uint32 endpoints and high-bit values, null-output rejection, 500,000 seeded full-width pairs, 100,000 repeated varied quota queries with output-range checks, and a deterministic 50,000-pair replay twice.

## Runtime and embedded fit

Varied full-width calls averaged 74.87 cycles (0.312 us) over five 100,000-call runs. The helper needs one comparison and optional subtraction, with no allocation or state. Image: 310,212 bytes flash; globals/static: 22,184 bytes.

Useful for telemetry and reporting remaining bytes, retry counts, or service allowance when overspend should display as zero. For transactional spending, #742's reject-without-state-change semantics are safer. Most call sites can express this as a local ternary, so the named abstraction remains specialized. Floating point is inappropriate for exact counts.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
