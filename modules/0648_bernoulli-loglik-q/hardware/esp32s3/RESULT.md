# ESP32-S3 validation: rm_bernoulli_loglik_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), with Arduino CLI 1.4.1 and ESP32 Arduino core 3.3.10. The full board suite passed after correcting a monotonicity assertion in the harness; the independent host suite also passed.

## What it does and category

For Q16.16 probability `p` and binary outcome `y`, selects `p` when `y=1` or `65536-p` when `y=0`, then returns an approximation of `ln(selected/65536)` in signed Q16.16. Category: fixed-point statistics / Bernoulli scoring. It is stateless, heap-free, and has no tables or global state.

## Device validation

- Evaluated the complete probability grid for both outcomes: 131,072 finite `(p,y)` pairs, with the two zero-probability endpoint observations rejected and their output sentinel preserved. Firmware checked nonpositive results, monotonicity, and range during the pass.
- Independently recomputed Decimal(70-digit), ties-to-even outputs on the host for all finite pairs and compared count, signed sum, XOR, weighted sum, minimum, and maximum with the board's full-grid report: PASS. These are aggregate fingerprints; see next item for individual device-side oracle comparisons.
- Checked 2,048 deterministic device input/output vectors individually against the independent Python Decimal oracle: PASS.
- Existing candidate host differential test individually checked all 131,072 finite pairs against Decimal and observed maximum absolute error of 1 raw Q16.16 LSB. Pytest: 1 passed. Strict GCC C11 endpoint and invalid-input smoke test: PASS.
- Invalid probability, invalid outcome, null output, and both impossible endpoint observations rejected as specified; non-null output remained unchanged on rejected inputs: PASS.
- Board reported zero failures. Suite duration was 6,182,151 us including the full grid and serial vector reporting. Separate 1,000-call cycle sample at `(p=12345,y=1)` measured 10,969 cycles/call, about 45.7 us at 240 MHz.
- Arduino image: 310,684 bytes flash; 22,184 bytes global RAM; 352,636 bytes free heap reported after the suite.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 484 bytes text, zero data, zero BSS. Compiler static stack reports are 64 bytes for the public function and 48 bytes for its division helper; the conservative nested-call sum is 112 bytes, subject to compiler call layout. The implementation normalizes the input and evaluates a 24-term odd atanh series with widened integer divisions, so it is substantially more expensive than basic fixed-point transforms. Reproduced host benchmark: 100,000 calls in 0.031 s; host timing does not predict MCU throughput.

## Build and compiler validation

Arduino build and upload succeeded; esptool verified flashed image hashes. Strict host GCC C11 smoke and full candidate pytest passed. Clang-cl 22.1 `/W4 /WX` source compile passed. ASan/UBSan and MSVC were unavailable in the prior research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for deterministic binary-observation log scoring in a constrained classifier, sensor diagnostic, or small Bayesian estimator when floating point is unavailable and a one-LSB error bound is acceptable.

Not useful for high-rate control or signal-processing paths on a small MCU: approximately 45.7 us per call at 240 MHz is costly. It is also unsuitable when zero likelihood must be represented as negative infinity, when a different probability scale is required, or when a tuned floating-point `log`/`log1p` implementation is cheaper and accurate enough. A lookup table could reduce runtime for a coarser, explicitly bounded domain at the cost of ROM.

## Alternatives and redundancy

A floating-point `log(p)` or `log1p(-p)` is simpler when an FPU/library implementation is available. Existing `rm_q_inv_sigmoid_q0_16` computes log odds, which is a related but distinct contract and does not directly return Bernoulli log likelihood. This candidate adds a reusable fixed-point contract, but only for a narrow statistics/ML use case; it remains SPECIALIZED and is not automatically promoted to the general public API.

## Limitations

The error guarantee is at most one raw Q16.16 output LSB relative to the correctly rounded exact logarithm, not bit identity. Impossible observations return false rather than representing negative infinity. 64-bit division and the atanh series dominate MCU cost. Aggregate fingerprints on the board supplement, but do not replace, the full independent host differential test.

## Final rationale

The full finite input domain passed host Decimal differential testing and board exhaustive aggregate/monotonic checks, with 2,048 individual board vectors also matching Decimal. The approximation is precise and bounded but expensive for this device and useful in a narrow scoring context. Retain as SPECIALIZED.
