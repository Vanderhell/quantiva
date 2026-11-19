# ESP32-S3 device result: rm_experiment_harvest_storage_margin_uJ

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, 240 MHz. The device compiles the isolated experimental implementation.

## Device checks

Three deterministic repetitions processed 13,902 cases: exhaustive reduced combinations, zero-load/zero-duration and physical-bound endpoints, invalid/transactional inputs, plus 9,000 seeded full-bound valid inputs. Python arbitrary-precision integer oracle matched every status/output through two independent order-sensitive 64-bit digests. Exact `Fraction` checks confirmed for each valid case that the integer margin does not exceed the real-valued margin and loses less than 2 ?J by conservative rounding.

The first run exposed a host wire encoder using seven 32-bit fields where firmware expected six 32-bit values plus one flag byte. The encoder was corrected and the complete device run repeated successfully. Mean 433.088 cycles/call; observed maximum 2,147 cycles at 240 MHz, not a WCET guarantee.

Firmware: 279,023 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Embedded use

Ideal-model supercapacitor reserve above a converter floor, less efficiency-adjusted load energy over a bounded hold-up duration. Useful to preflight a brownout-aware sensor-node task on a supercapacitor harvester. It does not model batteries, ESR, transient load, temperature/aging, efficiency curves, or safety margin; positive energy alone is not authorization to continue operation.
