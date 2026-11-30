# Quantiva audit register

## Inventory

- Public callable APIs with matching implementation: **156**.
- Public headers under `include/quantiva/`: **153**; several headers declare more than one callable API or define shared value types.
- Production C translation units in `src/`: **153**.
- Direct test-call inventory: **156/156** implemented APIs have at least one call in an enabled root or preserved module test source. This is syntactic direct-call coverage and does not certify complete semantic coverage.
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

- GCC 16.1.0 Debug/Release on the current source revision: PASS, 412/412 each, including archived oracle tests.
- Clang 22.1.8 Windows GNU target Debug/Release: PASS, 412/412 each on the current source revision.
- MSVC 19.42.34444 Debug/Release: PASS, 395/395 each on the current source revision. Seventeen optional `__int128` oracle programs are not available in this compiler configuration.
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

`quantiva_bitset_count_ones_u32` was removed from the public API because it is a generic bit-count primitive owned by Binavex and Quantiva used it only as a support helper for the two bit autocorrelation operations. The original bit-twiddling arithmetic is unchanged and now lives as a private `static inline` helper in `src/internal/bitset_count_ones_u32.h`. The autocorrelation operations remain public and retain their existing behavior. Quantiva's pre-release public API count is 156 after this change.

The current installed surface contains 153 headers and 156 callable functions. GCC and Clang Debug/Release each pass 412/412 CTest entries after helper internalization. MSVC Debug/Release each pass 395/395; its optional 128-bit oracle subset is unsupported. ASan/UBSan remain unrun locally; remote Actions currently cannot execute due the account spending restriction.
