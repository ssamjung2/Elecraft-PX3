# PX3 firmware 01.48: stored settings

> Part of the [PX3 firmware reverse-engineering notes](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. See *Method and open questions* at the end for what is confirmed vs. still open.

## At a glance

```mermaid
flowchart LR
    DT["Descriptor table (flash)<br/>0x2A2CC + 0x2A4E6<br/>{type, RAM ptr}, 0xF0-terminated"] --> ENG["Config engine<br/>restore 0x2223E / defaults 0x225D6"]
    ENG <--> RAM["RAM parameter block<br/>~0x4E92 – 0x75xx"]
    RAM <-->|"paging 0x23618<br/>write 0x234EE / read 0x2353C"| EE[("I2C EEPROM 0x50<br/>mirror of the block")]
    SER["Serial #ER / #EW / #EXR / #EXW<br/>0x23A96 / 0x23B92"] --> EE
    MENU["Menu table 0x28335<br/>(names only)"] -.->|"names, not pointers"| ENG
```

In PX3 firmware 01.48, the settings that survive a power cycle live in an external I2C EEPROM, not in the dsPIC’s own memory. The firmware reaches it through a single paging routine and a pair of byte-level I2C primitives. The `#ER`/`#EW` command family reads and writes it by raw address; the MSD menu saves and restores the whole block to a USB stick; ParmErase wipes it; and holding a switch at power-up resets it to defaults.

Addresses are dsPIC33E program addresses. This is static analysis and has not been run on hardware.

## The storage medium

The settings sit in an external I2C EEPROM on the I2C1 bus (hardware registers at `0x0200`–`0x0202`), at the standard 24-series device address `0x50`. The dsPIC33E has no large built-in EEPROM, so this part holds everything that must persist.

Every access goes through one paging routine at `0x23618`. It splits a transfer into 128-byte (`0x80`) pages — the write-page size of a 24-series EEPROM — and derives a device block-select bit from the high bits of the address, so the chip is addressed as more than 64 KB. Beneath it sit the two byte-level primitives that drive the I2C hardware directly: **`0x234EE` writes** a run of bytes to the EEPROM, and **`0x2353C` reads** a run back. The device control byte is built as `0xA0 | block-select` (the 24-series `0x50` address with the block bit), and the 16-bit word address is held in RAM at `0x7880`.

About a dozen routines across the firmware read and write through this stack (`0x225D6`, `0x22F3C`, `0x2374E`, `0x294FA`, `0x2961E`, and others), so the EEPROM carries not just menu settings but calibration and saved operating state as well.

## Reading and writing by address

Four “internal use only” serial commands expose the EEPROM directly, all going through the same paging routine `0x23618`:

| Command | Direction | Handler |
| --- | --- | --- |
| `#ER` | Read | `0x23A96` |
| `#EXR` | Read, extended | `0x23A96` |
| `#EW` | Write | `0x23B92` |
| `#EXW` | Write, extended | `0x23B92` |

The short forms (`#ER`, `#EW`) take a 16-bit address and reach the first 64 KB (0 to `0xFFFF`). The extended forms (`#EXR`, `#EXW`) carry the extra high bit that selects the device’s upper block, reaching the rest of the part.

These write raw EEPROM by address with no range or value checking, which is why the programmer’s reference keeps them for internal use: a wrong `#EW` or `#EXW` can overwrite a setting or a calibration constant with no undo. Reads (`#ER`, `#EXR`) are harmless.

## Save, restore, reset, and erase

The same parameter block is managed four ways, each confirmed by the firmware’s own on-screen messages:

- **Save / restore to USB** (MSD menu ConfgSave and ConfgRstr, handled in `0x11164`): writes the block to a USB stick and reads it back — “Saving configuration…” / “Configuration saved,” and “Restoring configuration…” / “Configuration restored.”
- **Erase** (service-menu ParmErase): wipes the parameter table, then shows “PARAMETER TABLE ERASED.”
- **Reset to defaults at power-up:** holding a front-panel switch while powering on (port `0x0E12`, mask `0x0001`, tested at `0x2BBB8`) shows “ CONFIGURATION RESET ” and calls `0x225D6`, which writes the defaults back. Powering up without it calls `0x22F3C`, the normal path that loads the saved settings.

That last point resolves an open question from the service-mode write-up: the second power-on switch is a configuration reset, separate from tech mode.

The USB file name that ConfgSave and ConfgRstr use is not among the strings I recovered, so it may be built at runtime — export once on hardware to see it.

## The parameter table

The settings are not scattered — they are described by one table that the firmware walks to save, restore, and default them. The restore engine (`0x2223E`), the defaults routine (`0x225D6`), and the bulk loader (`0x22F3C` → `0x22D24`) all iterate the same table, which lives in program flash near `0x2A2EC` and is reached through the dsPIC’s program-space-visibility (PSV) window.

Each entry is two 16-bit words: a **type** and a **pointer** to the setting’s home in RAM. The type gives the field’s size, and the EEPROM image is just these fields laid down back-to-back in table order — so a parameter’s EEPROM offset is the running sum of the sizes ahead of it. The engine’s size rules:

| Type | Size | Meaning |
| --- | --- | --- |
| 1 | 2 bytes | word value |
| 2 | 4 bytes | long / 32-bit value |
| 4, 5 | 8 bytes | 8-byte field (frequency or 8-element array) |
| > 5 | N bytes | the type value is itself the byte count (variable array) |
| 0 | special | compact flag field |
| `0xF0` | — | end of table |

The pointers land in the RAM parameter block (roughly `0x5000`–`0x54xx`) plus a few arrays elsewhere (`0x4Exx`, `0x73xx`), and the EEPROM holds a mirror of that block. Because the table is the single source of truth, the layout can be reconstructed entry by entry; what is left is binding each RAM pointer to the menu setting or calibration value it serves, which means cross-referencing the roughly 250 entries against the menu handlers.

Decoding both tables confirms the picture. There are two of them, each ending in `0xF0`: table A at `0x2A2CC` (268 entries, `0x32E` = 814 bytes) and table B at `0x2A4E6` (78 entries, `0xD8` = 216 bytes) — about 1 KB of parameters in all, which the EEPROM mirrors. The entries resolve into a handful of RAM blocks: `0x4E92`–`0x524E`, `0x52F0`–`0x5358`, `0x5380`–`0x5448`, `0x5474`–`0x54DC`, `0x5566`–`0x55C8`, and a few small ones (`0x7378`, `0x75D4`, `0x6240`). One block is identified with confidence: eight 10-byte structs at `0x5312` (table A, offset `0x02C`) are the per-band gain/calibration records — the same `0x5312 + 10·band` layout the defaults routine fills, matching the Initialize-gain-per-band item. The 24 four-byte values at `0x5384` (table B) are the per-band opposite-sideband (I/Q-null) correction coefficients: the routine at \`0x26CD6\` multiplies each complex I/Q sample by \`0x5384 + band×4\` as a Q15 complex multiply, a per-band amplitude-and-phase correction — i.e. the OSB Ampl/Phaz nulling, applied **per-frame early in the spectrum processing routine** (the caller near `0x273A6`/`0x27510` runs it ahead of the downstream transform and display steps). Naming the rest means tracing each menu handler to the RAM word it edits, because the menu tables reference their parameters indirectly rather than by a plain pointer — that is the piece still open. The full decoded map (offset, RAM pointer, type, size for all 346 entries) is attached as a CSV.

Naming each entry, though, needs more than this table. The menu is a *separate* 48-entry descriptor table at `0x28335` (40 bytes per record, searched by `0x12E54`), but each record holds only the item’s inline name and help text — no parameter pointer. The firmware resolves a menu item to its stored value through that item’s command handler, so the name→RAM-pointer link is distributed across the command dispatcher (`0x1467E`) rather than tabulated anywhere. The complete menu list is recovered from that table — 39 standard items plus the 9 tech-mode items, matching the service-mode write-up — but with no join table, putting a name on each of the \~346 offsets means tracing handlers one by one. With the offset map already in hand, the fast way to name a setting is on the bench: read the block with `#EXR`, change the one setting, read again, and diff.

## Method and open questions

Static analysis of the 01.48 image in Ghidra (dsPIC33E), cross-checked against the command and menu map, the service-mode write-up, and the Owner’s Manual. Nothing was run on hardware. The medium (I2C EEPROM at `0x50`), the access stack, the read/write/save/erase paths, and the parameter-table mechanism are well supported; the exact device size and the per-setting naming of the table entries are not.

Still to confirm:

- [ ] The EEPROM part and total size — the block-select bit and the `#EXR`/`#EXW` reach past `0xFFFF` imply a >64 KB, \~128 KB (1 Mbit) class part, but the exact device is unconfirmed
- [ ] Binding each parameter-table entry’s RAM pointer to its named setting or calibration value (no single table joins names to pointers, so each is named by tracing its handler or, far faster, by a bench EEPROM diff)
- [ ] Whether ParmErase clears the whole device or only the table region
- [ ] The USB file name used by ConfgSave and ConfgRstr

## Sources

- PX3 firmware image `px3m0148.hex`, version 01.48
- PX3 firmware 01.48: command and menu map (companion write-up)
- PX3 firmware 01.48: service mode and the service menu (companion write-up)
- Elecraft PX3 Owner’s Manual, E740229 (MSD config save and restore)

---

*[← 3. Service mode](03-service-mode.md) · [5. Boot loader & update →](05-boot-loader-and-update.md) · [README](../README.md)*
