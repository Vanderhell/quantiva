# Quantiva audit register

## Inventory

- Public callable APIs with matching implementation: **157**.
- Public headers under `include/quantiva/`: **154**; several headers declare more than one callable API or define shared value types.
- Production C translation units in `src/`: **154**.
- Direct test-call inventory: **157/157** implemented APIs have at least one call in an enabled root or preserved module test source. This is syntactic direct-call coverage and does not certify complete semantic coverage.
- One legacy declaration had no definition, no direct callers, and no executable test. It was excluded from the product API rather than inventing an implementation.

## Completed in this pass

- Migrated implemented public callable symbols and public types to the `quantiva_` namespace and moved public headers under `include/quantiva/`.
- Replaced the source glob with an explicit production source list and added a namespaced static target, install rules and CMake package export.
- Added 27 direct expected-value checks for functions without a located direct call in the prior root/module test scan.
- Fixed a test-only wrong output-pointer type exposed by MSVC strict compilation; no production arithmetic defect was established by this issue.
- Removed an unnecessary mandatory C++ compiler requirement from the production-only CMake configuration; C++ is enabled only in the optional test configuration.
- Repaired four generated public headers whose migration facade left malformed conditional/guard structure; C and C++ header tests now compile.
- Normalized source-body comparison found all 157 mapped operation bodies unchanged after reversing the public symbol prefix and corresponding constant/enumeration renames. This is a structural check, not a proof of mathematical correctness.
- Installed C and C++ consumers, strict direct-source example, C-only no-tests CMake build, whole-archive link and duplicate namespaced external-symbol scan passed.

## Current validation

- GCC 16.1.0 Debug/Release: PASS, 412/412 each.
- Clang 22.1.8 Windows GNU target Debug/Release: PASS, 412/412 each.
- MSVC 19.42.34444 Debug/Release: PASS, 395/395 each. Seventeen optional `__int128` oracle programs are not available in this compiler configuration.
- ASan and UBSan: NOT RUN locally; available Windows compiler/runtime combinations did not provide a usable runtime. Remote Actions run 45823526283 also did not start any test steps because of the account billing/spending-limit restriction. See `TESTING.md`.
- Current ESP32-S3 source/API validation: **HW NOT VERIFIED**.
- Per-operation performance and isolated library memory: **NOT MEASURED**.

## Open items

- Review and complete precise normative contracts for each API; do not infer ranges, rounding, aliasing, or failure-output guarantees from names alone.
- Preserve and independently revalidate every original oracle after legacy module packages and migration snapshots are moved out of the product tree. The current CMake suite executes compatible preserved oracle tests, but package/provenance cleanup is not complete.
- Run sanitizer jobs and verify the actual remote workflow on the final commit.
- Perform current-revision authorized ESP32-S3 testing and isolated performance/footprint measurements when available.
- Complete cross-library integration, symbol and target-collision checks for the complete collection.

## Readiness

Quantiva's namespaced implementation and host build integration are substantially productized, but this audit remains **PARTIAL**. Outstanding contract review, sanitizer/remote CI, hardware, performance and collection-wide integration work prevent a release-readiness claim.
