# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2, 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; Arduino CLI compile passed.
- Program storage: 279,619 B; global RAM: 21,436 B.
- Upload completed and esptool verified the application image.

## Differential runs

Compared both Q16.16 outputs and status with an independent exact Python `fractions.Fraction` affine interpolation followed by nearest/ties-to-even rounding and int32 range validation.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3568c0de` | 25,012 | 0 | 981.35 | 13,741 |
| `0x3568c0df` | 25,012 | 0 | 986.84 | 4,857 |
| `0x3568c0e0` | 25,012 | 0 | 981.00 | 5,395 |

Total: 75,036 calls, zero mismatches. Each run includes identity mappings at signed-int16 query extremes, a skewed affine mapping, singular and extreme calibration triangles, invalid pointer/alias combinations with transactional output sentinels, 5,000 seeded identity queries, and 20,000 seeded full-width random calibration/query tuples. Mean execution cost was 4.09–4.11 us per transform at 240 MHz. The largest cycle sample is an observed outlier and does not establish WCET. The API is stateless; no long-run state test applies.

## Embedded use and conclusion

The target confirms the exact affine and failure behavior across typical and adversarial int16 coordinate data. At about 4.1 us per call, it suits low-rate touch calibration and coordinate reads; for high-rate streams, derive the affine coefficients once and use a precomputed affine apply primitive. Candidate remains `SPECIALIZED` and research-only.
