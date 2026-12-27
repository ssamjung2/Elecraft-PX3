# 8. Memory map

> Part of the [PX3 firmware reverse-engineering notes](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. Addresses are consolidated from the other write-ups; confidence varies and is noted per entry.

This is the consolidated map of the PX3's three address spaces — **program flash**, **data
RAM**, and the external **config EEPROM** — annotated with the routines and variables
traced across the rest of these notes. It's a reference/index: each entry links back to
the write-up that establishes it.

The PX3 runs on a **dsPIC33EP512MU810** (24-bit instruction words, Harvard — separate
program and data spaces). Program addresses below are the PC/word addresses as Ghidra and
the disassembly show them.

## At a glance

```mermaid
flowchart TB
    subgraph PF["PROGRAM FLASH (dsPIC33EP512MU810)"]
        direction TB
        V["0x000000–0x000210<br/>Vectors (reset → app 0x210)"]
        APP["0x000210–0x02CDA8<br/>Application code (01.48)"]
        FREE["0x02CDA8–~0x04FFFF<br/>Erased — free space for mods (~72 Kwords)"]
        CONST["~0x050000–0x055800<br/>Constant data / strings / tables"]
        BL["0x07FC000+<br/>Boot loader v01.17 (separate)"]
        V --> APP --> FREE --> CONST --> BL
    end
    subgraph RAM["DATA RAM"]
        direction TB
        SFR["SFRs: DCI 0x0280/0x0290-96, Timer 0x0114/0x0116,<br/>knob 0x01CC, NVM 0x0728/0x072E, PORTC 0x0E12"]
        IQ["0x2000  I/Q sample buffer (idx 0x549A)"]
        CMD["0x405C  serial command buffer (; | ! @)"]
        PARM["~0x4E92–0x55C8  parameter block (EEPROM-mirrored)"]
        CLK["0x564C–0x5656 clock fields · 0x7008/0x700A FAT clock"]
        WRK["0x75xx  display / working copies"]
        SFR --> IQ --> CMD --> PARM --> CLK --> WRK
    end
    subgraph EE["CONFIG EEPROM (I²C 0x50)"]
        direction TB
        MIR["~1 KB mirror of the parameter block<br/>(described by tables 0x2A2CC + 0x2A4E6)"]
    end
    APP -. "checksum 0x0–0x557FE" .- APP
    PARM <-. "save / restore" .-> MIR
```

## Program flash

Byte-for-byte region sizes are in the [overview](00-overview.md#flash-memory-map); this
table adds the **routines** that live in each region.

| Region (program addr) | What's there |
| --- | --- |
| `0x000000`–`0x000210` | Interrupt/reset vectors. Reset jumps to the application at `0x210`. |
| `0x000210`–`0x02CDA8` | **Application.** Key routines below. |
| `0x02CDA8`–~`0x04FFFF` | Erased — the free space a mod would use (see the [modding guide](07-modding-guide.md)). |
| ~`0x050000`–`0x055800` | Constant data, strings, and tables (in the firmware's `low16` image the file offset equals the program address, which is how the strings were located). |
| `0x07FC000`+ | **Boot loader v01.17** — separate program with its own flash routines; see [boot loader & update](05-boot-loader-and-update.md). |

The additive update **checksum covers `0x0`–`0x557FE`** (the whole application region).

### Key application routines

| Address | Routine | Write-up |
| --- | --- | --- |
| `0x1467E` | `#`-command dispatcher (also references band/NB state) | [Command & menu map](01-command-and-menu-map.md) |
| `0x1728E` | Spectrum-frame **and** serial-command routine — clears the buffer (`0x170B4`), runs the inline FFT, calls mag→dB | [Spectrum processing](02-spectrum-processing.md) |
| `0x187D2` → `0x180D4` | Magnitude → dB conversion | [Spectrum processing](02-spectrum-processing.md) |
| `0x273A6` / `0x27510` | Per-frame processing; runs OSB I/Q null (`0x26CD6`) **before** the transform | [Spectrum](02-spectrum-processing.md) · [Stored settings](04-stored-settings.md) |
| `0x161E8` | LCD render (480×272) | [Spectrum processing](02-spectrum-processing.md) |
| `0x2A640` | DCI (I/Q codec) interrupt handler — fills the sample buffer | [Spectrum processing](02-spectrum-processing.md) |
| `0x119CC` / `0x19F48` / `0x2CBF6` | Clock: Set-Clock handler / set-commit (fields→FAT) / tick-rollover | [USB, keyboard & text](06-usb-keyboard-and-text.md) |
| `0x234EE` / `0x2353C` / `0x23618` | EEPROM write / read / paging | [Stored settings](04-stored-settings.md) |
| `0x23A96` / `0x23B92` | `#ER` / `#EW` raw EEPROM commands | [Stored settings](04-stored-settings.md) |
| `0x2223E` / `0x22F3C` / `0x225D6` | Config restore / load-settings / defaults | [Stored settings](04-stored-settings.md) |
| `0x28335` / `0x12E54` | Menu descriptor table (48 entries) / menu counter | [Command & menu map](01-command-and-menu-map.md) · [Service mode](03-service-mode.md) |
| `0x2A2CC` (268) + `0x2A4E6` (78) | Parameter descriptor tables (type + RAM pointer per entry) | [Stored settings](04-stored-settings.md) |
| `0x2CD2A` / `0x2C220` | Boot-load entry (`#LDM`) / Boot fix | [Boot loader & update](05-boot-loader-and-update.md) |

## Data RAM

Harvard data space. SFRs sit low; the rest is the firmware's own state. The **parameter
block** (roughly `0x4E92`–`0x55C8`, plus a few arrays elsewhere) is the part mirrored to
the EEPROM.

| Address(es) | Meaning | Confidence |
| --- | --- | --- |
| `0x0114` / `0x0116` | General-purpose timer (Timer2/3 block) — the timebase the clock and the menu debounce read | High |
| `0x01CC` | Knob/encoder delta (menu value adjust) | High |
| `0x0280`, `0x0290`–`0x0296` | DCI codec control / I/Q receive registers | High |
| `0x0728` / `0x072E` | NVMCON / NVMKEY (flash self-programming) | High |
| `0x0E12` | PORTC — front-panel switches | High |
| `0x2000` | I/Q sample buffer (8 bytes/sample; fill index `0x549A`) | High |
| `0x405C` | Serial command buffer — parsed for `;` `\|` `!` `@` | High |
| `0x4EBE` | Current band index (used to index per-band arrays) | High |
| `0x5230` / `0x5234` | Current / reference frequency (32-bit) | Medium |
| `0x5312` | Eight 10-byte per-band gain/calibration structs | High |
| `0x5384` | 24 × 4-byte per-band OSB (opposite-sideband I/Q-null) coefficients | High |
| `0x53E8` | Per-band gain coefficients | Medium |
| `0x524E` | Cursor display on/off | High |
| `0x5300` | Waterfall-markers on/off | High |
| `0x5454` | Calibrator on/off → switches a hardware control bit via `0x2BA0C` | High |
| `0x548E` / `0x5562` | Generic menu-edit accumulator / current menu field (screen) ID | High |
| `0x54CA` / `0x54CE` | Marker A frequency (Marker B is the adjacent pair) | High |
| `0x5566` | Per-band noise-blanker enable array (indexed by `0x4EBE`) | High |
| `0x564C`–`0x5656` | Clock fields: year, month, day, hour, minute, second | High |
| `0x7008` / `0x700A` / `0x7012` | FAT/DOS-packed clock: date / time / fine — used for file timestamps | High |
| `0x75xx` | Display / working copies (e.g. `0x75D4` marker-A working, `0x75EA` redraw flag) | Medium |

## Config EEPROM (I²C device `0x50`)

An off-chip serial EEPROM holds a **mirror of the parameter block** — about 1 KB of
settings, calibration, and saved operating state. The layout is defined by the two
descriptor tables in flash (`0x2A2CC` + `0x2A4E6`), each entry pairing a type with a RAM
pointer; the EEPROM stores those values in the same order.

- **Access:** paging `0x23618`, write `0x234EE`, read `0x2353C`; raw serial access via
  `#ER`/`#EW`/`#EXR`/`#EXW`.
- **Known binding:** the six clock fields (`0x564C`–`0x5656`) live at EEPROM offsets
  **`0x322`–`0x32D`**, which is why the clock survives power-off.
- **Full decoded map:** every entry (offset, RAM pointer, type, size — 346 entries) is in
  [`reverse-engineering/eeprom_param_map.csv`](../reverse-engineering/eeprom_param_map.csv).

See [Stored settings](04-stored-settings.md) for the full treatment of the EEPROM stack.

## Caveats

This map is assembled from static analysis of the 01.48 image; nothing was run on
hardware. The program-flash regions and the routine addresses are firm; several RAM
labels (marked *Medium*) are inferred from how the handlers use them and would be worth a
bench check (read with `#EXR`, change one setting, read again, diff). The exact bounds of
the parameter block and the naming of individual EEPROM entries remain the largest open
item — see [Stored settings](04-stored-settings.md).

---

*Previous: [← Modding guide](07-modding-guide.md) · [Back to README](../README.md)*
