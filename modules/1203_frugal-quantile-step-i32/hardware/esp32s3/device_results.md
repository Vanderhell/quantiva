# ESP32-S3 validation: `rm_frugal_quantile_i32_experiment`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness footprint: 280,319 bytes flash; 21,500 bytes globals.
- Firmware generates deterministic sample/random-word streams locally; Python independently regenerates them and applies the Frugal-1U integer oracle.
- Three sequences used `p_q16=32768` and completed 100,000 updates each.

## Results

| Sequence | Estimate | Exact Type-7 median | Absolute error | Mean cycles/update | Mean time/update | Maximum update |
|---|---:|---:|---:|---:|---:|---:|
| IID values 0–10, xorshift Q16 random words | 4 | 5 | 1 | 39.39 | 0.164 us | 1,122 cycles |
| One `INT32_MIN`, then `INT32_MAX` | -2,147,383,649 | 2,147,483,647 | 4,294,867,296 | 38.25 | 0.159 us | 1,115 cycles |
| One `INT32_MAX`, then `INT32_MIN` | 2,147,383,648 | -2,147,483,648 | 4,294,867,296 | 45.22 | 0.188 us | 1,122 cycles |

All 300,000 device updates matched the independent Python oracle exactly; no signed wrap occurred at either endpoint. The wide-gap sequences show the one-unit update rule cannot track large changes on a useful timescale (after 100k samples, the result is still about 100k away from its starting endpoint). Timings are observed means/maxima, not WCET bounds.

## Embedded use and cost

Useful for dense, slowly moving small-range telemetry when a compact 8-byte state and integer-only sub-microsecond updates matter and a stochastic approximate rank is acceptable. It is not suitable for large value gaps, rapid convergence, adversarial behavior, safety thresholds, or hard accuracy requirements. The experiments show extreme median error on endpoint shifts; use a bounded-error estimator or exact window when that matters. Sanitizer runtime libraries unavailable on the host.
