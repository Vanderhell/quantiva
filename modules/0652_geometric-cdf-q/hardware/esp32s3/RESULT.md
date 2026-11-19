# ESP32-S3 validation: rm_geometric_cdf_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1 and ESP32 Arduino core 3.3.10. Device and independent host checks passed.

## What it does and category

Computes the geometric CDF `1-(1-p)^(k+1)` for Q16.16 success probability `p` in `[0,1]` and failure threshold `k`. Category: fixed-point probability distribution / retry reliability. It is stateless, heap-free, and uses no lookup table.

## Device validation

- Evaluated 66,625 device cases: 1,025 probability inputs at 64-raw-step spacing (including both endpoints) crossed with `k=0..64`. Firmware checked range plus monotonicity in both probability and threshold.
- Python `Fraction` independently computed exact nearest-even CDF values for the same complete grid. Device and oracle count, sum, XOR, and weighted-sum fingerprints matched: PASS.
- Checked 4,096 seeded full-width probability/exponent vectors individually against an 80-digit Decimal oracle; all differed by at most one raw Q16.16 LSB, including large exponents: PASS.
- Endpoint/invalid tests covered `p=0`, `p=65536`, `k=UINT32_MAX`, `p>65536`, and null output. The `k+1` exponent is widened before increment, so `UINT32_MAX` is accepted without wrap. Firmware reported zero failures.
- Existing candidate tests additionally checked a dense exact-Fraction grid, 100,000 full-width range properties, and selected large exponents. Pytest: 1 passed. Strict GCC C11 endpoint/invalid smoke: PASS.
- Device suite duration was 2,419,013 us including serial output of 4,096 vectors. Separate 1,000-call cycle samples measured 701 cycles at `p=12345,k=UINT32_MAX` (~2.92 us) and 193 cycles at `k=16` (~0.80 us) on 240 MHz ESP32-S3.
- Firmware image: 310,544 bytes flash; 22,184 bytes globals; 352,636 bytes free heap reported after the suite.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 272 bytes text, zero data, zero BSS; static stack report 48 bytes for the public function (Q32 helper inlined). Runtime is bounded by at most 33 exponent bits and 65 Q32 multiplies. Reproduced host benchmark: one million calls with `k=0..64` in 0.043 s; host timing does not predict MCU cost.

## Build and compiler validation

Arduino build/upload succeeded and esptool verified flash hashes. Strict host GCC C11 smoke, full candidate pytest, and Clang-cl 22.1 `/W4 /WX` source compilation passed. ASan/UBSan and MSVC were unavailable in the prior candidate research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful when firmware needs the probability of at least one successful sensor, communication, or retry event within a bounded window and wants deterministic fixed-point arithmetic without floating point.

Not useful when the tiny survival tail near CDF 1 must remain distinguishable, when the caller needs the full distribution or a quantile, or when thresholds are small enough that a direct recurrence is simpler. Floating point provides wider dynamic range if its cost is acceptable. The maximum exponent path costs around 2.9 us on this ESP32-S3 and may be too slow for a high-rate control loop.

## Alternatives and redundancy

For small thresholds, a direct recurrence can be simpler. Floating-point `1-pow(1-p,k+1)` offers wider dynamic range. Candidate `rm_geometric_pmf_q` computes a single mass rather than a cumulative probability; these are distinct reusable contracts. No existing RoundMath primitive provides this same CDF operation.

## Limitations

Intermediate Q32 products and final conversion use nearest-even rounding; this deterministic sequence defines the implementation. Tested discrepancies were at most one output LSB on the dense/moderate grid and selected wide-exponent cases, but no universal all-input error bound has been proven. Near-certainty tails can quantize away. Q16.16 and the `k` failures convention must match the application.

## Final rationale

The bounded CDF contract passed the device exact-Fraction grid fingerprints, device monotonicity checks, 4,096 individual wide-exponent Decimal comparisons, and the broader existing host suite. It solves a retry/reliability use case distinct from the geometric PMF, but remains specialized due its narrow scope and fixed-point error/quantization limits.
