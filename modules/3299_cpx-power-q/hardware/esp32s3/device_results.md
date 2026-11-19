# ESP32-S3 device results: `rm_cpx_power_q`

## Target and method

- ESP32-S3 revision v0.2, 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG COM36.
- Tested integrated production `rm_cpx_power_q` with production `rm_cpx_mul_q` dependency in a separate C translation unit.
- Candidate cycles measured around the full API call; Python `Fraction` independently follows the specified exponentiation-by-squaring tree and exact per-node nearest-even complex multiply contract.
- Test firmware image: 278,971 B flash program storage and 21,436 B global RAM.

## Workload and results

Three deterministic runs (`0x32991`–`0x32993`), each with 119,591 calls (358,773 total); all statuses/results matched the Fraction oracle and all failed calls preserved the destination:

- Exhaustive 17×17 complex bases, exponents 0..8, and scales 0..6 (18,207 cases/run).
- Full int32 edge grid across Q0/Q1/Q16/Q31 and exponents 0, 1, 2, 3, 7, 31, and `UINT32_MAX` (1,372/run).
- Directed exponent-zero/Q31 identity failure, exponent `UINT32_MAX`, zero and unity bases, the documented Q30 rounding-tree witness, invalid scale, null pointers, and exact input/output alias.
- 100,000 seeded full-width bases, exponents, and valid scales per run.

Mean call times were 3.738827, 3.713155, and 3.736431 us. Maximum observed call was 30,232 cycles (125.97 us); this is observed on the tested mix, not a formal global worst-case timing bound.

## Interpretation

The device confirms the exponentiation tree's exact rounding behavior, maximum-exponent handling, Q31 identity limitation, alias safety, and transactional overflow behavior. The integrated ACCEPTED API delivers the expected logarithmic multiply schedule; runtime varies with required multiplication count and target wide-multiply cost.
