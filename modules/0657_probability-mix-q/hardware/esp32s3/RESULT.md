# ESP32-S3 validation: rm_probability_mix_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1 and ESP32 Arduino core 3.3.10. Device and host tests passed.

## What it does and category

Computes the exact nearest-even Q16.16 convex blend `(alpha*p + (65536-alpha)*q)/65536` for probability operands `p`, `q`, and interpolation weight `alpha`, each in `[0,65536]`. Category: fixed-point probability interpolation. Stateless, heap-free, with no global state.

## Device validation

- Tested the complete 17×17×17 coarse grid (4,913 tuples; raw values at 4,096-step intervals). Every device output was individually compared with Python `Fraction` exact-rational rounding. The board also checked convex bounds and complement symmetry `mix(p,q,a)==mix(q,p,65536-a)`: PASS.
- Tested 4,096 deterministic random valid tuples on-device, individually against the Fraction oracle and convex bounds: PASS.
- Strict host GCC C11 smoke covered midpoint/endpoints and invalid preservation. Candidate pytest passed (1 test), including boundary grids, 100,000 seeded tuples, exact Fraction comparisons, symmetry, and convex bounds.
- Invalid out-of-range operands and null output were rejected with output sentinel preserved. Device reported zero failures.
- Test suite duration was 5,027,077 us including serial output of all vectors. Separate cycle sample measured 55 cycles/call (~0.229 us at 240 MHz).
- Firmware image: 310,368 bytes flash; 22,184 bytes globals; 352,636 bytes free heap reported after testing.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 124 bytes text, zero data, zero BSS; static stack report 48 bytes. Work is a fixed number of widened integer multiplies, addition, division, and remainder. Reproduced host benchmark: 10 million calls in 0.091 s; this does not predict MCU timing.

## Build and compiler validation

Arduino build and upload succeeded and esptool verified flash hashes. Strict GCC C11 smoke, candidate pytest, and Clang-cl 22.1 `/W4 /WX` source compile passed. ASan/UBSan and MSVC were unavailable in the prior research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for blending calibrated probabilities, confidence estimates, or sensor-fusion inputs when all sources use the same Q16.16 representation and deterministic ties-to-even arithmetic is desired.

Not useful when the values are not probabilities, scales differ, or only one local interpolation is needed and an inline widened expression is clearer. Floating point is preferable where its cost is acceptable and broader precision/range or fewer format-specific APIs matter. The named function's range checking is helpful at module boundaries but adds little for already-validated local values.

## Alternatives and redundancy

A direct widened integer expression implements the same mathematical interpolation. Existing table interpolation handles a different problem: selecting/interpolating among table points rather than blending two probability values. Union/intersection primitives represent event composition and are not equivalent. No matching public probability-mix contract was found, but this remains a narrow scale-specific helper.

## Limitations

Inputs are fixed to unsigned Q16.16 probabilities. Mixing arbitrary signed values or another fixed-point scale requires another contract. The function performs deterministic exact-rational nearest-even rounding to one raw output unit.

## Final rationale

All 4,913 coarse device cases and 4,096 seeded device cases matched the independent Fraction oracle individually, with symmetry and convexity checks; the host suite adds 100,000 seeded cases. The implementation is small and fast but specialized to Q16.16 probabilities, so retain as SPECIALIZED outside the default public API.
