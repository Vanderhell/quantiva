# ESP32-S3 device results: `rm_cpx_dot_q`

## Target and method

- ESP32-S3 revision v0.2 at 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG COM36.
- Isolated candidate source compiled in its own C translation unit; inputs and outputs streamed in fixed binary frames.
- Cycle counter wraps only `rm_cpx_dot_q`, excluding serial I/O.
- Independent Python arbitrary-precision oracle forms the exact Hermitian numerators and performs exact ties-to-even scaling.
- Test firmware image: 279,055 B flash program storage and 21,436 B global RAM.

## Workload and results

Three deterministic seeds (`0x32911`, `0x32912`, `0x32913`), 135,316 cases each (405,948 total), all with zero mismatches:

- Exhaustive complex input pairs whose four components range over `[-4,4]`, at every fractional scale 0 through 4 (32,805 cases per run).
- Endpoint stress over all four components from `{INT32_MIN,-1,0,1,INT32_MAX}` at scales 0, 1, 16, and 31 (2,500 per run).
- Directed exact positive/negative ties, the `+2^63` numerator witness, expected overflow, invalid scale, null pointers, and output alias to either input.
- 100,000 seeded full-width input pairs and scales per run.
- Compared exact return status, result, and unchanged-output behavior on failure with the `Fraction` oracle.

Mean candidate times were 1.269243, 1.259221, and 1.266027 us. Maximum observed call was 4,663 cycles (19.43 us), not a formal worst-case bound.

## Interpretation

The device confirms the full-width signed-magnitude corner behavior and ties-to-even results under Xtensa execution. The fused helper remains a specialized option for valid Hermitian products whose intermediate conjugate is unrepresentable; ordinary representable inputs can use the smaller conjugate-plus-multiply composition.
