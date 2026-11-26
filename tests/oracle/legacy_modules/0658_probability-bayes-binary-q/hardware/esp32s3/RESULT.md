# ESP32-S3 validation: rm_probability_bayes_binary_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1, and ESP32 Arduino core 3.3.10. Device and host checks passed.

## What it does and category

Updates a Q16.16 prior probability from one binary observation and the observation likelihood under the true and false hypotheses. It computes the exact Bayes ratio with one final nearest-even rounding. Category: fixed-point Bayesian update / binary sensor diagnostics. Stateless, heap-free, no global state.

## Device validation

- Individually compared all 2,662 combinations in the selected 11-value prior/likelihood grid crossed with both observations against an independent Python `Fraction` Bayes oracle. Impossible evidence cases were rejected and retained their sentinel output: PASS.
- Individually compared 4,096 seeded full-range tuples with the exact Fraction oracle: PASS.
- Verified posterior stayed in `[0,65536]`, moved in the expected direction for likelihood evidence, complemented under hypothesis-label swap, and stayed unchanged under simultaneous observation/likelihood complement: PASS.
- Invalid priors/likelihoods, observation outside `{0,1}`, null output, and zero evidence under both hypotheses were rejected according to contract. Host strict GCC C11 boundary smoke and candidate pytest (100,000 deterministic full-range tuples plus boundary cases) passed.
- Firmware reported zero failures. Suite elapsed 3,452,090 us including serial output. Separate 10,000-call cycle sample measured 242 cycles/call (~1.01 us at 240 MHz).
- Firmware image: 310,688 bytes flash; 22,184 bytes globals; 352,636 bytes free heap reported after tests.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 196 bytes text, zero data, zero BSS; static stack report 48 bytes. Runtime is a constant number of 64-bit multiplies and one 64-bit division. Reproduced host benchmark: 10 million updates in 0.210 s; host timing does not predict MCU performance.

## Build and compiler validation

Arduino build/upload succeeded; esptool verified flashed image hashes. Strict host GCC C11 smoke, full candidate pytest, and Clang-cl 22.1 `/W4 /WX` source compile passed. ASan/UBSan and MSVC were unavailable in the prior research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for a small binary classifier, sensor fault monitor, or communication error diagnostic that updates a prior from one calibrated binary observation and needs deterministic fixed-point arithmetic without an FPU.

Not useful for multiclass models, correlated/repeated evidence that needs a log-domain state, poorly calibrated likelihoods, or high-rate paths on a small MCU. Floating point is clearer when its cost is acceptable. A fixed application may be simpler with a local formula, but this helper provides consistent validation, impossible-evidence, and rounding behavior.

## Alternatives and redundancy

A direct Bayes ratio or floating-point implementation is the local alternative. `rm_probability_conditional_q` handles a conditional ratio but does not incorporate a prior; odds/probability conversion primitives do not apply observation likelihoods. No existing RoundMath primitive provides this same prior-plus-binary-likelihood contract.

## Limitations

Only one binary observation is processed per call, all inputs are Q16.16, and impossible observations return false instead of representing an undefined posterior. Repeated updates may eventually quantize a probability to an endpoint; log odds or accumulated log likelihoods are more appropriate for long evidence sequences.

## Final rationale

Device cases and 100,000 host cases matched the independent exact-rational oracle; posterior range, evidence direction, symmetry, invalid preservation, and impossible evidence were checked. The contract is compact and meaningful for binary embedded diagnostics, but narrow; retain as SPECIALIZED outside the default public API.
