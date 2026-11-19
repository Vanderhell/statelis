# ESP32-S3 validation: `rm_circular_weighted_mean_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; streamed phase/weight arrays to the isolated candidate C implementation.
- Harness footprint: 281,887 bytes flash; 21,668 bytes globals.
- Python Decimal oracle independently computes weighted trigonometric vectors, expected phase and resultant. It compares each valid result using the candidate contract tolerances and checks status plus unchanged output on rejection.

## Results

| Board run | Cases | Accepted | Rejected | Mean cycles/case | Mean time/case | Maximum observed |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 268 | 261 | 7 | 59,032.9 | 245.970 us | 115,284 cycles |
| 2 | 268 | 261 | 7 | 59,027.0 | 245.946 us | 115,759 cycles |
| 3 | 268 | 261 | 7 | 58,987.7 | 245.782 us | 115,758 cycles |

All 804 calls returned the expected status and preserved the sentinel output on all seven failures (zero weights, balanced ambiguous vectors, invalid count, or invalid threshold). Phase was compared on all 783 valid results; maximum circular phase error was 16 Q0.32 codes and maximum resultant error was 7 Q1.31 codes, well inside the 1,000/5,000-code limits. Longest observed call was 115,759 cycles (482.3 us), on a maximum-length input. Timing is observed latency, not WCET.

## Embedded use and cost

Useful for fusing a small number of weighted headings or phases when the caller needs both a mean direction and an ambiguity measure. On the 240 MHz ESP32-S3, typical tested calls averaged about 246 us, with a 32-item call near 0.48 ms. The 31-step CORDIC per input makes this unsuitable for a tight ISR or fast control loop; use it at a low update rate, reduce input count, or choose a target with faster integer arithmetic. Caller arrays have fixed bounds and no heap is used. The returned resultant lets firmware reject diffuse or ambiguous phase sets.

## Verification

GCC strict C99/analyzer properties, six Decimal model tests, 4,102 host Decimal differential cases, Clang-CL `/W4 /WX`, Arduino/Xtensa build/upload, and all 783 device-valid Decimal comparisons passed. ASan/UBSan are unavailable in the MinGW toolchain, as recorded in the candidate result.
