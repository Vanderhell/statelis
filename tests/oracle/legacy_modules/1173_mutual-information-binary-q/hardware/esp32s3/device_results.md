# ESP32-S3 results: isolated `rm_mutual_information_binary_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated candidate source compiled using Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Build, upload, flash verification, and run passed.
- Harness image: 280,347 bytes flash; globals: 21,516 bytes, including Arduino runtime and USB transport.

## Differential campaign

Three reset sessions each evaluated 20,000 normalized joint tables `[P00,P01,P10,P11]`, including independence, perfect correlation/anticorrelation, constant variables, zero-mass cells, and seeded arbitrary partitions. The independent Python Decimal70 oracle computes `H(X)+H(Y)-H(X,Y)` and checks transforms under exchanging variables and binary relabeling. All 60,000 outputs matched within one raw UQ16.16 LSB; range remained `[0,65536]`.

| Reset run | Tables | Mean cycles/table | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 4,523.99 | 18.850 us | 10,581 |
| 2 | 20,000 | 4,537.45 | 18.906 us | 10,556 |
| 3 | 20,000 | 4,508.95 | 18.787 us | 10,577 |
| Total | 60,000 | 4,523.46 | 18.848 us | 10,581 |

The maximum is not a WCET guarantee and may include interrupts. The primitive is stateless; long-run drift testing is inapplicable.

## Compiler, footprint, and cost

Strict GCC tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa build/upload passed. GCC host `-Os` object text is 552 bytes; stack reports are 96 bytes for the API and 48 bytes for its entropy helper, not Xtensa stack usage. Host GCC `-O2` measured 1 million calls in 0.473 s versus 0.052 s for double/log2. MCU mean is about 18.85 us per table.

## Embedded fit and disposition

Useful for infrequent dependence checks between two binary sensor flags, classifier outputs, or channel variables when the full probability table already exists and logarithmic statistical association matters. Not useful per sample in high-rate loops; a boolean co-occurrence/correlation count is cheaper when only a narrow association decision is needed, and floating point is usually better on FPU targets. Keep SPECIALIZED and isolated.
