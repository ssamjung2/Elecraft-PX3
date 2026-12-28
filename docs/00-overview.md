# 0. Overview & architecture

> Part of the [PX3 technical analysis](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. Confidence varies by section — each doc's *Method and open questions* is the ledger.

The PX3 is a panadapter and companion display for the Elecraft KX3. It takes the
KX3's quadrature (I/Q) receive audio, computes a spectrum, and draws it — plus a
waterfall, cursors, decoded text, and a menu system — on a 480×272 colour LCD. It
also hosts a USB keyboard and memory stick. One microcontroller does all of it.

## The processor

Everything runs on a single Microchip **dsPIC33EP512MU810** (named on the Owner's
Manual block diagram, page 45): a 16-bit DSP-oriented MCU with 512 KB program flash
and no floating-point unit. Three consequences show up all over the firmware:

- **DSP in software.** The spectrum transform and the dB conversion run in the XC16
  **software floating-point** library (`0x1EB42` push, `0x1FB96` multiply, `0x1E560`/`0x1E6EC` add-sub) — there is no FPU. Some inner loops mix in fixed-point (`mul.su`/`mul.uu`) integer math.
- **24-bit instructions, PSV data.** Program memory is addressed in 24-bit words; constant tables are reached through the **Program Space Visibility (PSV)** window, which is why some tables appear at data addresses like `0xC598`.
- **Self-programming (RTSP).** The chip rewrites its own flash via `tblwt` + the NVMKEY unlock sequence — the mechanism the boot loader uses to accept new firmware.

## System architecture

```mermaid
flowchart LR
    KX3["KX3 transceiver"]
    PC["Computer (CAT / updates)"]
    KBD["USB keyboard /<br/>memory stick"]

    KX3 -->|I/Q RX audio| CODEC["Audio codec"]
    KX3 <-->|serial: freq, text, control| UK["UART (KX3 port)"]
    PC <-->|serial| UP["UART (PC port)<br/>+ firmware download"]

    subgraph dsPIC["dsPIC33EP512MU810"]
        UP
        UK
        DCI["DCI"]
        I2C["I2C1"]
        SPI["SPI1 / SPI2"]
        GPIO["GPIO ports"]
    end

    CODEC -->|I/Q samples| DCI
    I2C <-->|config| EE[("Config EEPROM<br/>I2C addr 0x50")]
    SPI --- LCD["480×272 colour LCD"]
    GPIO --- LCD
    GPIO --- SW["Front-panel switches"]
    SPI --- USBH["External USB host<br/>controller"]
    USBH --- KBD
```

The exact split of SPI1 vs SPI2 (LCD controller vs the USB host path) is not pinned
down from firmware alone; both buses are in use. The USB side is notable: **the
dsPIC's own USB module is completely unused** (no `0x05xx` register accesses), so an
external host controller runs the USB port and its FAT filesystem, talking to the
dsPIC over a serial bus. See [USB, keyboard & text](06-usb-keyboard-and-text.md).

## Peripheral map

| Interface | Registers | Role |
| --- | --- | --- |
| UART1, UART2 | `0x0220`, `0x0230` | The two RS232 ports — PC and KX3. UART2 carries the firmware download. |
| DCI | `0x0280`+ | I/Q sample input from the audio codec. |
| I2C1 | `0x0200`–`0x0202` | Config EEPROM (device `0x50`). |
| SPI1, SPI2 | `0x0240`+, `0x0260`+ | LCD controller and the external-USB/option path. |
| GPIO | `0x0E12`, `0x0E50`–`0x0E66` | Front-panel switches (PORTC) and LCD control lines. |
| USB OTG | `0x05xx` | **Unused** — USB is handled externally. |
| NVM | `0x0728` (NVMCON), `0x072E` (NVMKEY) | Flash self-programming for updates. |
| RTC | — (none) | **No hardware real-time clock.** The dsPIC RTCC peripheral is unused and no external RTC chip was found; a *software* calendar clock is kept in firmware (fields at RAM `0x564C–0x5656`, FAT-packed at `0x7008/0x700A`), ticked off a general-purpose timer and used for file timestamps. It is EEPROM-backed, so it **persists across power-off** but drifts behind real time by the off-duration (nothing ticks while powered down). |

## Hardware building blocks (firmware-derived)

There is no public PX3 schematic, so — unlike the [KX3's schematic-confirmed IC
inventory](https://github.com/ssamjung2/Elecraft-KX3) — the components below are **inferred from what
the firmware demonstrably drives**. Each is backed by the register usage in the
[Peripheral map](#peripheral-map) above; this is the same information viewed as "parts on the board"
rather than "registers inside the dsPIC."

| Component | Evidence in firmware | Role |
| --- | --- | --- |
| **dsPIC33EP512MU810** | the whole image; upper flash region `rom:0x7FC000–0x7FFFFF` seen as a separate aux/config block | the single control + DSP processor (no co-processor exists) |
| **Serial config EEPROM** (I²C `0x50`) | I2C1 driver; every stored setting maps here (see [stored settings](04-stored-settings.md)) | all persistent settings + the software clock backing store |
| **Audio codec** (on the DCI bus) | DCI register block `0x0280`+ fed with I/Q samples | digitises the KX3's I/Q RX audio into the sample stream the FFT consumes (exact codec part not named in firmware) |
| **480×272 colour LCD + controller** | SPI + GPIO control lines (`0x0E12`, `0x0E50`–`0x0E66`) | the panadapter/waterfall display |
| **External USB-host interface** | reached over a serial/SPI bus — the dsPIC's *own* USB module is unused (no `0x05xx` accesses) | hosts the USB keyboard (see [USB, keyboard & text](06-usb-keyboard-and-text.md)) |
| **(no RTC chip)** | dsPIC RTCC unused; no external RTC found | timekeeping is a software calendar clock, EEPROM-backed (drifts while powered off) |

So at the board level the PX3 is deliberately spare: one dsPIC doing both control and spectrum DSP, a
codec in front of it for the I/Q, an LCD behind it, an I²C EEPROM for state, and an outboard USB-host
part for the keyboard. Compare the KX3, which splits control and DSP across two processors — the PX3
folds both into the single dsPIC.

## Flash memory map

Program flash, as it appears in the 01.48 image. The additive update checksum
covers `0x0`–`0x557FE`.

| Region (program addr) | Size (span · words) | Contents |
| --- | --- | --- |
| `0x000000`–`0x000210` | `0x210` · 264 words | Vectors; reset vector → application at `0x210`. |
| `0x000210`–`0x02CDA8` | `0x2CB98` · ~91.6 Kwords | **Application** code (01.48). |
| `0x02CDA8`–~`0x04FFFF` | ~`0x23258` · ~72 Kwords | Largely erased (unused). |
| ~`0x050000`–`0x055800` | `0x5800` · ~11.3 Kwords | Application constant data / strings / tables. |
| `0x07FC000`+ | ≈ 32 KB image · ~10.9 Kwords | **Boot loader** v01.17 (separate program, own flash routines). |

Sizes are given as the program-address span (hex) and the equivalent count of 24-bit
instruction words. On this chip program memory advances **2 address units per
instruction word**, and each word stores **3 bytes**, so raw flash used ≈ words × 3
(e.g. the application is ~91.6 Kwords ≈ 268 KB). The update checksum range
`0x0`–`0x557FE` is ~175 Kwords — the full application flash. The ~72 Kwords of erased
space is unused (erased) flash.

Configuration and user data (menu settings, calibration, 50 messages, 50 macros)
live off-chip in the I2C EEPROM, not in program flash — see
[Stored settings](04-stored-settings.md).

## The PX3 ↔ KX3 division of labour

A recurring theme: the PX3 is a **display and control surface**, and the KX3 does the
radio work. The KX3 demodulates CW/RTTY/PSK and sends decoded *text* to the PX3; the
PX3 displays it and sends keyboard text back for transmit. The computer's CAT traffic
passes transparently through the PX3 to the KX3. Knowing which box owns a feature
saves a lot of fruitless searching in the PX3 image.

---

*Next: [Command & menu map →](01-command-and-menu-map.md) · [Back to README](../README.md)*

> See also: [Shared Elecraft heritage](https://github.com/ssamjung2/Elecraft-KX3/blob/main/docs/07-elecraft-heritage.md) — the design and protocol lineage the PX3 shares with the KX3.
