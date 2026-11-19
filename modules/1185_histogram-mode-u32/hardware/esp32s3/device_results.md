# ESP32-S3 validation: `rm_histogram_mode_u32`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness image: 280,171 bytes flash; 22,004 bytes globals.
- Harness invokes the production C function; verifier computes `max` and first matching index independently in Python.

## Results

Three reset-separated sessions each checked 20,000 vectors (60,000 total); all matched the oracle. Cases included empty arrays, all-zero histograms, singleton `UINT32_MAX`, repeated maxima, 64-bin constant vectors, and seeded arbitrary full-width counts. Failure cases verified that the output sentinel remained unchanged.

| Session | Valid modes | Empty/all-zero | Mean cycles/call | Valid mean | Maximum |
|---|---:|---:|---:|---:|---:|
| 1 | 19,887 | 113 | 397.58 | 399.52 | 2,292 |
| 2 | 19,889 | 111 | 394.34 | 396.21 | 2,281 |
| 3 | 19,907 | 93 | 392.24 | 393.80 | 2,269 |
| Total | 59,683 | 317 | 394.72 | 396.51 cycles (1.652 us) | 2,292 |

Observed calls are bounded by the tested maximum only; this is not a WCET claim. The operation is stateless, so a cumulative long-run test does not apply.

## Embedded use and cost

Useful when firmware already maintains histograms for ADC levels, categorical sensor values, or symbol diagnostics and needs deterministic first-mode semantics. The API costs a one-pass scan; a local loop is preferable for a single caller with bespoke tie/empty handling. Host GCC `-Os` reports 180-byte text and 16-byte stack; 10M host queries took 0.063 s through API versus 0.043 s for inline argmax. Sanitizers unavailable in the installed host toolchain.
