# ESP32-S3 validation: `rm_p2_quantile_i32_experiment`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness footprint: 281,615 bytes flash; 21,500 bytes globals.
- Firmware generates deterministic streams locally to avoid USB input bandwidth as a confounder. Python generates the same sequences and independently runs P² marker equations and exact Type-7 median calculations.
- Each scenario used `p_q16=32768` and completed 100,000 accepted updates.

## Results

| Scenario | Device estimate | Exact Type-7 median | Absolute error | Mean cycles/update | Mean time/update | Max update |
|---|---:|---:|---:|---:|---:|---:|
| Increasing `0..99,999` | 49,999.000000 | 49,999.500000 | 0.500000 | 5,381.47 | 22.423 us | 10,714 cycles |
| 50,000 zeros then 50,000 values of 1,000 | 332.380717 | 500.000000 | 167.619283 | 4,822.35 | 20.093 us | 11,320 cycles |
| Seeded xorshift32 full-width signed values | 844,948.599740 | 714,939.000000 | 130,009.599740 | 3,293.28 | 13.722 us | 11,813 cycles |

All three final estimates matched the independent Python P² oracle within 1e-8. Total: 300,000 device updates. The error figures demonstrate the estimator's lack of a deterministic accuracy guarantee; state remained operational through each 100k-step run. Cycle maxima are observed samples, not WCET bounds.

## Embedded use and cost

Potentially useful for tolerant, approximately stationary telemetry where a single quantile and fixed memory matter more than bounded error. Not suitable for safety/control thresholds, discontinuous streams, adversarial data, or targets where software `double` is expensive. Here measured updates took roughly 13.7–22.4 us each on a 240 MHz ESP32-S3; state size is 160 bytes. A bounded-error sketch or exact fixed-window quantile is preferable when accuracy matters. Sanitizer runtimes unavailable on the host.
