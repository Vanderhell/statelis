# ESP32-S3 validation: rm_odds_probability_q

## Result

Validated the isolated candidate on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), using Arduino CLI 1.4.1 and ESP32 Arduino core 3.3.10. Device and host checks passed.

## What it does and category

Converts unsigned Q16.16 odds `o` to Q16.16 probability `o/(1+o)`, nearest-even rounded. All `uint32_t` raw odds are valid; the output is in `[0, 65536]`. Category: fixed-point probability conversion. It is stateless and uses no heap or global state.

## Device validation

- Exhaustively evaluated all 65,536 odds values from 0 through 65,535 on the device. The host independently computed exact rational nearest-even outputs with integer quotient/remainder and compared three aggregate fingerprints (sum, XOR, and weighted sum) against the device report. The device also checked output range and monotonicity: PASS.
- Tested 8,192 deterministic, unique full-width `uint32_t` odds values on the device. Every input/output pair was streamed and individually checked against the independent exact-rational Python oracle: PASS.
- The host candidate suite independently checked 65,536 low-domain cases and 100,000 deterministic full-width cases against `fractions.Fraction`: PASS. Strict GCC C11 endpoint/null smoke test: PASS.
- Nearest-even ties cannot occur for this mapping. A tie would require `2*o*S=(2q+1)*(o+S)`, where `S=2^16`; hence `(2S-(2q+1))*(o+S)=2S^2=2^33`. The first factor is odd, so `o+S` must be a power of two. For `o+S=2^k` with `k>=16`, the odd factor would be `2^17-2^(33-k)`, which is even (or zero), contradiction. The rounding contract is retained for uniformity and safety.
- Device suite elapsed 5,694,048 us including output and USB synchronization for the 8,192 individually reported vectors. This is not the operation runtime. A separate 10,000-call cycle-counter sample measured 205 cycles/call at input `0xF1234567`, approximately 0.854 us at 240 MHz.
- Firmware reported zero failures. Flash image: 310,024 bytes; globals: 22,184 bytes; free heap after tests: 352,636 bytes.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 98 bytes text, 0 data, 0 BSS; compiler stack report: 48 bytes static. The candidate performs one widened 64-bit multiply, divide, and remainder. The existing host benchmark for 10 million seeded odds conversions reported 0.108 s; host throughput is not an MCU timing substitute. Variable-width division is the main target-dependent cost.

## Build and compiler validation

Arduino build and upload succeeded; flash contents were hash-verified by esptool. Strict host GCC C11 smoke test passed. Clang-cl 22.1 strict source compile passed. Candidate Python pytest: 1 passed. ASan/UBSan and MSVC were unavailable in the prior research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful when firmware stores odds and must produce a deterministic fixed-point probability for Bayesian evidence, risk displays, or diagnostics, while accepting saturation to exact certainty for very large odds.

Not useful when downstream code can compare odds directly, when logarithmic odds or much finer near-certainty resolution are needed, or when variable integer division is too costly. A bounded lookup/reciprocal approximation may be preferable for restricted ranges; floating point may be simpler on MCUs with an FPU and compatible numerical requirements.

## Alternatives and relationship

The complementary candidate `rm_probability_odds_q` performs probability-to-odds conversion and rejects certainty. This primitive handles the full odds input domain, but large odds quantize to probability 1.0. A direct threshold comparison avoids conversion if the consumer only needs a decision.

## Limitations

The Q16.16 scale follows RoundMath conventions. Q16.16 cannot distinguish sufficiently large finite odds from certainty. Runtime of 64-bit division depends on the MCU/compiler. USB reporting materially dominates the device suite duration.

## Final rationale

The device passed exhaustive low-domain monotonic/range checks and 8,192 individually checked full-width vectors. Independent host differential coverage adds 100,000 full-width cases. The implementation has small code and state footprint, but fixed-point odds conversion is a specialized Bayesian/diagnostics use and incurs variable division; it remains SPECIALIZED rather than entering the general public API automatically.
