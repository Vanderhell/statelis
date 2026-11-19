# ESP32-S3 device result: `rm_weighted_slot_u32`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 311,384 bytes; flashed `.bin` was 311,536 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Includes harness/runtime, not isolated primitive footprint.

## On-device validation

Serial result: `RMDEVICE|rm_weighted_slot_u32|PASS|known=7|exhaustive=6015|random=100000|invalid=98499|checksum=3234480027|api_cycles_x100=71756|api_min_x100=71747|api_max_x100=71760|scan_cycles_x100=33991|scan_min_x100=33987|scan_max_x100=33997|cpu_mhz=240|sink=0`.

- 6,015 exhaustive ticket selections covered every nonzero weight vector of length 1–6 with entries 0, 1, or 2, including all-zero vectors and every valid ticket; selected indices matched an independent cumulative-ticket oracle.
- 100,000 deterministic arrays (length 0–64) were differentially checked. 98,499 were rejected due to zero/invalid tickets, zero totals, or uint32 total overflow. Rejections preserved the output sentinel, including arrays that overflowed after a prefix already contained the ticket.
- Fixed cases cover zero weights, zero total, total overflow, `UINT32_MAX` total/ticket endpoint, out-of-range ticket, empty array, null pointers.

## Timing and embedded assessment

Ten batches of 10,000 selections from a stable 32-entry table (total weight 64) measured **717.56 cycles/call** for the validating API and **339.91 cycles/call** for a direct scan over the prevalidated table, about 2.1x faster. The helper is useful at dynamic/untrusted configuration boundaries; validate once and use a local scan or cumulative table for stable repeated selection. Runtime is O(n), proportional to weight count.

## Harness

`esp32s3.ino` uses deterministic seed `0x524D0178`, widened cumulative reference, exhaustive ticket expansion, random invalid arrays, and checked-versus-prevalidated timing.