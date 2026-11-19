# ESP32-S3 validation: rm_probability_cross_entropy_binary_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1, and ESP32 Arduino core 3.3.10. Device and host tests passed.

## What it does and category

Computes binary cross-entropy in nats between Q16.16 target probability `q` and prediction `p`: `-q ln(p) -(1-q) ln(1-p)`. Terms with zero target mass are omitted. Category: fixed-point statistics / binary model scoring. Stateless and heap-free; it composes two calls to the Bernoulli log-likelihood primitive #648.

## Device validation

- Individually tested every point of a 257×257 grid: 66,049 target/prediction pairs with 256-raw-step spacing, including all endpoints. Every finite output matched the independent 70-digit Decimal oracle within 2 raw Q16.16 LSB; impossible endpoint likelihoods were rejected with the output sentinel unchanged: PASS.
- Tested 2,048 additional seeded full-range pairs individually against Decimal, including explicit impossible endpoints, exact matches, and near-boundary probabilities: PASS.
- On every finite diagonal case `q==p`, the result agreed with independently computed binary entropy within 4 raw LSB, accounting for approximation in both composed metrics: PASS.
- Firmware also checked finite-output range and validity over the full device grid and random cases. Invalid out-of-range inputs and null output were checked by the strict host C smoke test. Firmware reported zero failures.
- Device suite duration: 82,383,002 us including Decimal-checked serial transport and ACK pacing. Cycle samples: `q=40000,p=30000` took 22,035 cycles/call (~91.8 us); `q=40000,p=1` took 22,205 (~92.5 us) at 240 MHz.
- Firmware image: 311,260 bytes flash; 22,192 bytes globals; 352,628 bytes free heap reported after tests.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: cross-entropy object 248 bytes text and its log-likelihood dependency 484 bytes text; both have zero data and BSS. Static stack reports: cross-entropy 48 bytes, log-likelihood 64 bytes, division helper 48 bytes. Conservative nested call-chain sum: 160 bytes, excluding caller and ABI effects. Reproduced host benchmark: 1 million evaluations in 0.705 s; this does not predict MCU timing.

## Build and compiler validation

Arduino build/upload succeeded; esptool verified flash hashes. Strict GCC C11 endpoint/invalid smoke and candidate pytest passed; pytest checked a 17×17 grid plus 100,000 seeded full-range pairs against Decimal. Clang-cl 22.1 `/W4 /WX` compiled both cross-entropy and dependency sources. ASan/UBSan and MSVC were unavailable in prior candidate research; no MCU sanitizer was run.

## Embedded usefulness

Useful for occasional loss or score reporting in a binary classifier, sensor-health model, or embedded diagnostic that compares a target probability with a predicted probability and needs deterministic fixed-point output.

Not useful for a hot control loop on a small MCU: this ESP32-S3 measured about 92 us per call because both log terms use the bounded series. It is also unsuitable for multiclass loss, accumulated training loss, or a workflow that needs a policy for clipping zero predictions; this contract rejects an impossible target event. Floating point is simpler when an FPU is available, and a lookup table can be faster for fixed probability grids. Output units are nats, not bits.

## Alternatives and redundancy

Candidate #648 supplies individual Bernoulli log likelihoods; this function packages them as a weighted target-distribution score and defines endpoint handling. Candidate #659 entropy is the special case `target==prediction`. Both are meaningful but thin compositions of the same log primitive. Direct floating-point binary cross-entropy or caller-side log-likelihood accumulation are alternatives. No production cross-entropy API exists.

## Limitations

The tested error ceiling of 2 LSB is empirical over the tested device/host cases, not a formal proof over all intermediate approximation states. The range and scale are fixed to binary Q16.16 probabilities; outputs are nats. Two logarithm terms dominate runtime and nested stack use. The API does not choose a prediction clipping policy.

## Final rationale

The complete 66,049-point device grid and 2,048 seeded full-range cases passed individual Decimal comparison, with impossible-event preservation and diagonal entropy identity checks. This is a distinct binary-scoring contract but narrow and expensive, so retain as SPECIALIZED outside the default public API.
