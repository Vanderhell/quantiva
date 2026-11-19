# rm_q_shift_sat_i32 ESP32-S3 result

- Disposition: SPECIALIZED.
- Device: ESP32-S3 Xtensa LX7 at 240 MHz, Arduino core, serial at 115200 baud.
- Contract: return `clamp(x * 2^shift, INT32_MIN, INT32_MAX)` for every signed int32 value and unsigned shift.
- Final implementation: unsigned range checks and shifts; avoids signed shifting and 64-bit multiply. Handles `INT32_MIN`, zero and shifts >=31 exactly.
- Independent oracle: Python arbitrary-precision multiplication and clamp.
- Hardware differential: two runs of 50,523 cases each, 101,046 total. Per run: 369 endpoint/near-zero pairs over shifts 0..40; 54 additional endpoint/large-shift pairs; 50,000 seeded signed values with varied shifts; 100 zero values with random 32-bit shifts. Zero mismatches.
- Host: GCC strict C99 exhaustive test passed 1,114,112 int16-by-shift cases (all int16 values, shifts 0..16), 369 boundary cases, and zero with `UINT_MAX` shift.
- Compiler validation: GCC host test/benchmark, Clang 22, clang-cl 22, Xtensa GCC strict source builds, Arduino build and ESP32-S3 runtime passed. Clang host linking unavailable due missing C runtime headers. ASan/UBSan unavailable because local GCC lacks link libraries.
- Xtensa `-Os` frame: 32 bytes, no heap or persistent state.
- Target timing at 240 MHz, repeated twice: final helper 43 cycles/call (0.179 us) versus independently coded safe unsigned-bit reference 42 cycles (0.175 us), over 200,000 mixed-sign/mixed-shift calls. This is effectively comparable cost; no speedup is claimed.
- Workstation GCC after optimization, 5M calls: 0.011-0.012 s across three runs.
- Firmware plus harness: 310,120 bytes flash and 22,184 bytes globals.
- Benchmark note: an earlier target timing build accumulated results in a signed 32-bit sink, which could overflow. That timing was invalid and is excluded; the reported final benchmark uses a uint32 sink.
- Useful when: fixed-point DSP/control needs a simple saturating return for arbitrary shift counts.
- Not useful when: caller needs overflow status; use `rm_checked_shl_i32`. This helper does not preserve an overflow flag.
- Redundancy: no direct production saturating-left-shift. Checked shift plus sign-based saturation composes the contract but requires additional call-site logic.
- Final assessment: correct on host and target, bounded and memory-light, with no target speed advantage over a local bit-level implementation. Retain isolated as SPECIALIZED.
