# Quantiva audit register

## Inventory

- Public callable APIs with matching implementation: **151**.
- Public headers under `include/quantiva/`: **148**; several headers declare more than one callable API or define shared value types.
- Five cross-library support operations plus the generic bit-count helper were internalized. Q multiply-round, Q-to-integer rounding and Q division-round-even are owned by Quantelis; safe absolute magnitude by Claudaris; trailing-zero count by Binavex. Their Quantiva copies are private supporting code.
- Direct test-call inventory: **151/151** implemented public APIs are represented in enabled test sources. This is syntactic direct-call coverage and does not certify complete semantic coverage.
- One legacy declaration had no definition, no direct callers, and no executable test. It was excluded from the product API rather than inventing an implementation.

## Completed in this pass

- Migrated implemented public callable symbols and public types to the `quantiva_` namespace and moved public headers under `include/quantiva/`.
- Replaced the source glob with an explicit production source list and added a namespaced static target, install rules and CMake package export.
- Added 27 direct expected-value checks for functions without a located direct call in the prior root/module test scan.
- Fixed a test-only wrong output-pointer type exposed by MSVC strict compilation; no production arithmetic defect was established by this issue.
- Removed an unnecessary mandatory C++ compiler requirement from the production-only CMake configuration; C++ is enabled only in the optional test configuration.
- Repaired four generated public headers whose migration facade left malformed conditional/guard structure; C and C++ header tests now compile.
- The earlier normalized source-body comparison predates this ownership change. The bit-count arithmetic and Q division-round-even bodies were retained unchanged as private support; no public numerical semantics were changed in this pass. This structural comparison is not a proof of mathematical correctness.
- Installed C and C++ consumers, strict direct-source example, C-only no-tests CMake build, whole-archive link and duplicate namespaced external-symbol scan passed.

## Current validation

- Preserved 144 original module packages (559 files) under `tests/oracle/legacy_modules/` and hash-matched the internal archive. CMake oracle-test wiring uses the test-only location. No production implementation changed during relocation.

- GCC 16.1.0 strict C99 Debug/Release on the current local 151-API source: PASS, 408/408 each, including archived oracle tests.
- Clang 22.1.8 Windows GNU target Debug/Release on the current local source: PASS, 408/408 each.
- MSVC 19.42.34444 strict Debug/Release on the current local source: PASS, 391/391 each. Seventeen optional `__int128` oracle programs are unavailable in this compiler configuration.
- ASan and UBSan: GCC 13.3.0 in Ubuntu 24.04 under WSL, each PASS 408/408. The latest pushed revision Actions run [46418341780](https://github.com/Vanderhell/quantiva/actions/runs/46418341780) failed before runner assignment (`runner_id=0`, no steps/logs); remote CI is NOT VERIFIED. The current local change has not yet been pushed and remote-tested. See `TESTING.md`.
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

`quantiva_bitset_count_ones_u32` was removed from the public API because it is a generic bit-count primitive owned by Binavex. Q multiply-round and Q-to-integer helpers belong to Quantelis and remain private. The safe-magnitude duplicate belonged to Claudaris; its sole caller computes widened magnitudes directly. Q division-round-even is private to hard sigmoid (primary owner Quantelis). Trailing-zero count is private to decimal-place conversion (primary owner Binavex); its original staged algorithm is preserved and the added 100,000-case test compares results against an independent loop oracle. The current Quantiva public API count is 151.

The current local surface contains 148 headers and 151 callable functions. GCC, Clang, and MSVC Debug/Release and GCC ASan/UBSan pass on the current source. Per-operation performance and isolated memory remain unmeasured; ESP32-S3 is HW NOT VERIFIED. Remote Actions run 46418341780 did not reach a runner or execute steps. The current local changes have not yet been pushed or remotely validated.
