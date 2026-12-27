# Elecraft PX3 — firmware reverse engineering

Reverse-engineering notes, documentation, and diagrams for the **Elecraft PX3**
panadapter's firmware, **version 01.48** (`px3m0148.hex`). The goal is to make the
PX3's design legible — enough that someone new can understand how it works and how a
firmware mod or hack could be built.

The PX3 is a 480×272 panadapter/companion display for the Elecraft KX3, built around
a Microchip **dsPIC33EP512MU810**. Everything here was recovered by **static
analysis** (Ghidra) of the firmware image, cross-checked against the Owner's Manual.
**None of it has been verified on hardware** — see [Status & confidence](#status--confidence).

---

## Start here

New to this? Read in this order:

1. **[Overview & architecture](docs/00-overview.md)** — the chip, its peripherals, the memory map, and how the PX3 relates to the KX3. Start here.
2. **[Command & menu map](docs/01-command-and-menu-map.md)** — the serial `#` command set, the menu system, and how traffic is routed to the KX3.
3. **[Spectrum processing](docs/02-spectrum-processing.md)** — I/Q in, dB spectrum out: the signal chain from codec to screen.
4. **[Service mode](docs/03-service-mode.md)** — the hidden "tech mode," how it's unlocked, and the destructive service items.
5. **[Stored settings](docs/04-stored-settings.md)** — the config EEPROM, the access stack, and the decoded parameter table.
6. **[Boot loader & firmware update](docs/05-boot-loader-and-update.md)** — the separate v01.17 loader, the download protocol, and the (checksum-only) integrity check.
7. **[USB, keyboard & text](docs/06-usb-keyboard-and-text.md)** — the external USB host, the keyboard/text subsystem, and where CW/RTTY/PSK decoding actually happens.
8. **[Modding guide](docs/07-modding-guide.md)** — how to actually build and flash a mod: hook points, the checksum, recovery, and toolchain.
9. **[Memory map](docs/08-memory-map.md)** — consolidated map of program flash, data RAM, and the config EEPROM, annotated with every routine and variable traced so far.

A [glossary](GLOSSARY.md) explains the recurring terms (DCI, PSV, RTSP, OSB, Q15, …).

---

## What's in here

| Path | Contents |
| --- | --- |
| `README.md` | This page. |
| `docs/` | The nine write-ups above, with embedded Mermaid diagrams. |
| `GLOSSARY.md` | Terms and abbreviations. |
| `reverse-engineering/` | Raw working artifacts: disassembly, decompilation, the decoded EEPROM map, strings, Ghidra scripts. **See the copyright note below before publishing these.** |

---

## Status & confidence

This is static reverse engineering. Treat every claim as "best reading of the
disassembly," not ground truth. Each doc ends with a **Method and open questions**
section listing exactly what is and isn't pinned down. The recurring honesty markers:

- **Confirmed** — read directly and unambiguously from the code (addresses, the command set, the checksum algorithm, the absence of a signature).
- **Reasoned** — strongly implied by structure and cross-checked against the manual, but not watertight (e.g. which per-band table is the OSB correction).
- **Not yet traced / bench work** — features woven into the monolithic display routine that need a logic analyzer or a connected radio to settle (the FFT radix/window, the noise blanker, the cursor render, the calibrator, the KX3 text stream).

A few earlier guesses were **retracted** when they didn't hold up (a supposed sine
table; a flag polarity; a register address). Those corrections are left visible in
the docs on purpose — they show how the analysis was validated.

---

## For the impatient: can I mod it?

Yes, and the firmware is unusually friendly to it:

- **No digital signature.** The only check on a new image is a plain 32-bit additive checksum — integrity, not authenticity. A correctly-summed custom image is accepted.
- **Recoverable.** The boot loader is a separate program with its own flash routines; a bad application flash is recoverable (PWR-held-at-power-on), so you're unlikely to brick it — as long as you leave the loader itself alone.
- **Documented hook points.** The `#` command dispatcher, the menu table, and the EEPROM parameter store are all mapped — the natural places to add a feature.

The [modding guide](docs/07-modding-guide.md) walks through it end to end.

---

## Caveats before you publish this repo

Two things worth understanding if you fork or republish:

- **Copyright.** The write-ups, diagrams, and the EEPROM map are original analysis — facts about how the device behaves, which reverse engineering for interoperability generally protects. The **raw disassembly and decompilation** (`reverse-engineering/listing.txt`, `decomp.c`, `aux_*.c/txt`) and the **decoded firmware binaries** (`main.bin`, `aux.bin`) are *derivative works of Elecraft's copyrighted firmware*. Publishing those publicly is legally greyer than publishing the analysis. Consider keeping `reverse-engineering/` out of the public repo (a `.gitignore` entry) and shipping only the docs, diagrams, scripts, and the parameter map — or ask Elecraft. **Do not** commit the original `px3m0148.hex` image.
- **Not Elecraft.** This is independent, unofficial work. It is not endorsed by or affiliated with Elecraft. Firmware you build from it is yours; flashing it is at your own risk, and anything that changes on-air behavior (via the KX3) is your responsibility to keep within your license and local regulations.

---

## Contributing

The highest-value additions are the **bench-verifiable** items in each doc's open
questions — a logic-analyzer capture of the KX3 text stream or a boot-loader
download would settle several at once. When you confirm or correct something, update
the relevant doc's *Method and open questions* and keep the confidence markers
honest. The Ghidra scripts under `reverse-engineering/scripts/` reproduce the
disassembly from the HEX image.

See **[CONTRIBUTING.md](CONTRIBUTING.md)** for the full REA analysis workflow (and how
to reproduce it without REA), the verification standard, and how to submit changes.

## License

This repository is dual-licensed:

- **Documentation, diagrams, and original analysis** (everything in `docs/`, this
  README, and the decoded EEPROM parameter map) — **[CC BY 4.0](LICENSE)**. Use them
  for anything, including commercially, as long as you give credit.
- **The Ghidra scripts** in `reverse-engineering/scripts/` — **[GPL-3.0-or-later](reverse-engineering/scripts/LICENSE)**, since they're software.

The raw `reverse-engineering/` disassembly, decompilation, and decoded binaries are a
separate matter from either license: they are derivative works of Elecraft's firmware
(see the copyright note above) — redistribute them at your own discretion.

## References & further reading

This analysis is cross-checked against Elecraft's official PX3 documentation. Those
manuals are Elecraft's copyrighted works and are **not redistributed here** — download
them from Elecraft:

- [PX3 Owner's Manual (E740229, Rev A9)](https://ftp.elecraft.com/PX3/Manuals%20Downloads/E740229%20PX3%20Owner's%20Manual.pdf)
- [PX3 Programmer's Reference (Rev A6)](https://ftp.elecraft.com/PX3/Manuals%20Downloads/PX3_Pgmrs_Ref_A6.pdf)
- [PX3 Panadapter FAQ](https://ftp.elecraft.com/PX3/Manuals%20Downloads/PX3%20Panadapter%20FAQ.pdf)
- [All PX3 manuals (Elecraft)](https://elecraft.com/pages/px3-high-performance-portable-panadapter-manuals) · [K3S/K3/KX3/KX2 Programmer's Reference](https://elecraft.com/pages/programmers-reference-manuals)

Local copies can be kept in `manuals/` for reference; the PDFs there are gitignored so
the copyrighted files stay out of the repo (see [`manuals/README.md`](manuals/README.md)).
