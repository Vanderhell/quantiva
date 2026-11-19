# ESP32-S3 device result: rm_aabb3_expand_i32

## Disposition and purpose

`SPECIALIZED`; isolated from the public API. Category: transactional 3D spatial-bound expansion. Expands each lower endpoint by subtracting a nonnegative margin and each upper endpoint by adding it; any invalid input or overflow rejects the whole six-endpoint update.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 compiled the experiment with the production `rm_range_expand_i32` dependency. esptool verified the firmware. Image: 311,208 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|DONE|checks=110131|exhaustive=10125|random=100000|oracle_vectors=3000`.

The board tested 10,125 exhaustive valid small boxes across all endpoints in [-2,2] and margins 0..2; exact INT32 boundary success/failure, an inverted axis, null output, and preservation of all six outputs on failure; plus 100,000 seeded full-domain valid boxes and uint32 margins against widened int64 bounds. The board emitted 3,000 additional cases; host arbitrary-precision arithmetic independently checked status, exact outputs, and unchanged sentinels. All received rows matched.

## Runtime and embedded fit

Full endpoint generation/sorting, amount generation, and checked three-axis expansion averaged 606.01 cycles/case (2.525 us) across five 100,000-case runs; range 605.87–606.17 cycles. This measures the complete varying-input workload, not isolated helper latency. The function stages results before committing and uses no persistent state. Firmware used 311,208 bytes flash and 22,184 bytes global/static data.

Useful when all-or-nothing expansion of a 3D spatial bound is required. Not useful when local scalar range expansion is clearer, a geometry type already provides this operation, or partial axis updates are acceptable. Each margin applies per face, doubling total dimension growth; that policy should be explicit at call sites.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; compare emitted `EX3|` rows with arbitrary-precision endpoint arithmetic.
