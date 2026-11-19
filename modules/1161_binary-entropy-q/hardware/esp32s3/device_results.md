# ESP32-S3 results: isolated `rm_binary_entropy_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated candidate C source compiled directly into the harness with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Compile, upload, flash verification, and execution passed.
- Harness image: 280,231 bytes flash; globals: 21,492 bytes, including Arduino runtime and USB transport.

## Exhaustive device campaign

Each of three reset sessions evaluated the entire UQ0.16 input domain `[0,65536]`. The independent host oracle uses 70-digit `Decimal` logarithms and nearest/ties-to-even rounding of the mathematical Shannon entropy `-p log2(p) -(1-p)log2(1-p)`. All 196,611 device outputs matched. Endpoints, near-endpoints, symmetry, monotonicity, and maximum entropy are included by exhaustive coverage. Maximum absolute output quantization error over the whole domain is `0.0000076282027552` bits, below half an output LSB.

| Reset run | Inputs | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 65,537 | 1,063.60 | 4.432 us | 4,850 |
| 2 | 65,537 | 1,067.32 | 4.447 us | 4,885 |
| 3 | 65,537 | 1,066.52 | 4.444 us | 4,666 |
| Total | 196,611 | 1,065.81 | 4.441 us | 4,885 |

The maximum is not a WCET guarantee and may include interrupt effects. The primitive is stateless, so long-run drift is inapplicable.

## Compiler and cost

Strict GCC exhaustive tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa Arduino compilation/upload passed. GCC host `-Os` object text is 376 bytes; host stack report is 64 bytes for the function plus 8 bytes for its helper, not Xtensa stack usage. Host GCC `-O2` measured 10 million calls in 1.318 s; a host double/log2 comparator took 0.240 s. Target timing must guide whether integer-only determinism justifies this cost.

## Embedded fit and disposition

This SPECIALIZED implementation is suited to infrequent binary-probability uncertainty or diagnostic calculations on MCUs where floating point is unavailable or forbidden and an approximately 4.44 us call with the documented stack budget is acceptable. It is poor for high-rate control or DSP loops; use FPU log2 when available and acceptable, or a validated LUT/polynomial when throughput matters. Callers with counts must first define how counts become a probability.
