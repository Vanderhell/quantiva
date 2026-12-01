# Quantiva audit register

## Inventory

- Public callable APIs with matching implementation: **150**.
- Public headers under `include/quantiva/`: **148**; several headers declare more than one callable API or define shared value types.
- Five cross-library support operations plus the generic bit-count helper were internalized. Q multiply-round, Q-to-integer rounding and Q division-round-even are owned by Quantelis; safe absolute magnitude by Claudaris; trailing-zero count by Binavex. Their Quantiva copies are private supporting code.
- Direct test-call inventory: **150/150** implemented public APIs are represented in enabled test sources. This is syntactic direct-call coverage and does not certify complete semantic coverage.
- One legacy declaration had no definition, no direct callers, and no executable test. It was excluded from the product API rather than inventing an implementation.

## Completed in this pass

- Migrated implemented public callable symbols and public types to the `quantiva_` namespace and moved public headers under `include/quantiva/`.
- Replaced the source glob with an explicit production source list and added a namespaced static target, install rules and CMake package export.
- Added 27 direct expected-value checks for functions without a located direct call in the prior root/module test scan.
- Added `tests/approx_metrics_differential.c` for five approximation/error metrics. It runs 100,000 fixed-seed cases per API against widened integer or long-double references and checks extreme values and failure preservation. Final targeted strict GCC 16.1 Debug and Release tests each pass 1/1; this is not a full-suite rerun.
- Added `tests/sensor_metric_differential.c` for capacitance, proximity score, compression savings and constant-acceleration prediction (100,000 cases per API), with deterministic references and boundary/tie/failure checks. GCC 16.1 strict C99 Debug and Release targeted tests each pass 1/1. This did not establish a production defect and the complete suite was not rerun after this addition.
- Independently checked `quantiva_cpx_clamp_mag_q` with a 100,000-case full-range test and exact-boundary vectors; a `sqrtl` reference is corrected by integer square comparisons before component scaling. In-place behavior and failure preservation are included. GCC 16.1 strict C99 Debug/Release header plus direct test each pass 2/2; no production defect was found.
- Fixed a test-only wrong output-pointer type exposed by MSVC strict compilation; no production arithmetic defect was established by this issue.
- Removed an unnecessary mandatory C++ compiler requirement from the production-only CMake configuration; C++ is enabled only in the optional test configuration.
- Repaired four generated public headers whose migration facade left malformed conditional/guard structure; C and C++ header tests now compile.
- The earlier normalized source-body comparison predates this ownership change. The bit-count arithmetic and Q division-round-even bodies were retained unchanged as private support; no public numerical semantics were changed in this pass. This structural comparison is not a proof of mathematical correctness.
- Installed C and C++ consumers, strict direct-source example, C-only no-tests CMake build, whole-archive link and duplicate namespaced external-symbol scan passed.

## Current validation

- Preserved 144 original module packages (559 files) under `tests/oracle/legacy_modules/` and hash-matched the internal archive. CMake oracle-test wiring uses the test-only location. No production implementation changed during relocation.

- GCC 16.1.0 strict C99 Debug/Release on the pre-consolidation 151-API source (before the duplicate surprisal export was internalized): PASS, 409/409 each, including archived oracle tests.
- After internalizing the duplicate Quantiva surprisal export, GCC 16.1.0 strict C99 Release: PASS, 412/412 including all archived tests. Clang, MSVC, ASan/UBSan, remote CI and hardware were not rerun after this API-surface change.
- Clang 22.1.8 Windows GNU target Debug/Release on the pre-consolidation 151-API source: PASS, 409/409 each.
- MSVC 19.42.34444 strict Debug/Release on the pre-consolidation 151-API source: PASS, 392/392 each. Seventeen optional `__int128` oracle programs are unavailable in this compiler configuration.
- ASan and UBSan: GCC 13.3.0 in Ubuntu 24.04 under WSL, each PASS 409/409. Actions run [46428695575](https://github.com/Vanderhell/quantiva/actions/runs/46428695575) for test commit `cd1866e054f526d2b980ac0c56a017f974fd9e9f` reported eight job failures before runner assignment (`runner_id=0`, zero steps, no logs). No remote tests executed; remote CI is NOT VERIFIED. See `TESTING.md`.
- Current ESP32-S3 source/API validation: **HW NOT VERIFIED**.
- Per-operation performance and isolated library memory: **NOT MEASURED**.

## Open items

- Review and complete precise normative contracts for each API; do not infer ranges, rounding, aliasing, or failure-output guarantees from names alone.
- Reconcile the 144 preserved package records against successful candidates and verify each legacy oracle's semantic mapping to the current public API. Relocation preserves files; it does not prove each test's independence or correctness.
- Re-run remote CI once the account billing/spending restriction is cleared; the recorded run never reached a test step.
- Perform current-revision authorized ESP32-S3 testing and isolated performance/footprint measurements when available.
- Complete cross-library integration, symbol and target-collision checks for the complete collection.

## Readiness

Quantiva's namespaced implementation and host build integration are substantially productized, but this audit remains **PARTIAL**. Outstanding contract review, sanitizer/remote CI, hardware, performance and collection-wide integration work prevent a release-readiness claim.


## Ownership follow-up

`quantiva_bitset_count_ones_u32` was removed from the public API because it is a generic bit-count primitive owned by Binavex. Q multiply-round and Q-to-integer helpers belong to Quantelis and remain private. The safe-magnitude duplicate belonged to Claudaris; its sole caller computes widened magnitudes directly. Q division-round-even is private to hard sigmoid (primary owner Quantelis). Trailing-zero count is private to decimal-place conversion (primary owner Binavex); its original staged algorithm is preserved and the added 100,000-case test compares results against an independent loop oracle. The current Quantiva public API count is 150. The duplicate public `quantiva_surprisal_q` export was internalized after exhaustive-domain differential validation; the primitive remains private support for the public `quantiva_surprisal_q` operation. Archived `pc_surprisal_q` calls map to the wrapper in the test-only compatibility layer.

The current local surface contains 148 headers and 150 callable functions. GCC 16.1 strict C99 Release passed after the public-surface change; the earlier GCC/Clang/MSVC and sanitizer matrix applies to the prior 151-callable revision and has not been rerun on this surface. Per-operation performance and isolated memory remain unmeasured; ESP32-S3 is HW NOT VERIFIED. Remote Actions run 46428695575 did not reach runners or execute steps; remote CI is NOT VERIFIED.

## Product naming and example integration

Historical suffixes were removed from the validated APIs and state types represented in the active public headers. Production arithmetic bodies were not changed. The enabled MSVC strict Debug/Release suites passed 398/398 tests in each configuration. The build exposed a stale quick-start example referencing an operation that had been internalized; the example now uses the public `quantiva_q_convert_sat` conversion API for its Q16.16-to-integer demonstration.
