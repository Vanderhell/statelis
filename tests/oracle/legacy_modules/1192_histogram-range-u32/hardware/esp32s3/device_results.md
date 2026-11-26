# ESP32-S3 validation: `rm_histogram_range_u32`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness image: 280,187 bytes flash; 23,540 bytes globals (includes 256-bin I/O buffers).
- Python oracle independently computes the distance from first to last occupied bin.

## Results

Three reset-separated sessions each checked 20,000 vectors (60,000 total), lengths 0–256. Every output and failure sentinel matched. Cases included no bins, zero-only support, singleton support, both-endpoint support, sparse support, interior zeros, and full-width U32 frequencies.

| Session | Occupied | Empty/all-zero | Mean cycles/call | Occupied mean | Maximum |
|---|---:|---:|---:|---:|---:|
| 1 | 19,858 | 142 | 1,451.43 | 1,461.16 | 6,199 |
| 2 | 19,852 | 148 | 1,466.34 | 1,476.45 | 5,209 |
| 3 | 19,847 | 153 | 1,454.42 | 1,464.81 | 6,210 |
| Total | 59,557 | 443 | 1,457.40 | 1,467.47 cycles (6.114 us) | 6,210 |

This is observed timing, not a worst-case execution-time guarantee. The function is stateless, so cumulative long-run testing does not apply.

## Embedded use and cost

Useful only where histogram indices map to a uniform sensor/ADC/telemetry axis and firmware needs the occupied support span. For a one-off call, a local first/last nonzero scan is just as clear and avoids the specialized API; irregularly calibrated bins need a caller-owned mapping. The public API is not the selected disposition; this remains SPECIALIZED. Sanitizer runtimes were unavailable in the host environment.

