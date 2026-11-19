# ESP32-S3 validation: rm_geometric_pmf_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10. The device and independent host tests passed.

## What it does and category

Computes the Q16.16 geometric probability mass `p*(1-p)^k` for `k` failures before the first success, with `p` represented as raw Q16.16 in `[0,65536]` and `k` a `uint32_t`. Category: fixed-point probability distribution. It is stateless and uses no heap, global state, or lookup tables.

## Device validation

- Exhaustively ran 66,625 cases on the device: 1,025 probability inputs at 64-raw-step spacing, including both endpoints, crossed with every `k` from 0 through 64. The device checked `mass<=p`, nonincreasing mass as `k` grows, and exact `k=0` identity.
- Python `Fraction` independently computed the exact PMF and nearest-even Q16.16 result for the same complete grid. Count, sum, XOR, and weighted-sum fingerprints from all device results matched: PASS.
- Checked 4,096 seeded random probability/full-width exponent pairs individually from the device against an 80-digit Decimal oracle, including exponents through `UINT32_MAX`; all were within one raw output LSB: PASS.
- Endpoint and invalid checks covered `p=0`, `p=65536`, `k=0`, `k=UINT32_MAX`, `p>65536`, and null output. Firmware reported zero failures.
- Existing candidate pytest passed (1 test), including its dense exact-Fraction grid, 10,000 random modest exponents, 100,000 full-width exponent range properties, and large-exponent Decimal cases. Strict GCC C11 host smoke passed.
- Device suite elapsed 2,188,021 us including vector serial output. This is not per-call runtime. Cycle-counter samples: 2,674 cycles/call for `p=12345,k=UINT32_MAX` (~11.1 us at 240 MHz); 306 cycles/call for `k=16` (~1.28 us).
- Arduino firmware image: 310,396 bytes flash; 22,184 bytes globals; 352,636 bytes free heap reported after tests.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 213 bytes text, zero data, zero BSS. Compiler static stack frames: public function 48 bytes, Q32 multiply helper 32 bytes; conservative nested sum 80 bytes. Runtime is bounded by the 32 exponent bits (at most 63 Q32 multiplications). Reproduced host benchmark: 1 million calls with `k=0..64` in 0.044 s; host timing does not predict MCU cost.

## Build and compiler validation

Arduino build and upload succeeded; esptool verified image hashes. Strict GCC C11 host smoke, full candidate pytest, and Clang-cl 22.1 `/W4 /WX` source compile passed. ASan/UBSan and MSVC were unavailable in the prior candidate research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for deterministic geometric waiting-time likelihoods in embedded reliability counters, retry/backoff diagnostics, and small probabilistic estimators when floating point or heap allocation is undesirable and Q16.16 tail underflow is acceptable.

Not useful when tiny tail probabilities must remain distinguishable, when a cumulative probability/expected wait is needed, or when `k` is almost always small and a simpler recurrence is faster. Floating point gives wider dynamic range where its runtime is acceptable. The 32-bit worst-case exponent path costs about 11 us on this 240 MHz ESP32-S3, which may be too slow for high-rate control loops.

## Alternatives and redundancy

For small `k`, repeated fixed-point multiply/update can be simpler. Floating-point `p*pow(1-p,k)` offers greater dynamic range. Bernoulli log likelihood (`rm_bernoulli_loglik_q`) is a different contract and does not return this PMF. No existing RoundMath primitive provides the same geometric mass contract.

## Limitations

The algorithm rounds each Q32 exponentiation multiply to nearest-even and then rounds Q32 to Q16.16; this rounded sequence defines the deterministic implementation. Observed error was at most one output LSB across the tested grids, random cases, and large-exponent samples, but no universal global error bound was proven. Small tail masses quantize to zero. The inferred Q16.16 scale and failures-before-success convention must match the caller's model.

## Final rationale

The bounded no-table algorithm passed a device grid checked against exact Fraction aggregates and 4,096 individually checked full-width exponent vectors against Decimal. Existing host tests contribute broad differential and property evidence. Its probability-distribution contract is useful for embedded reliability/statistics but relatively niche, with quantization and target-dependent cost; retain as SPECIALIZED and do not automatically add it to the general API.
