# Glossary

Terms and abbreviations used throughout these notes.

| Term | Meaning |
| --- | --- |
| **dsPIC33EP512MU810** | The Microchip 16-bit DSP microcontroller the PX3 is built on. 512 KB flash, no FPU. |
| **Application** | The main PX3 firmware (01.48) at program address `0x210`–`0x2CDA8`. Distinct from the boot loader. |
| **Boot loader** | A separate v01.17 program at `0x7FC000` that receives and flashes new firmware. Has its own command set and flash routines. |
| **RTSP** | Run-Time Self-Programming — the dsPIC mechanism for a program to rewrite its own flash (`tblwt` latches + NVMKEY unlock + NVMCON WR). |
| **NVMKEY / NVMCON** | Flash controller registers (`0x072E` / `0x0728`). The `0x55`/`0xAA` write to NVMKEY unlocks a flash write; setting WR in NVMCON commits it. |
| **PSV** | Program Space Visibility — a window that maps a page of program flash into the data address space, so constant tables are read at data addresses (e.g. `0xC598`). |
| **DCI** | Data Converter Interface — the dsPIC peripheral (an audio-codec/I²S-style port) used to read the KX3's I/Q samples. |
| **I/Q** | In-phase and Quadrature — the two-channel (complex) representation of the received signal the PX3 transforms into a spectrum. |
| **OSB** | Opposite-SideBand nulling — a per-band amplitude+phase correction applied to the I/Q to suppress the image sideband (`OSB Ampl` / `OSB Phaz` menu items; coefficients at `0x5384`). |
| **Q15 / Q31** | Fixed-point number formats: a signed fraction with 15 (or 31) bits after the binary point. Used in the DSP inner loops alongside software float. |
| **Twiddle factors** | The sine/cosine constants an FFT multiplies by. The PX3 has **no** twiddle table — they're computed on the fly. |
| **RBW** | Resolution BandWidth — the frequency width of one spectrum bin. The manual specifies span / 450, 8 Hz minimum. |
| **MSD** | Mass-Storage Device — a USB memory stick. The MSD menu covers config save/restore, screen capture, and macro export/import. |
| **Tech mode** | The firmware's name for the hidden service mode, unlocked by holding a front-panel switch at power-on (sets flag `0x5564 = 0x63`). |
| **`#` command** | A PX3-local serial command (prefixed `#`), handled by the dispatcher at `0x1467E`. Non-`#` commands pass through to the KX3. |
| **`#ER` / `#EW` / `#EXR` / `#EXW`** | Internal serial commands that read/write the config EEPROM by raw address (`#EX…` reach past 64 KB via the block-select bit). |
| **Additive checksum** | The boot loader's integrity check: a 32-bit sum of the program words over `0x0`–`0x557FE`. Not a CRC and not a signature. |
| **Ghidra** | The reverse-engineering suite used here (with its dsPIC33E processor module) to disassemble and decompile the firmware. |
| **PSV descriptor table** | The parameter table (at `0x2A2CC` / `0x2A4E6`) that pairs each stored setting's type with its RAM pointer; the EEPROM mirrors this block. |

---

*[Back to README](README.md)*
