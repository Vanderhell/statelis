# ESP32-S3 validation: rm_probability_entropy_binary_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1, and ESP32 Arduino core 3.3.10. All device, host, and compiler checks passed.

## What it does and category

Computes binary Shannon entropy in nats for Q16.16 probability `p`, returning an unsigned Q16.16 approximation to `-p ln(p) -(1-p) ln(1-p)`. Zero-weight terms at the endpoints are omitted. Category: fixed-point probability / uncertainty metric. Stateless and heap-free; it composes two calls to the Bernoulli log-likelihood candidate #648.

## Device validation

- Exhaustively computed all 65,537 input probabilities on the ESP32-S3 and individually compared each returned value with an independent 70-digit Python Decimal oracle. Maximum absolute error was 1 raw Q16.16 LSB: PASS.
- The host ACK protocol confirmed ordering and complete delivery. The device also reported full-grid sum 2,147,483,652, XOR 45,426, weighted sum 2,147,614,724, and maximum 45,426; those fingerprints matched the streamed board outputs. (The exact Decimal-rounded full-grid sum differs by 42 because the contract is an approximation with a per-input error allowance.)
- Checked symmetry `H(p)=H(65536-p)` within one LSB for all 65,537 inputs. A further 2,048 seeded device inputs individually matched Decimal within one LSB: PASS.
- Invalid probability and null output were rejected with output preservation; endpoints returned zero and the midpoint was the maximum tested value. Firmware reported zero failures.
- The full device suite took 83,250,001 us including ACK pacing, serial transfer, and the exhaustive run. Separate cycle samples: `p=32768` took 22,350 cycles/call (~93.1 us); `p=1` took 22,195 (~92.5 us), at 240 MHz.
- Firmware image: 310,972 bytes flash; 22,192 bytes globals; 352,628 bytes free heap reported after testing.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: entropy object 232 bytes text; its Bernoulli log-likelihood dependency 484 bytes text; both have zero data and BSS. Static stack reports: entropy 48 bytes, log-likelihood 64 bytes, division helper 48 bytes. The conservative nested call-chain sum is 160 bytes, excluding caller and ABI effects. Reproduced host benchmark: 1 million entropy calls in 0.627 s; host timing does not predict MCU latency.

## Build and compiler validation

Arduino build/upload succeeded and esptool verified flash hashes. Strict GCC C11 endpoint/invalid smoke and exhaustive candidate pytest passed; pytest covers all 65,537 probabilities plus 100,000 seeded inputs against Decimal with error <=2 LSB. Clang-cl 22.1 `/W4 /WX` compiled both entropy and dependency sources. ASan/UBSan and MSVC were unavailable in prior research; no MCU sanitizer was run.

## Embedded usefulness

Useful for infrequent confidence scoring in a small classifier, sensor-quality monitor, or diagnostic that needs a scalar measure of uncertainty in a binary probability and can accept the Q16.16 approximation.

Not useful for a hot loop on a small MCU: one call costs about 93 us on this ESP32-S3 because it invokes the logarithm series for both outcomes. A comparison or threshold is preferable when only a decision is needed. A small lookup table is better for a fixed probability grid; floating point is simpler when an FPU is available. This metric is in nats, not bits.

## Alternatives and redundancy

The primitive is explicitly composed from the Bernoulli log-likelihood contract in candidate #648, weighting both outcome terms and defining endpoint behavior. It does not add a new logarithm approximation, but packages a reusable entropy contract. Floating-point `-p*log(p)-(1-p)*log1p(-p)` and bounded lookup/interpolation are alternatives. No production entropy API exists.

## Limitations

The <=2-LSB guarantee is empirical across the complete quantized input domain, not a proof over every intermediate fixed-point approximation; this device build observed <=1 LSB. Runtime and stack are high for a scalar primitive. Repeated entropy values need a different aggregation contract, and probability scale is fixed to Q16.16.

## Final rationale

The entire input domain was tested on-device, with every output checked against an independent Decimal oracle; maximum error was 1 LSB. Symmetry, endpoints, invalid preservation, and 2,048 additional vectors passed. The result is accurate but relatively expensive and narrow, so retain as SPECIALIZED outside the default public API.
