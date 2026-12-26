# PX3 firmware 01.48: service mode and the service menu

> Part of the [PX3 firmware reverse-engineering notes](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. See *Method and open questions* at the end for what is confirmed vs. still open.

## At a glance

```mermaid
flowchart TD
    PO["Power on"] --> S1{"Tech-mode switch held?<br/>PORTC bit 3 (0x0008)"}
    S1 -->|yes| TM["Tech mode: 0x5564 = 0x63<br/>menu grows 39 → 48 items"]
    S1 -->|no| S2{"LABELS held?<br/>PORTC bit 0 (0x0001)"}
    TM --> S2
    S2 -->|yes| CR["CONFIGURATION RESET<br/>write defaults (0x225D6)"]
    S2 -->|no| NL["Load saved settings (0x22F3C)"]
```

PX3 firmware 01.48 has a hidden service mode that the firmware itself calls “tech mode.” Holding a front-panel switch at power-up sets a flag, and the menu-building code then grows the menu from 39 entries to 48 — the extra nine are calibration and factory-maintenance items. Several are destructive: they reprogram the boot code, erase stored settings, or reset calibration.

The nine items and their one-line descriptions are also in the command and menu map; this write-up adds how the mode is unlocked and what the risky items actually do in the code. Addresses are dsPIC33E program addresses. This is static analysis and has not been run on hardware.

## Enabling service mode

Service mode (what the firmware calls “tech mode”) is turned on by holding a front-panel switch while the PX3 powers up. Early in the main loop, just after the peripherals are set up, the code at `0x2BBA6` reads the switch port `0x0E12` and tests one bit (mask `0x0008`):

- If that switch is held, it calls `0x12D14`, which paints “ TECH MODE ENABLED ” on the screen and sets a flag at `0x5564` to `0x63`.
- A second held-switch check just after (port `0x0E12`, mask `0x0001`, at `0x2BBB8`) takes a different startup path — a separate maintenance option.

The `0x5564` flag is the gate. The menu-building code reads it in many places (`0x00DA48`, `0x00E346`, `0x011294`, `0x012D6C` among them), and only when it holds `0x63` does it add the service items to the menu. Powering up without the switch held leaves the flag clear, so those items stay hidden.

The configuration-reset switch (mask `0x0001`) is the **LABELS** key: the Owner’s Manual’s parameter-reset procedure has you hold LABELS while powering on, and that is the switch whose held path writes defaults (`0x225D6`). The tech-mode switch (mask `0x0008`) is a different front-panel key the Owner’s Manual does not name — a service-only combination. Both are entries in a front-panel switch-descriptor table in flash (near `0x20320`) that pairs each key with its port and bit; the whole keypad is read as direct PORTC (`0x0E12`) inputs, with TRISC set to `0x0F3F` so those low bits are inputs. The SW Test item (`0x12918`) shows the live switch bits, which would confirm the tech-mode key on hardware.

## The nine service items

The counter at `0x12E54` uses a limit of 48 when the flag holds 99 and 39 otherwise, so these nine are exactly what tech mode adds. Risk ratings are my judgment from the code and the firmware’s own descriptions.

| Item | Handler | What it does | Risk |
| --- | --- | --- | --- |
| Boot fix | `0x2C220` | Reprograms the boot ROM through a flash erase/write sequence | High |
| Boot load | `0x2CD2A` | Clears a flag at `0x08C2` and resets into the boot loader to load new firmware | High |
| ParmErase | menu action | Erases the PX3 parameter block (stored settings) | High |
| Gain Init | menu action | Resets the per-band gain calibration | High |
| OSB Init | menu action | Resets the opposite-sideband (I/Q null) parameters | High |
| Lvl Cal | `0x11584` | Amplitude level calibration | Medium |
| ClrMacros | `0x11164` | Clears all macros and text messages (via `0x273A6`) | Medium |
| KXPA100 | menu action | Turns a connected amplifier on or off | Medium |
| SerialTst | menu action | Serial-port test, PC through to the transceiver | Low |

“Menu action” means the item is handled on the shared menu-action path rather than a standalone function I could name cleanly; its risk is read from the description, not a traced write.

## The destructive items in detail

**Boot load (`0x2CD2A`)** is two instructions: it clears bit 15 of `0x08C2` and executes the dsPIC `RESET` instruction. The reset restarts the unit into the separate v01.17 boot loader (at `0x7FC000`), which then waits to receive new firmware. This is the software route to the same state the Owner’s Manual describes for holding `PWR` more than 20 seconds at power-up.

**Boot fix (`0x2C220`)** reprograms the boot ROM. It runs a sequence of flash routines — `0x2C128`, `0x2C10A`, `0x2C1EC`, then `0x2C07C` called with `0xC000` and a page count of `0x7F`, and `0x2C160` — that erase and rewrite the boot region of program flash. If it were interrupted, the unit could be left unable to start.

**ParmErase, Gain Init, and OSB Init** erase or reset stored data: the parameter block (all saved settings), the per-band gain calibration, and the opposite-sideband I/Q-null table. I confirmed they are gated behind tech mode and that they act on stored configuration, but I did not trace each individual write target in the code.

**ClrMacros (`0x11164`)** clears the stored macros and text messages through the storage routine at `0x273A6`.

Treat the four High-risk items as one-way on a working PX3: save a configuration backup first (MSD menu: ConfgSave), and don’t run Boot fix or Boot load unless you intend to reflash.

## Method and open questions

Static analysis of the 01.48 image in Ghidra (dsPIC33E), cross-checked against the command and menu map and the Owner’s Manual. Nothing was run on hardware. The enable mechanism, the `0x5564` gate, and the 39-to-48 menu growth are well supported; the per-item write targets are less so.

Still to confirm:

- [ ] Identify the tech-mode switch’s labeled key (mask `0x0008`); the configuration-reset switch (`0x0001`) is the **LABELS** key, per the Owner’s Manual’s power-on parameter-reset procedure.
- [x] The second power-on switch (port `0x0E12`, mask `0x0001`) is a configuration reset — held, it calls `0x225D6` to write defaults; otherwise `0x22F3C` loads saved settings (see the stored-settings write-up)
- [ ] The exact write targets of ParmErase, Gain Init, and OSB Init
- [ ] The role of the `0x08C2` flag that Boot load clears before the reset
- [ ] Whether any service item needs a further confirmation step before it acts

## Sources

- PX3 firmware image `px3m0148.hex`, version 01.48
- PX3 firmware 01.48: command and menu map (companion write-up)
- Elecraft PX3 Owner’s Manual, E740229 (boot-load behavior, MSD config save)

---

*[← 2. Spectrum processing](02-spectrum-processing.md) · [4. Stored settings →](04-stored-settings.md) · [README](../README.md)*
