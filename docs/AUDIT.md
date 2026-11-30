# Quantiva audit register

## Inventory

- Public callable APIs with matching implementation: **153**.
- Public headers under `include/quantiva/`: **150**; several headers declare more than one callable API or define shared value types.
- Three standalone duplicates were removed from Quantiva's public surface: Q multiply-round and Q-to-integer rounding are owned by Quantelis, while safe absolute magnitude is owned by Claudaris. The safe-magnitude operation is now computed privately over the actual int32 endpoint domain of its only caller.
- Direct test-call inventory: **153/153** implemented public APIs are represented in enabled test sources. This is syntactic direct-call coverage and does not certify complete semantic coverage.
- One legacy declaration had no definition, no direct callers, and no executable test. It was excluded from the product API rather than inventing an implementation.

## Completed in this pass

- Migrated implemented public callable symbols and public types to the `quantiva_` namespace and moved public headers under `include/quantiva/`.
- Replaced the source glob with an explicit production source list and added a namespaced static target, install rules and CMake package export.
- Added 27 direct expected-value checks for functions without a located direct call in the prior root/module test scan.
- Fixed a test-only wrong output-pointer type exposed by MSVC strict compilation; no production arithmetic defect was established by this issue.
- Removed an unnecessary mandatory C++ compiler requirement from the production-only CMake configuration; C++ is enabled only in the optional test configuration.
- Repaired four generated public headers whose migration facade left malformed conditional/guard structure; C and C++ header tests now compile.
- The earlier normalized source-body comparison predates this ownership change. The bit-count arithmetic body was retained unchanged as private support; no other public production implementation was modified in this pass. This structural comparison is not a proof of mathematical correctness.
- Installed C and C++ consumers, strict direct-source example, C-only no-tests CMake build, whole-archive link and duplicate namespaced external-symbol scan passed.

## Current validation

- Preserved 144 original module packages (559 files) under `tests/oracle/legacy_modules/` and hash-matched the internal archive. CMake oracle-test wiring uses the test-only location. No production implementation changed during relocation.

- GCC 16.1.0 strict C99 Debug/Release on the 153-API revision: PASS, 409/409 each, including archived oracle tests.
- Clang 22.1.8 Windows GNU target Debug/Release on the 153-API revision: PASS, 409/409 each.
- MSVC 19.42.34444 strict Debug/Release on the 153-API revision: PASS, 392/392 each. Seventeen optional `__int128` oracle programs are unavailable in this compiler configuration.
- ASan and UBSan: NOT RUN locally; available Windows compiler/runtime combinations did not provide a usable runtime. Remote Actions run 45823526283 also did not start any test steps because of the account billing/spending-limit restriction. See `TESTING.md`.
- Current ESP32-S3 source/API validation: **HW NOT VERIFIED**.
- Per-operation performance and isolated library memory: **NOT MEASURED**.

## Open items

- Review and complete precise normative contracts for each API; do not infer ranges, rounding, aliasing, or failure-output guarantees from names alone.
- Reconcile the 144 preserved package records against successful candidates and verify each legacy oracle's semantic mapping to the current public API. Relocation preserves files; it does not prove each test's independence or correctness.
- Run sanitizer jobs and verify the actual remote workflow on the final commit.
- Perform current-revision authorized ESP32-S3 testing and isolated performance/footprint measurements when available.
- Complete cross-library integration, symbol and target-collision checks for the complete collection.

## Readiness

Quantiva's namespaced implementation and host build integration are substantially productized, but this audit remains **PARTIAL**. Outstanding contract review, sanitizer/remote CI, hardware, performance and collection-wide integration work prevent a release-readiness claim.


## Ownership follow-up

`quantiva_bitset_count_ones_u32` was removed from the public API because it is a generic bit-count primitive owned by Binavex and Quantiva used it only as a support helper for the two bit autocorrelation operations. Its original arithmetic remains private in `src/internal/bitset_count_ones_u32.h`. The fixed-point helpers `quantiva_q_mul_round_even` and `quantiva_q_to_i32_round` belong to Quantelis and Quantiva used them only inside Kalman covariance update and Q format conversion; unchanged calculations remain private in `src/internal/q_arithmetic_support.h`. The generic safe-magnitude copy belonged to Claudaris and was used only for int32 endpoint comparisons, so the one caller now computes the exact widened magnitudes directly. The current pre-release Quantiva API count is 153.

The current installed surface contains 150 headers and 153 callable functions. GCC, Clang, and MSVC Debug/Release have each passed their full current-source suites. Sanitizers have not been rerun on this revision; remote Actions have previously been blocked before job steps by the GitHub account spending restriction.
