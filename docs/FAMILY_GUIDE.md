# Quantiva functional guide

Quantiva provides fixed-point and integer operations in several practical areas. These groupings describe API use; they do not imply that similarly named operations share the same numeric contract.

- **Fixed-point arithmetic and conversion:** Q-format rounding, conversion, saturation, scale and ratio operations.
- **Interpolation and curves:** linear, polynomial, Bezier, Hermite, Lagrange, Newton and rational interpolation/evaluation.
- **Approximation and error analysis:** error summaries, approximation comparison, decimal representation error, quantization and LUT sizing.
- **Complex arithmetic and signal operations:** complex arithmetic, magnitudes, rotations, correlators, slicing and discrete signal utilities.
- **Statistics and estimation:** quantile updates, Kalman operations, innovation/outlier scoring, distribution helpers and entropy-related estimates.
- **Geometry and motion:** bounds, distances, trajectory steps, acceleration/velocity requirements and range operations.
- **Physical and system estimates:** environmental estimates, storage/charge margins, communication goodput and serialization delay, timers and counter expansion.
- **Bit and data utilities:** bit counts, overlaps, similarity and compact data transforms.

The canonical API list and exact declarations are in `API_REFERENCE.md`. Input limits, rounding, failure behavior and output preservation are operation-specific. Where a public header lacks a descriptive contract comment, the reference marks that gap instead of inferring a guarantee.

## Selection guidance

Include only the needed public headers and link `Quantiva::Quantiva`. For direct source integration, inspect the selected implementation's includes and calls to other Quantiva functions before compiling a minimal source set. Current compiler, sanitizer, C++ interoperability and hardware status are summarized in `TESTING.md` and `PERFORMANCE.md`.
