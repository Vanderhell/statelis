# ESP32-S3 validation: `rm_distance_histogram_l1_u32`

## Result

PASS on RoundMath ESP32-S3 dongle v0.2, 240 MHz, COM36 (USB-Serial/JTAG). Firmware marker:

```text
RMDEVICE|DONE|checks=252923|single_bin_pairs=65536|binary_sequences=87381|invalid_pointer_cases=4|random_histograms=100000|oracle_rows=512
```

The verifier matched all 512 streamed complete histograms against Python's arbitrary-precision sum of absolute bin differences.

## Coverage

- All 65,536 ordered pairs of single-bin values 0..255.
- 87,381 vector pairs for lengths 0..8 over `{0,1}`.
- Explicit 128-bin maximum-difference and equal-maximum vectors.
- Four null/zero-length and invalid-output contract cases.
- 100,000 seeded random histograms, lengths 0..128, full-width uint32 bin values, compared on-device with an independently accumulated uint64 reference.
- 512 deterministic full-u32 histograms, lengths 0..128, streamed as fixed-width hex bins and checked by the Python arbitrary-precision oracle.
- Five timing runs, each 100,000 calls over 64-bin varied-offset buffers.
- Python oracle tests (2 passed), strict GCC C11 candidate harness, ctypes differential (69,905 exhaustive vector pairs +100,000 seeded vectors), and strict GCC production regression all passed.

The firmware count is 65,536 + 87,381 + 2 explicit + 4 invalid + 100,000 = 252,923. Streaming oracle cases are counted separately.

## Build and measurements

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The exact candidate source/header copied from `implementation/` were compiled and uploaded to COM36; esptool verified the image. Arduino reported 311,452 bytes flash and 27,312 bytes global/static RAM for the whole test image, including 128-bin input buffers and hex-output buffers.

Measured `cycles/call avg=1328.37 min=1328.35 max=1328.38` (about 5.535 us average at 240 MHz), for 64 bins. Input values were prepared before timing; the timed loop varies the 64-bin buffer offsets, calls the API and updates a volatile checksum. It is not a pure function-only latency. Stack watermark was not measured.

ESP32-S3 uses 32-bit `size_t`, so `bin_count > UINT64_MAX/UINT32_MAX` is unreachable and the candidate's overflow fallback cannot be executed on this device. This platform limitation is explicitly separated from the tested normal path.

## Reproduction

Compile the sketch with the FQBN above, upload to COM36, then run:

```powershell
python research/batch_1001_2000/1936_rm_distance_histogram_l1_u32/embedded/esp32s3/verify_device.py
```

The verifier resets the target, checks every `H1` row against Python big integers, requires at least 512 matched records and the firmware `DONE` marker, and prints timing/count data. Seed: `0x1936C0DE`.
