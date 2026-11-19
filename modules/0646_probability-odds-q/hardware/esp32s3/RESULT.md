# ESP32-S3 validation: rm_probability_odds_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Converts Q16.16 probability `p/65536` to odds `p/(65536-p)`, returned as Q16.16 with nearest-even rounding. The input must be below certainty (`p<=65535`); certainty has infinite odds and is rejected. Category: fixed-point probability conversion. The function is stateless, constant-time, heap-free, and preserves output for null or unsupported input.

## Device validation

- Exhaustively tested every one of the 65,536 valid input values against an independent binary-search oracle over the exact ratio. The oracle obtains the rounded integer by comparing candidate products to the numerator, without using the implementation's division for the quotient: PASS.
- Verified monotonic output and the exact maximum `odds(65535)=0xFFFF0000`; rejected `p=65536`, `UINT32_MAX`, and null output with failure preservation: PASS.
- Exact halfway rounding ties are unreachable in this domain: a tie would require `2*p*2^16=(2k+1)*(65536-p)`. The left side contains at least 17 factors of two, while the nonzero denominator is at most `2^16`; any integer quotient after division is even, not odd. Nearest-even remains the specified rule.
- Device suite elapsed: 275,172 microseconds.
- Strict host GCC C11 smoke test and candidate Python suite passed. Candidate research also records GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

The ESP32-S3 cycle-counter sample measured 217.42 cycles per call at `p=63421` and 208.93 cycles near certainty at `p=65535` (about 0.906 and 0.871 microseconds at 240 MHz). Xtensa object size was 111 bytes of text, zero data, and zero BSS. Candidate research reports an 8-byte stack frame. Full test firmware used 310,272 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; these include harness/runtime. The candidate allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header includes C++ linkage guards for Arduino. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for converting bounded probability estimates to odds in Bayesian evidence, diagnostics, or risk displays when Q16.16 determinism is required and certainty is excluded. The maximum finite odds remain representable in `uint32_t`.

Not useful at probability 1, where odds are infinite, or when the application needs logarithmic odds rather than raw odds. A generic fixed-point divide may be composed if its rounding and range contract match. Floating point is preferable if the MCU has an FPU and the application uses a broader probability model.

## Artifacts

`esp32s3.ino` contains the full-domain binary-search oracle, monotonicity and endpoint checks, invalid cases, and timing at middle and near-one inputs. `verify_device.py` confirms case counts and zero failures. `tests/host_smoke.c` checks zero and maximum odds; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original research disposition.
