# ESP32-S3 results: isolated `rm_cross_entropy_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated candidate compiled with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Build, upload, flash verification, and execution passed.
- Harness image: 280,527 bytes flash; globals: 22,516 bytes, including transport and caller-owned arrays for 64 target and model bins.

## Differential campaign

Three reset sessions each evaluated 10,000 valid pairs of normalized target/model distributions with 1..64 bins. Vectors include pure, uniform, equal, zero-target, and support-mismatch cases plus seeded arbitrary partitions. An independent Python 70-digit Decimal oracle computes `-sum(p_i log2(q_i))`, skipping zero target weights and identifying positive target weight over zero model weight as infinite. Finite outputs matched within one raw UQ16.16 LSB; singular cases failed without mutating output. All 30,000 device vectors passed. Host differential separately exhausts all 65,537 one-hot target/model binary probabilities and checks 20,000 seeded vectors.

| Reset run | Vectors | Mean cycles/vector | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 10,000 | 18,012.13 | 75.051 us | 42,159 |
| 2 | 10,000 | 17,711.97 | 73.800 us | 42,867 |
| 3 | 10,000 | 17,962.66 | 74.844 us | 41,722 |
| Total | 30,000 | 17,895.59 | 74.565 us | 42,867 |

The maximum is not a WCET bound and may include interrupts. No long-run drift test applies to the stateless function. Runtime depends on positive target bins and per-call log iterations; the high average includes random distributions averaging roughly 32 categories.

## Compiler, footprint, and benchmark

Strict GCC tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa compile/upload passed. GCC host `-Os` object text is 496 bytes and host stack report is 72 bytes, not Xtensa stack usage. Host GCC `-O2` measured 100,000 eight-bin calls in 0.047 s versus 0.008 s for double/log2. Target calls are materially expensive: about 75 us/vector for this mixed-bin test set.

## Embedded fit and disposition

Useful for low-rate soft-label training loss or probability-model diagnostics on embedded classifiers when normalized distributions already exist and floating-point logs are unavailable or forbidden. Not useful for high-rate paths, large alphabets beyond 64 bins, or FPU targets without a target-specific reason. A one-hot target reduces the problem to surprisal of the selected model probability; probability/count inputs also require normalization cost not measured here. Keep SPECIALIZED and isolated.
