# Quantiva Testing

## Reproducible host checks

The tests are opt-in for consumers and remain active in Release (`-UNDEBUG` for GCC/Clang and `/UNDEBUG` for MSVC). Configure each build separately:

```sh
cmake -S . -B build -DQUANTIVA_BUILD_TESTS=ON -DQUANTIVA_BUILD_ARCHIVED_TESTS=ON -DQUANTIVA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use `-DCMAKE_BUILD_TYPE=Release` in a separate build directory for Release.

## Current local results

The 144 original module packages (559 files) are preserved under
`tests/oracle/legacy_modules/`.
CMake archived-test targets now read from this test-only path and exclude these
sources from the production library and installation.

The current tree has 150 public functions in 148 headers. Quantiva internalized five cross-library support operations: Q multiply-round and Q-to-integer conversion (owned by Quantelis), safe magnitude (owned by Claudaris), Q division-round-even (owned by Quantelis), and trailing-zero count (owned by Binavex). The generic bit-count support operation was also made private. The private Q divide helper is used only by `q_hard_sigmoid_q16`; archived tests retain test-only bridges. Trailing-zero count is private to `q_decimal_places`; archived tests retain a compatibility bridge with an independent loop oracle. Direct differential tests cover decimal-place counts and signed ratio interpolation against independent exact references; each includes edge boundaries and 100,000 fixed-seed cases. The ratio interpolation test also verifies convex bounds, symmetry and output preservation on invalid input.

Full matrix recorded before commit `60cd991` (409 tests): GCC 16.1.0 strict C99 Debug/Release **PASS, 409/409 each**; Clang 22.1.8 Windows GNU strict Debug/Release **PASS, 409/409 each**; MSVC 19.42.34444 strict Debug/Release **PASS, 392/392 each**. MSVC does not support 17 optional `__int128` oracle programs.

Previously recorded full-suite matrix for the 151-function public surface at commit `4af60d9`, with strict target warnings enabled:

| Toolchain | Configuration | CTest result | Notes |
|---|---|---:|---|
| GCC 16.1.0 (MinGW-w64 UCRT) | Debug | PASS, 409/409 | 4af60d9 revision; `__int128` oracle tests enabled |
| GCC 16.1.0 (MinGW-w64 UCRT) | Release | PASS, 409/409 | 4af60d9 revision; Release checks remain active |
| Clang 22.1.8, Windows GNU target | Debug | PASS, 409/409 | 4af60d9 revision; `__int128` oracle tests enabled |
| Clang 22.1.8, Windows GNU target | Release | PASS, 409/409 | 4af60d9 revision; Release checks remain active |
| MSVC 19.42.34444 | Debug | PASS, 392/392 | Current local source revision; 17 optional `__int128` oracle programs skipped by compiler capability check |
| MSVC 19.42.34444 | Release | PASS, 392/392 | Current local source revision; same optional-test limitation |

At the earlier 4af60d9 revision, the suite included 148 isolated public-header C builds, a combined C++ header-and-link executable, root direct tests, and enabled archived oracle tests. A lexical cross-check of public declarations against enabled root and preserved oracle test sources found direct calls for 151/151 APIs at that historical revision, including documented legacy `pc_*` test aliases. `tests/q_hypot2_differential.c` exercises `quantiva_q_hypot2` with boundary and 100,000 fixed-seed cases against a restoring-square-root oracle. These checks are direct-call evidence, not proof of complete branch coverage or exhaustive correctness.

`tests/surprisal_q_differential.c` directly checks `quantiva_surprisal_q` over every valid Q16.16 probability code (1..65536), compares with long-double `logl`, and checks monotonicity and invalid-output preservation. The GCC 16.1 strict C99 Release full build and CTest passed 412/412 after internalizing the duplicate export; the full suite included archived tests. Clang/MSVC/sanitizer results above predate this API-surface change.

`tests/approx_metrics_differential.c` exercises the convexity, maximum error,
relative error, merge/chord error, and RMS error APIs with 100,000 fixed-seed
cases per operation, independent widened or long-double references, and
`INT32_MIN`/`INT32_MAX` plus invalid-output boundary cases. The final test
source passed as a targeted GCC 16.1 strict C99 Release CTest (1/1) and Debug
CTest (1/1). A full-suite run is not claimed for this last test-only revision.

`tests/sensor_metric_differential.c` checks capacitance estimation,
capacitive-proximity scaling, compression savings, and constant-acceleration
prediction with 100,000 fixed-seed cases per API. Long-double references cover
representable random domains; explicit vectors cover maximum uint32 products,
signed threshold extremes, rounding ties, overflow rejection and unchanged
outputs. The final source passed targeted strict GCC 16.1 C99 Release and
Debug CTest (1/1 each). The suite was not rerun in full after this addition.

`tests/cpx_clamp_mag_q_differential.c` checks 100,000 fixed-seed full-range
complex inputs and boundary magnitudes against a `sqrtl`-based independent
reference, corrected with integer square comparisons. It also checks in-place
operation and NULL-input output preservation. Strict GCC 16.1 C99 Debug and
Release each pass the header check and direct test (2/2); no production defect
was found and the whole test suite was not rerun.

One prior declaration had no implementation and no test or module use. It was not carried into the product API. Quantiva previously exposed 157 implemented operations; after internalizing the generic bit-count helper and five duplicate support operations, it currently exposes 150 public APIs in 148 headers.

## Integration checks

- Installed CMake package: C consumer configured, built, and ran successfully using `find_package(Quantiva)` and `Quantiva::Quantiva`.
- Direct selected-source integration (`q_decimal_places.c` with only its public and private include paths): GCC strict C99 build/run PASS; boundary and 100,000 seeded differential cases passed.
- Production-only CMake configure/build passed with GCC and an intentionally unavailable C++ compiler, confirming that C++ is not required when tests are disabled.
- Current 29-library GCC and MSVC Release whole-archive C/C++ checks: PASS 2/2 each. Fresh installed `find_package()` C/C++ consumers: PASS 2/2 each; each install has 1,141 public headers and omits `quantiva/ctz_u64.h`.
- Current GCC archive scan found 1,147 namespace-prefixed external definitions and 1,147 unique names across the 29 libraries, with zero collisions; `quantiva_ctz_u64` is absent.
- All installed headers compile independently as C; all headers together compile and link from C++.

## Sanitizers

- AddressSanitizer: GCC 13.3.0, Ubuntu 24.04 under WSL, 4af60d9 revision **PASS 409/409**; not rerun after commit 60cd991.
- UndefinedBehaviorSanitizer: GCC 13.3.0, Ubuntu 24.04 under WSL, `-fno-sanitize-recover=all`, 4af60d9 revision **PASS 409/409**; not rerun after commit 60cd991.
- The Windows GCC distribution does not provide `libasan` or `libubsan`; those configurations were run in WSL instead. Test executables on Unix link `m` where archived/test oracle sources require math-library symbols; the production static target has no `libm` dependency.
- For test commit `cd1866e054f526d2b980ac0c56a017f974fd9e9f`, GitHub Actions run [46428695575](https://github.com/Vanderhell/quantiva/actions/runs/46428695575) concluded failure across all eight jobs. GitHub reports `runner_id=0`, no runner names, zero steps, and no logs for every job. Thus no CI job actually executed; remote validation is **NOT VERIFIED**. The complete local matrix above is separate evidence.

## Hardware

**HW NOT VERIFIED** for the current namespaced source revision. No current 150-API hardware run or per-operation timing was performed. Historical module-level records do not establish full current API hardware coverage.


## Public ownership cleanup

The bit-count implementation is private supporting code used by `bit_autocorr1_q` and `bit_autocorr2_q`. Q multiply-round and Q-to-integer routines are private; their primary standalone operations belong to Quantelis. Q division-round-even is private to hard sigmoid and belongs primarily to Quantelis. Trailing-zero count is private to decimal-place conversion and belongs primarily to Binavex. The current-source host and sanitizer matrices above pass.

`tests/range_expand_differential.c` directly validates `quantiva_range_expand_i32` over boundary combinations and 100,000 fixed-seed inputs. Its independent oracle evaluates the mathematical endpoints in `int64_t`; checks cover successful results, invalid bounds, overflow, NULL/aliased output pointers, and output preservation. The targeted GCC 16.1 Release CTest passed 1/1. This targeted result does not change the prior full-suite matrix counts.


## Verification after range expansion test

For commit 60cd9919c16ca59e14aa0d112acf2a05a63f4596, GCC 16.1.0 MinGW UCRT Release with strict warnings built and ran the complete enabled CTest suite: **PASS 410/410** (68.32 seconds). This is the only full host configuration rerun after adding the new test. GitHub Actions run [46432962703](https://github.com/Vanderhell/quantiva/actions/runs/46432962703) failed all eight jobs before any steps were executed; remote CI is **NOT VERIFIED**. Debug, Clang, MSVC, ASan, and UBSan for commit 60cd991 remain NOT RUN.

### Current continuation validation: periodic sine-table interpolation

`tests/quantiva_sine_lut_interp_q_differential.c` adds 100,000 fixed-seed cases against a separate long-double interpolation oracle, plus phase wrap, signed extrema, nearest-even positive/negative ties, NULL/zero-count errors, and unchanged-output checks. In the current GCC 16.1 strict C99 Release configuration, the full registered suite passed **411/411** (70.83 s). This test observed exact agreement on its cases; this is corpus evidence, not a proven global error bound. Current-revision Debug, Clang, MSVC, sanitizers, remote CI, and ESP32-S3 have not been rerun for this addition.

The pushed commit `bdb680926f898e77f7cc124e84331872c300de08` triggered [GitHub Actions run 46444733168](https://github.com/Vanderhell/quantiva/actions/runs/46444733168). All eight jobs failed before starting any steps (zero steps), so remote CI is blocked and did not execute tests.


The public `quantiva_surprisal_q` duplicate was removed from the Quantiva API and its algorithm moved into the internal implementation of `quantiva_surprisal_q`. The test-only legacy alias routes archived `pc_surprisal_q` calls to the current wrapper. This does not remove the mathematical primitive; Statelis remains its primary owner. The current GCC strict C99 Release full suite, including the exhaustive Quantiva wrapper oracle, passed 412/412 after this API-surface change.

### Current product naming revision

The APIs and state types that carried research-state suffixes were renamed in public headers, source filenames and maintained test callers. Preserved archive tests retain their original names and are mapped to current Quantiva symbols by test-only CMake compile definitions. MSVC 19.42.34444.0, Visual Studio 2022 x64, strict warnings passed **398/398 CTest in Debug** and **398/398 in Release** on this revision. The compiler lacks `__int128`, so 17 optional wide-integer tests were skipped as documented by CMake capability detection.
