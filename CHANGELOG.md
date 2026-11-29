# Changelog

## 0.2.0 - Unreleased

### Changes

- Removed `quantiva_bitset_count_ones_u32` from the public API; Quantiva now uses a private, unchanged bit-count helper for its autocorrelation operations. The general bit-count operation is provided by the dedicated bit-manipulation library.

### Validation

- Current source test results are recorded in [TESTING.md](docs/TESTING.md). This version has not been published.
