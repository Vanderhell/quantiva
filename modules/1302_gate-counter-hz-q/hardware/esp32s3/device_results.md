# ESP32-S3 validation: `rm_gate_counter_hz_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; sketch calls the isolated candidate C source directly.
- Harness footprint: 280,563 bytes flash; 21,508 bytes globals.
- Three independent host-triggered executions were run on the same flashed firmware. Each execution repeated both workloads and matched the Python `fractions.Fraction` oracle digest and failure count.

## Results

| Workload per execution | Calls | Rejected | Mean cycles/call | Mean time/call | Max observed |
|---|---:|---:|---:|---:|---:|
| Exhaustive `cycles=0..63`, `timer_hz=0..63`, `gate_ticks=1..64` | 262,144 | 0 | 371.28 | 1.547 us | 1,557 |
| 343 cross-product boundary vectors + 100,000 seeded full-width triples | 100,343 | 100,150 | 127.57 | 0.532 us | 1,623 |

Across the three executions, 1,087,461 results matched exactly. Workload 1 mean timings across repeats were 371.28, 371.28, and 371.23 cycles; workload 2 were 127.57, 127.59, and 127.54 cycles. The second workload deliberately samples full-width values and therefore mostly exercises early checked rejection; its mean is not representative of successful measurement latency. Timing includes call and cycle-counter measurement overhead and is observed latency, not a WCET guarantee. This stateless primitive has no accumulated-state stability requirement.

## Embedded use and cost

Useful where a hardware counter accumulates input cycles during a fixed reference timer gate, such as a tachometer or external clock measurement. At 240 MHz, low-domain accepted inputs averaged about 1.55 us on this target. The operation performs 64-bit product and division work, so use it in a measurement/diagnostic path and not a tight ISR. The result is limited to UQ16.16 (<65,536 Hz); callers must choose a suitable gate and handle overflow. A period capture followed by production `rm_edge_frequency_q` is cheaper when the acquisition hardware provides a one-cycle period instead.

## Verification

GCC strict C99 contract test, 200,013 full-width C/Fraction differential inputs, Clang-CL `/W4 /WX`, Arduino/Xtensa build, upload, and all 1,087,461 board/oracle comparisons passed. ASan/UBSan were unavailable in this MinGW toolchain, as recorded in the candidate result. The exact oracle hashes per execution were `0x50A56655` and `0x549C18E5` for the two workloads.
