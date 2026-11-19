# ESP32-S3 result: rm_ring_epoch_expand_u32

## Disposition and purpose

**SPECIALIZED.** Expands a sampled 32-bit free-running counter to the nearest unambiguous uint64 epoch relative to a recent uint64 reference. Useful for extending timer/counter readings when the caller samples often enough to avoid half-range ambiguity.

## Contract exercised

Let `M=2^32`, `H=2^31`. Return the unique representable uint64 `y` congruent to `raw mod M` with absolute distance strictly less than `H` from `reference`. Reject exact half-range separation, uint64 overflow/underflow, and null output; preserve output on failure. Caller must ensure fewer than `2^31` counter ticks have elapsed since the reference.

## ESP32-S3 validation

- RoundMath ESP32-S3 Dongle v0.2 on COM36, Xtensa LX7 at 240 MHz; compiled/flashed with Arduino ESP32 core 3.3.10.
- 96 crafted boundary cases across references 0, near wrap, epoch boundaries, and near `UINT64_MAX`, with raw values at equal/near/half-range positions: individually matched an independent Python oracle that enumerates representable congruent epochs and chooses a unique nearest value within strict half-range.
- 4,096 deterministic full-width reference/raw pairs, including forward/backward deltas and arbitrary raw samples, individually matched the oracle.
- Exact-half ambiguity, null pointer, output preservation, near-zero underflow and near-maximum overflow cases passed; firmware reported zero failures.
- Board stream took 9,699,029 us, mainly serial exchange. A repeated small-forward-delta case averaged 39 cycles/call (~0.163 us at 240 MHz), not a WCET guarantee.
- Firmware image 310,412 B flash (23% of 1,310,720 B); globals 22,192 B (6% of 327,680 B); heap after run 352,628 B. Includes Arduino and serial harness.

## Host and footprint evidence

- Candidate pytest/oracle suite: 1 passed, with its own boundary and seeded full-width differential coverage.
- Host GCC C11 `-O2 -Wall -Wextra -Werror` smoke passed forward expansion, half-range ambiguity, underflow/overflow rejection, null, and output preservation.
- Xtensa GCC `-Os`: object `.text` 68 B, `.data`/`.bss` 0 B; stack report 32 B. No heap or lookup tables.
- Clang-cl host validation unavailable because the installation lacks MSVC standard-library headers. ESP32 target built with Xtensa GCC.

## Embedded usefulness and alternatives

**Useful when:** extending an MCU free-running 32-bit timer to 64 bits, timestamping sampled hardware counters, or reconstructing monotonic sequence epochs across one wrap where observations arrive at intervals strictly shorter than half the counter period.

**Not useful when:** sampling can be delayed by `2^31` ticks or more (the epoch is not inferable), an actual hardware overflow counter/64-bit timer is available, or a known forward-only delta is simpler. A software-maintained high word from an overflow ISR may be preferable when every wrap is reliably observed. Floating point would lose exact integer semantics and cost more.

## Redundancy analysis and limitations

It is a narrowly defined nearest-epoch reconstruction contract, not a general counter or timer API. A simple cast is insufficient across wrap, while a high-word extension is preferable if overflow interrupts are reliable. The function cannot detect missed multiple wraps or validate sample freshness; correctness depends on caller sampling interval and a consistent reference. Retain as a specialized primitive with its explicit ambiguity rejection.
