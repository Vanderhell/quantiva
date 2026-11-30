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

The preceding tree had 156 public functions in 153 headers. Quantiva internalized four duplicate support operations: Q multiply-round and Q-to-integer conversion (owned by Quantelis), safe magnitude (owned by Claudaris), and Q division-round-even (owned by Quantelis). The private Q divide helper is used only by `q_hard_sigmoid_q16`; its expected-value test uses independent integer arithmetic. Archived Leaky ReLU and hard-sigmoid oracle tests retain test-only bridges. The current public surface is 152 functions in 149 headers.

Current revision results: GCC 16.1.0 strict C99 Debug/Release **PASS, 408/408 each**; Clang 22.1.8 Windows GNU strict Debug/Release **PASS, 408/408 each**; MSVC 19.42.34444 strict Debug/Release **PASS, 391/391 each**. MSVC does not support 17 optional `__int128` oracle programs.

Current full-suite matrix for the 152-function public surface, with strict target warnings enabled:

| Toolchain | Configuration | CTest result | Notes |
|---|---|---:|---|
| GCC 16.1.0 (MinGW-w64 UCRT) | Debug | PASS, 408/408 | Current source revision; `__int128` oracle tests enabled |
| GCC 16.1.0 (MinGW-w64 UCRT) | Release | PASS, 408/408 | Current source revision; Release checks remain active |
| Clang 22.1.8, Windows GNU target | Debug | PASS, 408/408 | Current source revision; `__int128` oracle tests enabled |
| Clang 22.1.8, Windows GNU target | Release | PASS, 408/408 | Current source revision; Release checks remain active |
| MSVC 19.42.34444 | Debug | PASS, 391/391 | Current source revision; 17 optional `__int128` oracle programs skipped by compiler capability check |
| MSVC 19.42.34444 | Release | PASS, 391/391 | Current source revision; same optional-test limitation |

The suite includes 149 isolated public-header C builds, a combined C++ header-and-link executable, root direct tests, and enabled archived oracle tests. A lexical cross-check of public declarations against enabled root and preserved oracle test sources found direct calls for 152/152 current APIs, including documented legacy `pc_*` test aliases. `tests/q_hypot2_differential.c` exercises `quantiva_q_hypot2` with boundary and 100,000 fixed-seed cases against a restoring-square-root oracle. These checks are direct-call evidence, not proof of complete branch coverage or exhaustive correctness.

One prior declaration had no implementation and no test or module use. It was not carried into the product API. Quantiva previously exposed 157 implemented operations; after internalizing the generic bit-count helper and four duplicate support operations, it currently exposes 152 public APIs in 149 headers.

## Integration checks

- Installed CMake package: C consumer configured, built, and ran successfully using `find_package(Quantiva)` and `Quantiva::Quantiva`.
- Direct selected-source integration for the updated Q conversion support: NOT RUN on this revision.
- Production-only CMake configure/build passed with GCC and an intentionally unavailable C++ compiler, confirming that C++ is not required when tests are disabled.
- Prior-revision whole-archive link passed; its scan found 157 external `quantiva_` definitions and 156 unique names. This historical scan predates all four support-helper internalizations; current exported-symbol recount is NOT RUN.
- All installed headers compile independently as C; all headers together compile and link from C++.

## Sanitizers

- AddressSanitizer: GCC 13.3.0, Ubuntu 24.04 under WSL, full suite **PASS 408/408**.
- UndefinedBehaviorSanitizer: GCC 13.3.0, Ubuntu 24.04 under WSL, `-fno-sanitize-recover=all`, full suite **PASS 408/408**.
- The Windows GCC distribution does not provide `libasan` or `libubsan`; those configurations were run in WSL instead. Test executables on Unix link `m` where archived/test oracle sources require math-library symbols; the production static target has no `libm` dependency.
- On pushed commit `adb0c92081c36f8fd8438e29bb72cb014ce274f5`, GitHub Actions run [46416849493](https://github.com/Vanderhell/quantiva/actions/runs/46416849493) concluded failure: all eight jobs ended before runner assignment (`runner_id=0`, no steps/logs). Therefore remote CI is **NOT VERIFIED**; this is not evidence of a source test failure or pass. Earlier run 45823526283 was also blocked before steps.

## Hardware

**HW NOT VERIFIED** for the current namespaced source revision. No current 152-API hardware run or per-operation timing was performed. Historical module-level records do not establish full current API hardware coverage.


## Public ownership cleanup

The bit-count implementation is private supporting code used by `bit_autocorr1_q` and `bit_autocorr2_q`; `quantiva_bitset_count_ones_u32` is no longer a public Quantiva API. The Q multiply-round and Q-to-integer routines are also private, used by `kalman2_cov_update_q` and `q_convert_sat` respectively; the primary standalone operations are provided by Quantelis. Their calculations were moved unchanged to `src/internal/q_arithmetic_support.h`. The complete current-source host matrix above passes.
