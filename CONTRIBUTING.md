# Contributing

Thanks for taking an interest. This repo is a set of **static-analysis** notes on the
Elecraft PX3 firmware — nothing here has been verified on hardware, so corrections,
confirmations, and bench measurements are all genuinely useful. This file explains how
the analysis was done (so you can reproduce or extend it) and how to contribute changes.

> **Ground rule:** every load-bearing claim must be backed by a firmware address and
> what is actually there. "I think it works like X" belongs in an issue; "the routine at
> `0x234EE` writes the EEPROM page byte-by-byte" belongs in a doc. If you can't point to
> the bytes, mark it clearly as a hypothesis.

---

## How this was analyzed: the REA workflow

The analysis was done with **REA** — a reverse-engineering toolkit driven through Claude
as an MCP server. REA wraps the usual RE back-ends (rizin, objdump, and a Ghidra-class
decompiler) behind a single tool interface, plus firmware-specific inspectors, so the
whole investigation happens in one conversation with the binary.

> REA is the author's local setup; if you have it, the workflow below maps directly onto
> its tools. If you don't, the same work is fully reproducible with standard tools — see
> *Reproducing without REA* below. (Maintainer: add the REA project link here if/when
> it's public.)

### The target

- **Chip:** Microchip dsPIC33EP512MU810 — a 16-bit DSP MCU with **24-bit instruction
  words** and no FPU (floating point is the XC16 software library).
- **Image:** `px3m0148.hex` (firmware 01.48), standard Intel HEX. The 24-bit program
  words are packed; the loader/importer unpacks them into the flat program image the
  disassembler sees (`reverse-engineering/main.bin` is the application, `aux.bin` the
  boot loader at `0x7FC000`).
- **Disassembler target:** the dsPIC33E instruction set, little-endian, 24-bit — in
  Ghidra terms the `dsPIC33E:LE:24:default` processor.

### The loop

Each finding came from the same cycle:

1. **Orient.** Identify regions, the reset/interrupt vectors, and MMIO (special-function
   registers) — REA's firmware inspectors (`inspect_firmware_regions`,
   `inspect_firmware_vector_table`, `inspect_firmware_mmio`,
   `inspect_firmware_architecture_candidates`) do this in one pass.
2. **Locate.** Find the code of interest by string cross-reference (menu/command text is
   a goldmine on this firmware), by SFR access (e.g. everything touching the DCI codec
   registers `0x0280`–`0x0296`), or by call graph.
3. **Read the code.** Pull disassembly and pseudocode for a routine, follow its callers
   and callees, and name things as their purpose becomes clear.
4. **Verify.** Re-read the raw bytes/instructions at the address before writing anything
   down. Several early claims were wrong on the first pass (a non-existent twiddle table,
   a backwards flag polarity, the wrong NVMKEY address) and only the re-read caught them.
5. **Write it up** with the address, so the next person can check it in seconds.

The discipline that matters most is step 4: **confirm against the disassembly, not
against a decompiler's guess.** The decompiler is a lead, not a citation.

### Reproducing without REA

Everything above is reproducible with free tools and the artifacts in this repo:

- **Ghidra** with the dsPIC33E processor. The scripts in `reverse-engineering/scripts/`
  (`Px3Pre.java`, `Px3Post.java`, `Px3Aux.java`) set up the memory map and regenerate the
  disassembly/decompilation listings committed here from the HEX image.
- **rizin / objdump** for spot-checking instructions and bytes.
- You supply your own `px3m0148.hex` (see *Legal* below — it is **not** in this repo).

The committed `reverse-engineering/` artifacts (`listing.txt`, `decomp.c`,
`eeprom_param_map.csv`, `strings.txt`, …) let you grep and cross-reference without
re-running anything.

---

## Ways to contribute

- **Confirm or correct a claim.** Pick anything in the docs, check it against the
  disassembly, and tell us if it holds. Confirmations are as valuable as corrections.
- **Close an open question.** Each doc ends with a *Method and open questions* section
  listing what's unresolved. The big ones:
  - the FFT radix and window function (spectrum resolution/shape),
  - the noise-blanker algorithm,
  - the cursor/marker render path,
  - the exact per-record framing of a firmware download stream,
  - binding the remaining EEPROM parameter entries to their menu names.
- **Add bench truth.** Several items can't be settled from static analysis alone and are
  marked *bench-tier*. A connected radio plus a logic analyzer or an EEPROM dump will
  resolve them far faster than more disassembly. Scope captures, EEPROM diffs across a
  setting change, and serial-port traces are all welcome.
- **Improve the docs** — clearer diagrams, fixed cross-references, better explanations.

## Standards for a change

- **Cite the firmware.** New or changed technical claims need an address and a one-line
  note on what's there. Keep the existing hex style (`0x1467E`).
- **Separate fact from hypothesis.** If something is inferred rather than confirmed, say
  so in the text — don't let a maybe read as a fact.
- **Note your method.** "Confirmed on hardware (PX3 01.48, scope on …)" vs. "static
  only" — the reader needs to know which.
- **Match the house style.** Each doc opens with the status callout and an *At a glance*
  diagram, and ends with *Method and open questions*. Diagrams are Mermaid (they render
  natively on GitHub). Keep that shape.
- **Version matters.** This is firmware **01.48**. If you analyze a different version, label
  it — addresses will not match.

## Submitting

1. Open an **issue** first for anything substantial, so we can compare notes before you
   sink time into it.
2. Fork, make your change on a branch, and open a **pull request** describing what you
   verified and how.
3. For a pure data contribution (a capture, an EEPROM dump, a scope photo), an issue with
   the file attached is fine — we'll fold it in.

## Legal

Please read the copyright note in the [README](README.md) before contributing. In short:

- **Licensing of your contributions.** Docs, diagrams, and analysis are **CC BY 4.0**;
  the Ghidra scripts in `reverse-engineering/scripts/` are **GPL-3.0-or-later**. By
  contributing, you agree your changes are offered under whichever of these covers the
  file you touched. Keep the SPDX header on each script.
- **Do not** commit the original `px3m0148.hex` or any full firmware image. It's
  Elecraft's copyrighted work and is `.gitignore`d here.
- The write-ups, diagrams, and the EEPROM map are original analysis. The **raw
  disassembly/decompilation and decoded binaries** are derivative works of that firmware;
  if you're unsure about including more of them, don't — the Ghidra scripts regenerate
  them from a HEX image you already own.
- This project is independent and **not affiliated with or endorsed by Elecraft**.
  "Elecraft," "PX3," and "KX3" are their marks, used here only to say what the project is
  about.

---

*Questions about the approach? Open an issue — happy to walk through how any particular
finding was reached.*
