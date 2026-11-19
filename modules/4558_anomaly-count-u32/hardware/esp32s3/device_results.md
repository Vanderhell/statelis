# ESP32-S3 device result: rm_anomaly_count_u32

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz.

## Device checks

Compiled/flashed and passed three runs of 7,053 direct cases each (21,159 total): exhaustive count states 0..1023 with both event values, saturation endpoints, null-pointer failure preservation, and 5,000 seeded full-width states/events per run. All matched the independent saturating Python transition oracle. A further one-million-step stateful sequence ran entirely on-device, using a deterministic LCG to generate event flags; starting at UINT32_MAX-50,000 it reached and retained UINT32_MAX exactly as the host model predicted.

Direct-call timing: mean 32.170 cycles, observed max 4,302 cycles at 240 MHz. Stateful sequence mean 21.585 cycles per update (timer surrounds only helper calls, so this includes no USB event transfer). Maxima are observations, not WCET bounds.

Firmware: 278,583 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). The first harness version streamed one million event bytes over USB and timed out during the link phase; it was replaced by the on-device deterministic LCG sequence so USB throughput cannot masquerade as algorithm runtime. Final one-million-step device test passed.

## Use

Saturating cumulative anomaly-event counter for caller-owned diagnostics or telemetry, with fixed 4-byte state and no allocation. This is a specialized counter/diagnostics primitive. For a single call site, an inline guarded increment is simpler; it does not provide windows, rates, weighting, atomicity, or concurrency protection.
