# Changelog

## 0.2.0 - Unreleased

### Changes

- Removed historical research-state suffixes from validated public API symbols and state types; implementation algorithms are unchanged.
- Updated the quick-start example to use the current public fixed-point conversion API.

- Removed `quantiva_bitset_count_ones_u32` from the public API; Quantiva now uses a private, unchanged bit-count helper for its autocorrelation operations. The general bit-count operation is provided by the dedicated bit-manipulation library.
- Removed the duplicate public `quantiva_surprisal_q_experiment` export after exhaustive-domain oracle validation. Its unchanged logarithm algorithm now lives in the private implementation of `quantiva_surprisal_q`; the test-only legacy alias still exercises the wrapper.

### Validation

- Current source test results are recorded in [TESTING.md](docs/TESTING.md). This version has not been published.
