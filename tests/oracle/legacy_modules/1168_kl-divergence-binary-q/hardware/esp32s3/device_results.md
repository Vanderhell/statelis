# ESP32-S3 results: isolated `rm_kl_divergence_binary_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated implementation built with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa; build, upload, flash verification, and execution passed.
- Harness image: 280,319 bytes flash; globals: 21,500 bytes, including Arduino runtime and USB transport.

## Differential campaign

Three reset sessions each checked 20,000 probability pairs. Inputs include all combinations from endpoint/near-endpoint/half-probability values, directed equal pairs, complement pairs, seeded arbitrary pairs, and support-mismatch cases where the exact divergence is infinite. The independent 70-digit Python Decimal oracle uses `ln(raw)` and `log2(x)=ln(x)/ln(2)` from exact raw probabilities. Finite results matched within the established maximum of one UQ16.16 raw LSB; infinite cases returned failure without output mutation. All 60,000 cases passed.

| Reset run | Pairs | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 1,944.64 | 8.103 us | 5,551 |
| 2 | 20,000 | 1,951.81 | 8.133 us | 5,935 |
| 3 | 20,000 | 1,951.74 | 8.132 us | 5,552 |
| Total | 60,000 | 1,949.40 | 8.123 us | 5,935 |

The maximum is not a WCET bound and may include interrupts. The primitive is stateless; long-run drift testing is inapplicable.

## Compiler, stack, and cost

Strict GCC tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa build/upload passed. Host GCC `-Os` object text is 416 bytes; host stack report is 112 bytes for the API plus 8 bytes for the helper, not Xtensa stack use. Host GCC `-O2` measured 1 million fixed calls in 0.254 s versus 0.003 s for double/log2. Device mean is about 8.12 us/call, and target stack still needs a target-specific call-chain measurement before deployment.

## Embedded fit and disposition

Useful only for infrequent directional probability-drift or model-change diagnostics on no-FPU devices with sufficient stack, where a finite Q16.16 result and explicit failure for support mismatch are acceptable. Not useful in high-rate loops or on targets with usable floating point; probability-delta thresholds are much cheaper when directed log divergence is unnecessary. Keep SPECIALIZED and isolated.
