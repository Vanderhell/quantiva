# Quantiva Performance and memory

## Current revision

For the current namespaced source revision:

- Per-function cycles or elapsed time: **NOT MEASURED**.
- Isolated library flash contribution: **NOT MEASURED**.
- Isolated static RAM contribution: **NOT MEASURED**.
- Stack usage: **NOT MEASURED**.
- ESP32-S3 API validation: **HW NOT VERIFIED**.

## Historical project-suite report

A historical ESP32-S3 project test run dated 2026-11-19 reported `QUANTIVA_ALL105_PASS` for 105 test programs. The report listed a 428,704-byte test firmware image and 22,368 bytes of static RAM for the `WHOLE_SKETCH` scope. Those figures include the test harness and framework/runtime; they are not library-only measurements. This historical run did not test every current namespaced API individually and is not current-revision hardware evidence.

No timing, memory, stack, or worst-case execution guarantee is inferred from the historical project-suite result.
