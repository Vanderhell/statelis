# ESP32-S3 validation: `rm_histogram_min_nonzero_u32`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness footprint: 280,167 bytes flash; 22,004 bytes globals.
- Harness invokes the isolated C experiment. Python independently filters positive values and calculates their minimum.

## Results

Three reset-separated sessions each checked 20,000 vectors (60,000 total); every output and failure sentinel matched. Vectors included lengths 0–64, all-zero data, zero interleaving, tied minima, `UINT32_MAX`, and deterministic full-width counts.

| Session | Positive result | Empty/all-zero | Mean cycles/call | Mean successful | Maximum |
|---|---:|---:|---:|---:|---:|
| 1 | 19,373 | 627 | 413.11 | 424.53 | 2,869 |
| 2 | 19,383 | 617 | 413.46 | 424.48 | 2,847 |
| 3 | 19,310 | 690 | 414.87 | 427.33 | 2,690 |
| Total | 58,066 | 1,934 | 413.81 | 425.44 cycles (1.773 us) | 2,869 |

Maximum is the highest observed sample, not a WCET bound. The primitive is stateless, so cumulative long-run testing does not apply.

## Embedded use and cost

This narrow scan can report the least positive occupancy in small fixed histograms used by telemetry or rare-event diagnostics. It is not attractive for a single call site where an inline loop is clearer, when the matching bin index is needed, or when repeated scans are expensive. Device and host object evidence are recorded in `../docs/result.md`; host static stack was reported as 16 bytes. Sanitizer libraries were unavailable.

