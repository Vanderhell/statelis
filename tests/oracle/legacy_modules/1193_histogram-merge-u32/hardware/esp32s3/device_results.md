# ESP32-S3 validation: `rm_histogram_merge_u32`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness footprint: 280,315 bytes flash; 22,772 bytes globals.
- Harness calls production `rm_histogram_merge_u32`; verifier uses arbitrary-precision Python sums.

## Results

Three reset-separated sessions each checked 20,000 vectors (60,000 total), with lengths 0–64. All outputs matched; every overflow preserved every output sentinel. Fixed cases exercise exact `UINT32_MAX`, overflow at the first/late bin, zero-length merge, and 64 valid bins. The seeded full-width inputs overflow frequently, so success and failure cases are distinguished.

| Session | Success | Overflow | Mean all calls | Mean successful | Maximum |
|---|---:|---:|---:|---:|---:|
| 1 | 910 | 19,090 | 73.59 cycles | 107.70 | 3,732 |
| 2 | 938 | 19,062 | 73.94 cycles | 104.56 | 3,711 |
| 3 | 889 | 19,111 | 73.81 cycles | 105.84 | 3,863 |
| Total | 2,737 | 57,263 | 73.78 cycles | 106.02 cycles (0.442 us) | 3,863 |

An earlier initial 60,000-vector run also passed and observed a 4,329-cycle maximum. Reporting the larger maximum across both runs is conservative for observed data; neither is a WCET guarantee. The call is stateless, so cumulative long-run testing does not apply.

## Embedded use and cost

Useful for merging time-window, sensor, or communication histograms while preventing silent count wrap and ensuring no partially updated output on failure. Two passes guarantee atomic overflow handling and cost more than a local unchecked loop; the host 10M-call timing (84 ticks checked versus 18 unchecked) was timer-noisy and is not a device comparison. The caller must use disjoint output storage or exact alias with one whole input; partial overlap remains invalid. Sanitizer runtimes unavailable.

