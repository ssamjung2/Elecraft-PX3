# 7. Modding guide

> Part of the [PX3 firmware reverse-engineering notes](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. Nothing here has been flashed to a real PX3 — treat it as a researched plan, not a tested procedure, and keep a known-good image on hand.

This guide pulls the other write-ups together into one question: **how would you add
a feature to the PX3?** The short answer is that the firmware is unusually open — no
signature, a recoverable boot loader, and well-defined places to hook in.

## Why it's feasible

Three findings make modding practical rather than theoretical:

1. **No cryptographic signature** (see [boot loader](05-boot-loader-and-update.md)). The only check on a new image is a plain 32-bit **additive checksum** over `0x0`–`0x557FE`. It proves a clean transfer, not authorship — so a custom image with a correct checksum is accepted. There is no hash, cipher, or key anywhere in the loader or application.
2. **A recoverable boot loader.** The loader is a *separate* v01.17 program at `0x7FC000` with its own flash routines and serial download. A bad **application** flash is recovered by entering the loader (hold PWR >20 s at power-on, or `#LDM`) and re-flashing. You are unlikely to brick the unit — **unless you modify the loader itself**, which is the one thing to leave alone.
3. **Mapped hook points.** The command dispatcher, the menu table, and the EEPROM parameter store are all located and documented, so you don't have to find them yourself.

## The hook points

```mermaid
flowchart TD
    subgraph stock["Stock firmware (01.48)"]
        DISP["# command dispatcher (0x1467E)"]
        MENU["Menu table (0x28335)<br/>48 × 40-byte records"]
        PARM["EEPROM parameter table<br/>(0x2A2CC / 0x2A4E6)"]
        DISP2["Spectrum/display routine (0x1728E)"]
    end
    subgraph mod["Your mod"]
        NEW["New routine in free flash<br/>(above ~0x2CDA8)"]
    end
    DISP -.->|"add a new # command"| NEW
    MENU -.->|"add a 40-byte entry + handler"| NEW
    DISP2 -.->|"repoint a call site"| NEW
    NEW -.->|"persist a setting"| PARM
    NEW --> CK["Recompute additive checksum<br/>(0x0–0x557FE)"]
    CK --> FL["Flash via boot loader<br/>(PWR>20s or #LDM)"]
    FL --> RUN["Modded firmware runs"]
```

| Hook | Where | Good for |
| --- | --- | --- |
| New serial command | `#` dispatcher at `0x1467E` | A `#`-prefixed command that triggers your routine — the smallest, safest first mod. |
| New menu item | Menu table at `0x28335` (40-byte records, 39 standard + 9 tech) | A front-panel-accessible toggle or value. |
| Change existing behaviour | Repoint a call site (e.g. in the display routine `0x1728E`) to your routine, which does its work and then calls the original | Altering how something already drawn/handled behaves. |
| Persist a setting | EEPROM parameter table ([stored settings](04-stored-settings.md)) | Making a new option survive power-off. |

## The workflow

1. **Back up first.** Save a copy of the stock `px3m0148.hex`, and run `ConfgSave` (MSD menu) to back up your configuration to a USB stick.
2. **Write the new code** and place it in free program flash above the application (the region above ~`0x2CDA8` reads as erased). With no source, you're patching the binary: assemble/compile your routine to a fixed address and patch the chosen hook (a dispatcher entry, a menu record, or a call site) to reach it.
3. **Recompute the checksum.** After patching, recompute the 32-bit additive sum over `0x0`–`0x557FE` so the loader accepts the image. The algorithm is known (see the boot-loader doc); it's just a running `add`/`add-with-carry` over the program words.
4. **Flash via the loader.** Enter the boot loader (hold PWR >20 s, or `#LDM` from the running firmware) and send the image over the serial port (UART2). The loader runs `CHECKSUM TEST`; on a match it prints `FINISHED` and you run the new firmware.
5. **If it misbehaves**, re-enter the loader and flash the stock image back.

## Toolchain

- **Microchip XC16** (C30) for the dsPIC33EP512MU810 — to compile new C or assembly, linked at a fixed free-flash address.
- **Ghidra** (dsPIC33E processor) for finding and verifying hook points. The `reverse-engineering/scripts/` here reproduce the disassembly from the HEX image.
- A **serial terminal / flashing tool** that speaks the loader's simple ACK/NAK download — or Elecraft's own updater for the plumbing, with your image in place of the stock one.

## Worked sketch: a new `#` command

The lowest-risk first mod is a read-only `#` command, because it changes no stored
state and no on-air behaviour:

1. Assemble a small routine (format a value, send it out the serial port using the
   firmware's existing output helper) and place it in free flash.
2. Add its mnemonic to the command dispatcher's match set (`0x1467E`) and point the
   matched case at your routine's address.
3. Recompute the checksum; flash; test by sending your command from a terminal.

If that round-trips, you have a working toolchain and a safe template. From there, a
menu item (add a 40-byte record at `0x28335` plus a handler) and a persisted setting
(a new entry in the EEPROM parameter table) are the next rungs.

## Guard-rails

- **Never touch the boot loader** (`0x7FC000`) or run `Boot fix` on a modified loader — that's your recovery path.
- **Don't disturb the KX3 link protocol.** The PX3 depends on it; breaking it blinds the display.
- **Stay legal on the air.** The PX3 is receive-side, which keeps most mods low-risk, but anything that changes what the KX3 transmits is your responsibility under your licence and local rules.
- **Mind the checksum range.** New code must live inside `0x0`–`0x557FE` for the checksum (and the loader's view of "the application") to cover it.

## What's not pinned down

A few things a modder might want are still bench-work (see the individual docs): the
FFT radix/window (changing resolution), the noise-blanker algorithm, the cursor/marker
render, the calibrator generator, and the exact per-record framing of a download
stream. For most feature mods you won't need these; for deep DSP changes you will, and
a connected radio plus a logic analyzer is the faster route than more static analysis.

**The clock, if you're thinking about a logger.** A QSO logger is a natural mod — the
frequency/mode already arrive from the KX3, the FAT32 file-write path already exists
(it's what config-save and screenshots use), and the firmware already keeps a usable
clock. That clock is now fully mapped: a **software calendar clock** (not a hardware RTC —
the dsPIC RTCC is unused and there's no RTC chip), with six fields at RAM
`0x564C–0x5656`, a FAT-packed copy at `0x7008/0x700A`, a set/commit routine at `0x19F48`,
and a tick/rollover routine at `0x2CBF6` driven off a general-purpose timer. It's
EEPROM-backed (parameter offsets `0x322–0x32D`), so it **persists across power-off** and
resumes from its last value — but it drifts behind real time by the off-duration, since
nothing ticks while powered down. For a logger that means timestamps are usable but
should be treated as approximate unless the operator re-sets the clock; the cleanest
design reads the FAT-format words at `0x7008/0x700A` directly (same source the file
timestamps use).

---

*Previous: [← USB, keyboard & text](06-usb-keyboard-and-text.md) · [Memory map →](08-memory-map.md) · [Back to README](../README.md)*
